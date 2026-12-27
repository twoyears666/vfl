#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>

typedef struct gbm_device gbm_device;
typedef struct gbm_bo gbm_bo;
extern gbm_device *gbm_create_device(int fd);
extern gbm_bo *gbm_bo_create_with_modifiers(gbm_device *, uint32_t, uint32_t, uint32_t, const uint64_t *, uint32_t);
extern gbm_bo *gbm_bo_create(gbm_device *, uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t gbm_bo_get_handle(gbm_bo *);
extern uint32_t gbm_bo_get_stride(gbm_bo *);
extern uint64_t gbm_bo_get_modifier(gbm_bo *);
extern uint32_t gbm_bo_get_format(gbm_bo *);
extern void gbm_bo_destroy(gbm_bo *);

extern int drmModeAddFB2WithModifiers(int, uint32_t, uint32_t, uint32_t,
    const uint32_t[4], const uint32_t[4], const uint32_t[4], const uint64_t[4], uint32_t *, uint16_t);
extern int drmModeAddFB2(int, uint32_t, uint32_t, uint32_t,
    const uint32_t[4], const uint32_t[4], const uint32_t[4], uint32_t *, uint32_t);
extern int drmModeAddFB(int, uint32_t, uint32_t, uint8_t, uint8_t, uint32_t, uint32_t, uint32_t *);
extern int drmModeRmFB(int, uint32_t);
extern int drmGetCap(int fd, uint64_t capability, uint64_t *value);

#define XRGB8888 0x34325241
#define GBM_BO_USE_SCANOUT (1u << 0)
#define DRM_MODE_FB_MODIFIERS (1u << 1)

int main(void) {
    int fd = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
    if (fd < 0) { perror("open"); return 1; }
    uint64_t cap = 0;
    int cr = drmGetCap(fd, 0x10ULL /* DRM_CAP_ADDFB2_MODIFIERS */, &cap);
    printf("DRM_CAP_ADDFB2_MODIFIERS -> %d cap=%llu\n", cr, (unsigned long long)cap);
    gbm_device *gbm = gbm_create_device(fd);
    if (!gbm) { perror("gbm_create_device"); return 1; }
    uint32_t w = 1600, h = 1200;
    uint64_t mods[] = { 0, 0xFFFFFFFFFFFFFFFFULL };
    for (int use_mod = 0; use_mod < 2; ++use_mod) {
        gbm_bo *bo = use_mod
            ? gbm_bo_create_with_modifiers(gbm, w, h, XRGB8888, mods, 2)
            : gbm_bo_create(gbm, w, h, XRGB8888, GBM_BO_USE_SCANOUT);
        if (!bo) { printf("gbm_bo_create(use_mod=%d) failed errno=%d\n", use_mod, errno); continue; }
        uint32_t stride = gbm_bo_get_stride(bo), handle = gbm_bo_get_handle(bo);
        uint64_t mod = gbm_bo_get_modifier(bo);
        uint32_t fmt = gbm_bo_get_format(bo);
        printf("BO use_mod=%d fmt=0x%x stride=%u handle=%u modifier=0x%llx\n",
               use_mod, fmt, stride, handle, (unsigned long long)mod);
        uint32_t handles[4] = {handle,0,0,0}, pitches[4] = {stride,0,0,0}, offsets[4] = {0,0,0,0};
        uint64_t modifiers[4] = {mod,mod,mod,mod};
        uint32_t fb = 0;
        errno = 0; int r;
        uint64_t lin[4] = {0,0,0,0};
        r = drmModeAddFB2WithModifiers(fd, w, h, fmt, handles, pitches, offsets, modifiers, &fb, DRM_MODE_FB_MODIFIERS);
        printf("  AddFB2WithModifiers(INVALID, FLAG) -> %d errno=%d fb=%u\n", r, errno, fb);
        errno = 0; fb = 0;
        r = drmModeAddFB2WithModifiers(fd, w, h, fmt, handles, pitches, offsets, modifiers, &fb, 0);
        printf("  AddFB2WithModifiers(INVALID, 0) -> %d errno=%d fb=%u\n", r, errno, fb);
        errno = 0; fb = 0;
        r = drmModeAddFB2WithModifiers(fd, w, h, fmt, handles, pitches, offsets, lin, &fb, DRM_MODE_FB_MODIFIERS);
        printf("  AddFB2WithModifiers(LINEAR, FLAG) -> %d errno=%d fb=%u\n", r, errno, fb);
        errno = 0; fb = 0;
        r = drmModeAddFB2(fd, w, h, fmt, handles, pitches, offsets, &fb, 0);
        printf("  AddFB2 -> %d errno=%d fb=%u\n", r, errno, fb);
        errno = 0; fb = 0;
        r = drmModeAddFB(fd, w, h, 24, 32, stride, handle, &fb);
        printf("  AddFB -> %d errno=%d fb=%u\n", r, errno, fb);
        if (fb) drmModeRmFB(fd, fb);
        gbm_bo_destroy(bo);
    }
    return 0;
}
