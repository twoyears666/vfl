/* guest scanout 回写器：经 vsock 拉取 host 同步读回的桌面帧（host Metal 结果），
 * 直接写入 /dev/fb0（virtio-gpu DRM framebuffer），使原生 VZ 显示实时更新。
 * 不调用 XGetImage，避免 zink GPU→guest 读回 4~8 秒的慢路径。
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
#include "vfl_rpc_protocol.h"

static int write_full(int fd, const void *buf, size_t n) {
    const char *p = (const char *)buf;
    while (n > 0) {
        ssize_t w = write(fd, p, n);
        if (w <= 0) return -1;
        p += w; n -= (size_t)w;
    }
    return 0;
}
static int read_full(int fd, void *buf, size_t n) {
    char *p = (char *)buf;
    while (n > 0) {
        ssize_t r = read(fd, p, n);
        if (r <= 0) return -1;
        p += r; n -= (size_t)r;
    }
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

int main(void) {
    int fb = open("/dev/fb0", O_RDWR);
    if (fb < 0) { perror("/dev/fb0"); return 1; }
    /* fbdev 固定 1600x1200x32，从 sysfs 读尺寸 */
    unsigned int fbw = 1600, fbh = 1200;
    FILE *f = fopen("/sys/class/graphics/fb0/virtual_size", "r");
    if (f) { if (fscanf(f, "%u,%u", &fbw, &fbh) != 2) { fbw = 1600; fbh = 1200; } fclose(f); }
    size_t mapsz = (size_t)fbw * fbh * 4;
    uint8_t *fbmap = mmap(NULL, mapsz, PROT_READ | PROT_WRITE, MAP_SHARED, fb, 0);
    if (fbmap == MAP_FAILED) { perror("mmap fb0"); return 1; }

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
            const uint8_t *src = buf + 12;
            for (uint32_t y = 0; y < fbh; ++y) {
                uint32_t sy = (uint64_t)y * h / fbh;
                uint8_t *dst = fbmap + (size_t)y * fbw * 4;
                for (uint32_t x = 0; x < fbw; ++x) {
                    uint32_t sx = (uint64_t)x * w / fbw;
                    const uint8_t *sp = src + ((size_t)sy * w + sx) * 4;
                    uint8_t *dp = dst + (size_t)x * 4;
                    dp[0] = sp[0]; dp[1] = sp[1]; dp[2] = sp[2]; dp[3] = 255;
                }
            }
        }
        free(buf);
        msleep(100);
    }
    munmap(fbmap, mapsz);
    close(fb);
    return 0;
}
