/* SPDX-License-Identifier: Apache-2.0
 * 纯 arm64 渲染库辅助进程（由 VFLRendererImport.c 按需拉起）。
 *
 * 为什么存在：
 * VMM 进程是 arm64e（带指针认证），iOS 不允许把纯 arm64 的 dylib 加载进 arm64e 进程。
 * 本程序刻意只编译成 arm64 单切片（cputype=CPU_TYPE_ARM64, cpusubtype=0），内核用
 * posix_spawn 拉起时以纯 arm64 进程运行，于是可以正常 dlopen 纯 arm64 的渲染库，
 * 再通过本地 Unix socket 为 arm64e 宿主提供调用服务（不做指令转译）。
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <dlfcn.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/stat.h>

typedef struct {
    uint32_t op;        /* 1=PING 2=DLOPEN 3=DLCLOSE 4=CALL */
    uint32_t slot;      /* DLOPEN/DLCLOSE/CALL 的句柄槽号；CALL 且 slot=0xffffffff 时用 RTLD_DEFAULT */
    uint64_t a0, a1, a2, a3;
    char name[128];     /* DLOPEN 路径或 CALL 符号名 */
} vfl_helper_req;

typedef struct {
    int64_t result;
    int64_t info;
} vfl_helper_rep;

static void *g_handles[64];

static int read_full(int fd, void *buf, size_t n) {
    size_t got = 0;
    while (got < n) {
        ssize_t r = read(fd, (char *)buf + got, n - got);
        if (r <= 0) return -1;
        got += (size_t)r;
    }
    return 0;
}

static int write_full(int fd, const void *buf, size_t n) {
    size_t put = 0;
    while (put < n) {
        ssize_t w = write(fd, (const char *)buf + put, n - put);
        if (w <= 0) return -1;
        put += (size_t)w;
    }
    return 0;
}

static void serve_client(int fd) {
    for (;;) {
        vfl_helper_req req;
        vfl_helper_rep rep;
        memset(&rep, 0, sizeof(rep));
        if (read_full(fd, &req, sizeof(req)) != 0) break;
        switch (req.op) {
            case 1: { /* PING：返回自身编译时架构标识，证明宿主进程确实是 arm64 */
#ifdef __arm64e__
                rep.result = 0xE64;
#else
                rep.result = 0xA64;
#endif
                break;
            }
            case 2: { /* DLOPEN */
                req.name[sizeof(req.name) - 1] = '\0';
                int slot = -1;
                for (int i = 0; i < 64; i++) if (!g_handles[i]) { slot = i; break; }
                if (slot < 0) { rep.result = -10; break; }
                void *h = dlopen(req.name, RTLD_NOW | RTLD_LOCAL);
                if (!h) { dlerror(); rep.result = -11; break; }
                g_handles[slot] = h;
                rep.result = slot;
                break;
            }
            case 3: { /* DLCLOSE */
                if (req.slot < 64 && g_handles[req.slot]) {
                    dlclose(g_handles[req.slot]);
                    g_handles[req.slot] = NULL;
                    rep.result = 0;
                } else rep.result = -1;
                break;
            }
            case 4: { /* CALL：调用标准 4 参 C 入口（仅无指针返回回调的简单接口） */
                req.name[sizeof(req.name) - 1] = '\0';
                void *h = (req.slot == 0xffffffffu) ? RTLD_DEFAULT
                        : (req.slot < 64 ? g_handles[req.slot] : NULL);
                void *fp = h ? dlsym(h, req.name) : NULL;
                if (!fp) { rep.result = -20; break; }
                typedef uint64_t (*fn4)(uint64_t, uint64_t, uint64_t, uint64_t);
                rep.result = (int64_t)((fn4)fp)(req.a0, req.a1, req.a2, req.a3);
                break;
            }
            default:
                rep.result = -99;
                break;
        }
        if (write_full(fd, &rep, sizeof(rep)) != 0) break;
    }
}

int main(int argc, char **argv) {
    const char *sockpath = NULL;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--sock") && i + 1 < argc) sockpath = argv[++i];
    }
    if (!sockpath || strlen(sockpath) >= sizeof(((struct sockaddr_un *)0)->sun_path)) {
        fprintf(stderr, "usage: vfl-render-helper --sock <unix-socket-path>\n");
        return 2;
    }
    unlink(sockpath);
    int srv = socket(AF_UNIX, SOCK_STREAM, 0);
    if (srv < 0) return 1;
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, sockpath, sizeof(addr.sun_path) - 1);
    if (bind(srv, (struct sockaddr *)&addr, sizeof(addr)) != 0 || listen(srv, 4) != 0) {
        perror("bind/listen");
        return 1;
    }
    chmod(sockpath, 0660);
    for (;;) {
        int fd = accept(srv, NULL, NULL);
        if (fd < 0) {
            if (errno == EINTR) continue;
            break;
        }
        serve_client(fd);
        close(fd);
    }
    close(srv);
    return 0;
}
