/* guest 桌面帧抓取器：X11 根窗口 → vsock 6666 → host render server → App 显示。
 * 不依赖 virtio-gpu KMS/扫描输出，Xorg 仍由 zink GPU 渲染桌面，
 * 只是把画面经已有 GPU RPC 通道送回 App。每帧 2x 降采样到 800x600 RGBA。
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <linux/vm_sockets.h>

#include "vfl_rpc_protocol.h"

typedef struct _XDisplay Display;
typedef unsigned long Window;
extern Display *XOpenDisplay(const char *);
extern Window XDefaultRootWindow(Display *);
extern void *XGetImage(Display *, Window, int, int, unsigned int, unsigned int, unsigned long, int);
extern void XDestroyImage(void *);
extern void XCloseDisplay(Display *);

static int write_full(int fd, const void *buf, size_t n) {
    const char *p = (const char *)buf;
    while (n > 0) {
        ssize_t w = write(fd, p, n);
        if (w <= 0) return -1;
        p += w; n -= (size_t)w;
    }
    return 0;
}

static int connect_host(void) {
    int fd = socket(AF_VSOCK, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    struct sockaddr_vm addr;
    memset(&addr, 0, sizeof(addr));
    addr.svm_family = AF_VSOCK;
    addr.svm_cid = VMADDR_CID_HOST;
    addr.svm_port = VFL_VSOCK_PORT;
    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        close(fd);
        return -1;
    }
    return fd;
}

/* 找到正在运行的 Xorg 的 -auth 文件（Xorg 重启后会换 xauth 文件，不能按名字猜） */
static const char *find_xauth(void) {
    static char path[512];
    DIR *proc = opendir("/proc");
    if (proc != NULL) {
        struct dirent *pe;
        while ((pe = readdir(proc)) != NULL) {
            if (pe->d_name[0] < '0' || pe->d_name[0] > '9') continue;
            char cfile[64];
            snprintf(cfile, sizeof(cfile), "/proc/%s/cmdline", pe->d_name);
            FILE *f = fopen(cfile, "rb");
            if (f == NULL) continue;
            char buf[4096];
            size_t n = fread(buf, 1, sizeof(buf) - 1, f);
            fclose(f);
            buf[n] = 0;
            /* cmdline 是 NUL 分隔的参数表 */
            char *arg = buf;
            int is_xorg = 0;
            const char *auth = NULL;
            for (size_t i = 0; i < n; ) {
                if (strstr(arg, "Xorg") != NULL) is_xorg = 1;
                if (strcmp(arg, "-auth") == 0) {
                    size_t j = i + strlen(arg) + 1;
                    if (j < n) auth = buf + j;
                }
                i += strlen(arg) + 1;
                arg = buf + i;
            }
            if (is_xorg && auth != NULL && auth[0] == '/') {
                snprintf(path, sizeof(path), "%s", auth);
                closedir(proc);
                return path;
            }
        }
        closedir(proc);
    }
    /* 回退：取 /run/sddm 下最新的 xauth_* */
    DIR *d = opendir("/run/sddm");
    if (d == NULL) return NULL;
    struct dirent *e;
    time_t best = 0;
    while ((e = readdir(d)) != NULL) {
        if (strncmp(e->d_name, "xauth_", 6) != 0) continue;
        char cand[512];
        snprintf(cand, sizeof(cand), "/run/sddm/%s", e->d_name);
        struct stat st;
        if (stat(cand, &st) == 0 && st.st_mtime >= best) {
            best = st.st_mtime;
            snprintf(path, sizeof(path), "%s", cand);
        }
    }
    closedir(d);
    return best > 0 ? path : NULL;
}

static void msleep(int ms) {
    struct timespec ts = { ms / 1000, (long)(ms % 1000) * 1000000L };
    nanosleep(&ts, NULL);
}

int main(void) {
    const char *xauth = find_xauth();
    if (xauth) setenv("XAUTHORITY", xauth, 1);
    setenv("DISPLAY", ":0", 1);

    int fd = -1;
    uint32_t seq = 0;
    const int SW = 800, SH = 600, DW = 800, DH = 600;   /* 直接抓 800x600，减少 GPU 读回开销 */
    size_t frame_bytes = (size_t)DW * DH * 4;
    size_t payload_len = 12 + frame_bytes;
    uint8_t *payload = malloc(payload_len);
    if (!payload) return 1;

    for (;;) {
        Display *d = XOpenDisplay(NULL);
        if (!d) { msleep(1000); continue; }
        while (1) {
            if (fd < 0) { fd = connect_host(); if (fd < 0) { msleep(500); continue; } }
            void *img = XGetImage(d, XDefaultRootWindow(d), 0, 0, SW, SH, ~0UL, 2);
            if (!img) { msleep(500); continue; }
            int iw = *(int *)img, ih = *(int *)((char *)img + 4);
            char *data = *(char **)((char *)img + 16);
            int ibpl = *(int *)((char *)img + 44);
            if (iw == SW && ih == SH) {
                uint32_t w = DW, h = DH;
                memcpy(payload, &w, 4);
                memcpy(payload + 4, &h, 4);
                memcpy(payload + 8, &seq, 4);
                uint8_t *out = payload + 12;
                for (int y = 0; y < DH; ++y) {
                    const char *src = data + (size_t)y * ibpl;
                    uint8_t *dst = out + (size_t)y * DW * 4;
                    for (int x = 0; x < DW; ++x) {
                        const unsigned char *p = (const unsigned char *)src + (size_t)x * 4;
                        dst[x * 4 + 0] = p[0];   /* X11 BGRX -> BGRA (App CGImage) */
                        dst[x * 4 + 1] = p[1];
                        dst[x * 4 + 2] = p[2];
                        dst[x * 4 + 3] = 255;
                    }
                }
                VFLRpcRequestHeader hdr = {
                    VFL_RPC_MAGIC, seq, VFL_OP_FRAME, (uint32_t)payload_len
                };
                if (write_full(fd, &hdr, sizeof(hdr)) != 0 ||
                    write_full(fd, payload, payload_len) != 0) {
                    close(fd); fd = -1;
                } else {
                    seq++;
                    /* 每次请求 host 会回响应头，读掉避免管道堆积 */
                    VFLRpcResponseHeader resp;
                    size_t got = 0;
                    while (got < sizeof(resp)) {
                        ssize_t r = read(fd, (char *)&resp + got, sizeof(resp) - got);
                        if (r <= 0) { close(fd); fd = -1; break; }
                        got += (size_t)r;
                    }
                }
            }
            XDestroyImage(img);
            msleep(100);   /* 10 fps */
        }
        XCloseDisplay(d);
    }
    free(payload);
    return 0;
}
