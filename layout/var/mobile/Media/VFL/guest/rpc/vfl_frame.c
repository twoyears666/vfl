/* guest 原生 VZ 显示回写器：
 * 经 vsock 拉取 host 在 vkQueueSubmit 后同步读回的 scanout 帧（host Metal 结果），
 * 再通过标准 DRM API 找到当前 CRTC 的 FB，PRIME_HANDLE_TO_FD + mmap 写入像素。
 * 不调用 XGetImage、不并发读 Metal、不覆盖系统 Mesa，跨发行版通用。
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <linux/vm_sockets.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include "vfl_rpc_protocol.h"

static int write_full(int fd, const void *buf, size_t n) {
    const char *p = (const char *)buf;
    while (n > 0) { ssize_t w = write(fd, p, n); if (w <= 0) return -1; p += w; n -= (size_t)w; }
    return 0;
}
static int read_full(int fd, void *buf, size_t n) {
    char *p = (char *)buf;
    while (n > 0) { ssize_t r = read(fd, p, n); if (r <= 0) return -1; p += r; n -= (size_t)r; }
    return 0;
}
static int connect_host(void) {
    int fd = socket(AF_VSOCK, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    struct sockaddr_vm a; memset(&a, 0, sizeof(a));
    a.svm_family = AF_VSOCK; a.svm_cid = VMADDR_CID_HOST; a.svm_port = VFL_VSOCK_PORT;
    if (connect(fd, (struct sockaddr *)&a, sizeof(a)) != 0) { close(fd); return -1; }
    return fd;
}
static void msleep(int ms) {
    struct timespec ts = { ms / 1000, (long)(ms % 1000) * 1000000L };
    nanosleep(&ts, NULL);
}

/* 取当前 CRTC 的 FB 并 mmap（每帧重取，兼容 Xorg page flip） */
static uint8_t *map_current_fb(int drmfd, uint32_t *out_w, uint32_t *out_h,
                               uint32_t *out_pitch, size_t *out_size, int *out_prime) {
    *out_prime = -1;
    drmModeResPtr res = drmModeGetResources(drmfd);
    if (!res || res->count_crtcs < 1) { if (res) drmModeFreeResources(res); return NULL; }
    drmModeCrtcPtr crtc = drmModeGetCrtc(drmfd, res->crtcs[0]);
    drmModeFreeResources(res);
    if (!crtc || !crtc->buffer_id) { if (crtc) drmModeFreeCrtc(crtc); return NULL; }
    drmModeFBPtr fb = drmModeGetFB(drmfd, crtc->buffer_id);
    drmModeFreeCrtc(crtc);
    if (!fb || !fb->handle || fb->width < 320 || fb->height < 240 ||
        fb->width > 4096 || fb->height > 4096 || fb->bpp != 32) {
        if (fb) drmModeFreeFB(fb);
        return NULL;
    }
    int pfd = -1;
    if (drmPrimeHandleToFD(drmfd, fb->handle, 0, &pfd) != 0 || pfd < 0) {
        drmModeFreeFB(fb); return NULL;
    }
    size_t sz = (size_t)fb->pitch * fb->height;
    uint8_t *map = mmap(NULL, sz, PROT_READ | PROT_WRITE, MAP_SHARED, pfd, 0);
    if (map == MAP_FAILED) { close(pfd); drmModeFreeFB(fb); return NULL; }
    *out_w = fb->width; *out_h = fb->height; *out_pitch = fb->pitch; *out_size = sz;
    *out_prime = pfd;
    drmModeFreeFB(fb);
    return map;
}

int main(void) {
    int drmfd = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
    if (drmfd < 0) { perror("/dev/dri/card0"); return 1; }
    int fd = -1;
    uint32_t seq = 0;
    for (;;) {
        if (fd < 0) { fd = connect_host(); if (fd < 0) { msleep(500); continue; } }
        VFLRpcRequestHeader hdr = { VFL_RPC_MAGIC, ++seq, VFL_OP_GET_SCANOUT, 0 };
        if (write_full(fd, &hdr, sizeof(hdr)) != 0) { close(fd); fd = -1; continue; }
        VFLRpcResponseHeader resp;
        if (read_full(fd, &resp, sizeof(resp)) != 0) { close(fd); fd = -1; continue; }
        if (resp.status != 0 || resp.result_len < 12 || resp.result_len > 16u * 1024u * 1024u) {
            msleep(150); continue;
        }
        uint8_t *buf = malloc(resp.result_len);
        if (!buf) { msleep(150); continue; }
        if (read_full(fd, buf, resp.result_len) != 0) {
            free(buf); close(fd); fd = -1; continue;
        }
        uint32_t w = buf[0] | (buf[1] << 8) | (buf[2] << 16) | (buf[3] << 24);
        uint32_t h = buf[4] | (buf[5] << 8) | (buf[6] << 16) | (buf[7] << 24);
        uint32_t s = buf[8] | (buf[9] << 8) | (buf[10] << 16) | (buf[11] << 24);
        if (w && h && w <= 4096 && h <= 4096 && resp.result_len >= 12 + (size_t)w * h * 4 && s != 0) {
            uint32_t fw = 0, fh = 0, fpitch = 0; size_t fsz = 0; int pfd = -1;
            uint8_t *fbmap = map_current_fb(drmfd, &fw, &fh, &fpitch, &fsz, &pfd);
            if (fbmap) {
                const uint8_t *src = buf + 12;
                for (uint32_t y = 0; y < fh; ++y) {
                    uint32_t sy = (uint64_t)y * h / fh;
                    uint8_t *dst = fbmap + (size_t)y * fpitch;
                    for (uint32_t x = 0; x < fw; ++x) {
                        uint32_t sx = (uint64_t)x * w / fw;
                        const uint8_t *sp = src + ((size_t)sy * w + sx) * 4;
                        uint8_t *dp = dst + (size_t)x * 4;
                        dp[0] = sp[0]; dp[1] = sp[1]; dp[2] = sp[2]; dp[3] = 255;
                    }
                }
                msync(fbmap, fsz, MS_SYNC);
                munmap(fbmap, fsz);
                close(pfd);
            }
        }
        free(buf);
        msleep(100);
    }
    close(drmfd);
    return 0;
}
