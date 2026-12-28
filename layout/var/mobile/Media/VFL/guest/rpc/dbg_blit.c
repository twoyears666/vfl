#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

typedef struct _XDisplay Display;
typedef unsigned long Window;
extern Display *XOpenDisplay(const char *);
extern Window XDefaultRootWindow(Display *);
extern void *XGetImage(Display *, Window, int, int, unsigned int, unsigned int, unsigned long, int);
extern void XDestroyImage(void *);
extern void XCloseDisplay(Display *);

extern int drmIoctl(int fd, unsigned long request, void *arg);
/* drmModeModeInfo 布局（libdrm 2.4） */
typedef struct {
    uint32_t clock;
    uint16_t hdisplay, hsync_start, hsync_end, htotal, hskew;
    uint16_t vdisplay, vsync_start, vsync_end, vtotal, vscan;
    uint32_t vrefresh;
    uint32_t flags, type;
    char name[32];
} modeinfo;

extern int drmModeCreateDumbBuffer(int fd, uint32_t w, uint32_t h, uint32_t bpp,
    uint32_t flags, uint32_t *handle, uint32_t *pitch, uint64_t *size);
extern int drmModeMapDumbBuffer(int fd, uint32_t handle, uint64_t *offset);
extern int drmModeAddFB(int, uint32_t, uint32_t, uint8_t, uint8_t, uint32_t, uint32_t, uint32_t *);
extern int drmModeSetCrtc(int, uint32_t, uint32_t, int, int, uint32_t *, int, void *);
struct drm_mode_res {
    int64_t count_fbs; uint32_t *fbs;
    int64_t count_crtcs; uint32_t *crtcs;
    int64_t count_connectors; uint32_t *connectors;
    int64_t count_encoders; uint32_t *encoders;
    int min_width, max_width, min_height, max_height;
};
extern struct drm_mode_res *drmModeGetResources(int fd);
extern void drmModeFreeResources(struct drm_mode_res *);
struct drm_mode_connector {
    uint32_t connector_id, encoder_id, connector_type, connector_type_id;
    uint32_t connection, mmWidth, mmHeight, subpixel;
    int count_modes;
    modeinfo *modes;
    int count_props;
    uint32_t *props;
    uint64_t *prop_values;
    int count_encoders;
    uint32_t *encoders;
};
extern struct drm_mode_connector *drmModeGetConnector(int fd, uint32_t id);
extern void drmModeFreeConnector(struct drm_mode_connector *);
struct drm_mode_encoder {
    uint32_t encoder_id, encoder_type, crtc_id, possible_crtcs, possible_clones;
};
extern struct drm_mode_encoder *drmModeGetEncoder(int fd, uint32_t id);
extern void drmModeFreeEncoder(struct drm_mode_encoder *);

int main(int argc, char **argv) {
    Display *d = XOpenDisplay(NULL);
    if (!d) { printf("no display\n"); return 1; }
    int w = 1600, h = 1200;
    void *img = XGetImage(d, XDefaultRootWindow(d), 0, 0, w, h, ~0UL, 2);
    if (!img) { printf("XGetImage failed\n"); return 1; }
    int iw = *(int*)img, ih = *(int*)((char*)img+4);
    char *data = *(char**)((char*)img+16);
    int ibpl = *(int*)((char*)img+44), ibpp = *(int*)((char*)img+48)/8;
    printf("XImage %dx%d bpl=%d bpp=%d\n", iw, ih, ibpl, ibpp);

    int fd = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
    if (fd < 0) { perror("open card0"); return 1; }
    uint32_t handle = 0, pitch = 0; uint64_t size = 0, offset = 0;
    int r = drmModeCreateDumbBuffer(fd, w, h, 32, 0, &handle, &pitch, &size);
    printf("create_dumb -> %d errno=%d handle=%u pitch=%u size=%llu\n", r, errno, handle, pitch, (unsigned long long)size);
    if (r) return 1;
    r = drmModeMapDumbBuffer(fd, handle, &offset);
    printf("map_dumb -> %d errno=%d offset=%llu\n", r, errno, (unsigned long long)offset);
    if (r) return 1;
    uint8_t *map = mmap(NULL, size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, offset);
    if (map == MAP_FAILED) { perror("mmap"); return 1; }
    for (int y = 0; y < h; ++y)
        memcpy(map + (size_t)y * pitch, data + (size_t)y * ibpl, (size_t)w * ibpp);
    XDestroyImage(img); XCloseDisplay(d);

    uint32_t fb = 0;
    r = drmModeAddFB(fd, w, h, 24, 32, pitch, handle, &fb);
    printf("AddFB -> %d errno=%d fb=%u\n", r, errno, fb);
    if (r) return 1;
    printf("before GetResources\n"); fflush(stdout);
    struct drm_mode_res *res = drmModeGetResources(fd);
    printf("res=%p raw:", (void*)res);
    for (int _k=0; _k<16; ++_k) printf(" %d", ((int*)res)[_k]);
    printf("\n"); fflush(stdout);
    if (!res) { perror("GetResources"); return 1; }
    uint32_t crtc = res->crtcs[0], conn = res->connectors[0];
    printf("crtc=%u conn=%u\n", crtc, conn);
    r = drmModeSetCrtc(fd, crtc, fb, 0, 0, &conn, 1, NULL);
    printf("SetCrtc crtc=%u conn=%u -> %d errno=%d\n", crtc, conn, r, errno);
    if (r) return 1;
    printf("BLIT_OK; sleeping 30s\n");
    sleep(30);
    return 0;
}
