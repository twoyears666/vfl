/* SPDX-License-Identifier: Apache-2.0
 * 渲染器库导入层：按 arm64 / arm64e 切片支持情况自动切换加载方式。
 *
 * 模式（VFL_GPU_ARCH_MODE 环境变量或 /var/mobile/Media/VFL/run/gpu-arch-mode 文件可指定）：
 *   auto   ：有 arm64e 切片 → 进程内 dlopen；只有 arm64 → 外部纯 arm64 辅助进程加载（默认）
 *   arm64e ：强制进程内 dlopen（无 arm64e 切片时报错）
 *   arm64  ：强制外部纯 arm64 辅助进程加载（即使库本身有 arm64e 切片）
 *
 * 远端模式只能调用普通 C 签名入口（vfl_gpu_lib_call 最多 4 个 u64 参数、返回 u64），
 * 返回的是远端进程内的指针不能跨进程直接解引用，仅适合简单的 init/查询类函数；
 * 真正复杂的渲染后端跨进程模式应使用带共享内存协议的专用渲染 server。
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <dlfcn.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/wait.h>

extern char **environ;

/* 与 src/vfl_render_helper.c 保持一致的协议结构 */
typedef struct {
    uint32_t op, slot;
    uint64_t a0, a1, a2, a3;
    char name[128];
} vfl_helper_req;

typedef struct {
    int64_t result, info;
} vfl_helper_rep;

typedef struct {
    uint32_t magic;     /* 'VLIB' */
    int remote;         /* 0 = 进程内 arm64e；1 = 外部 arm64 辅助进程 */
    void *local;        /* 进程内 dlopen 句柄 */
    int slot;           /* 远端库在辅助进程里的句柄槽号 */
} vfl_gpu_lib;

#define VFL_LIB_MAGIC 0x564C4955u
#define HELPER_PATH "/var/jb/Applications/VFL.app/Frameworks/vfl-render-helper"
#define HELPER_SOCK "/var/mobile/Media/VFL/run/gpu-arch-helper.sock"
#define HELPER_PIDFILE "/var/mobile/Media/VFL/run/gpu-arch-helper.pid"

/* 解析 Mach-O 头返回切片掩码：bit0 = 有 arm64（非 e），bit1 = 有 arm64e */
int vfl_macho_slice_mask(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    unsigned char hdr[32];
    if (fread(hdr, 1, sizeof(hdr), f) != sizeof(hdr)) { fclose(f); return 0; }
    uint32_t magic_le;
    memcpy(&magic_le, hdr, 4);
    int mask = 0;
    if (magic_le == 0xfeedfacf) {
        /* 单切片 64 位 Mach-O（主机端是小端） */
        uint32_t cpu, sub;
        memcpy(&cpu, hdr + 4, 4);
        memcpy(&sub, hdr + 8, 4);
        if (cpu == 0x0100000c) {
            if ((sub & 0xffffff) == 2) mask |= 2;
            else mask |= 1;
        }
    } else if (magic_le == 0xbebafeca || magic_le == 0xbfbabeca) {
        /* fat/fat64 头，字段为大端 */
        int is64 = (magic_le == 0xbfbabeca);
        uint32_t nfat = ((uint32_t)hdr[4] << 24) | (hdr[5] << 16) | (hdr[6] << 8) | hdr[7];
        size_t off = is64 ? 32 : 20;
        if (nfat > 32) nfat = 32;
        for (uint32_t i = 0; i < nfat; i++) {
            unsigned char ah[32];
            fseek(f, (long)(off + i * (is64 ? 32 : 20)), SEEK_SET);
            if (fread(ah, 1, 8, f) != 8) break;
            uint32_t cpu = (ah[0] << 24) | (ah[1] << 16) | (ah[2] << 8) | ah[3];
            uint32_t sub = (ah[4] << 24) | (ah[5] << 16) | (ah[6] << 8) | ah[7];
            if (cpu == 0x0100000c) {
                if ((sub & 0xffffff) == 2) mask |= 2;
                else mask |= 1;
            }
        }
    }
    fclose(f);
    return mask;
}

static int vfl_send_req(int fd, const vfl_helper_req *req, vfl_helper_rep *rep) {
    size_t n = sizeof(*req);
    const char *p = (const char *)req;
    while (n) {
        ssize_t w = write(fd, p, n);
        if (w <= 0) return -1;
        p += w; n -= (size_t)w;
    }
    size_t rn = sizeof(*rep);
    char *r = (char *)rep;
    while (rn) {
        ssize_t got = read(fd, r, rn);
        if (got <= 0) return -1;
        r += got; rn -= (size_t)got;
    }
    return 0;
}

/* 启动（或复用）常驻 arm64 辅助进程；返回已连接的 fd 或 -1 */
static int vfl_helper_connect_start(char *err, size_t errsz) {
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    struct sockaddr_un sa;
    memset(&sa, 0, sizeof(sa));
    sa.sun_family = AF_UNIX;
    strncpy(sa.sun_path, HELPER_SOCK, sizeof(sa.sun_path) - 1);
    if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) == 0) {
        vfl_helper_req req = {0}; req.op = 1;
        vfl_helper_rep rep = {0};
        if (vfl_send_req(fd, &req, &rep) == 0 && rep.result == 0xA64) return fd;
        close(fd);
    }
    close(fd);
    unlink(HELPER_SOCK);
    char *args[] = { (char *)HELPER_PATH, (char *)"--sock", (char *)HELPER_SOCK, NULL };
    pid_t pid = 0;
    int sp = posix_spawn(&pid, HELPER_PATH, NULL, NULL, args, environ);
    if (sp != 0) {
        snprintf(err, errsz, "posix_spawn arm64 helper failed: %s", strerror(sp));
        return -1;
    }
    FILE *pf = fopen(HELPER_PIDFILE, "w");
    if (pf) { fprintf(pf, "%d\n", (int)pid); fclose(pf); }
    for (int i = 0; i < 100; i++) {
        usleep(50 * 1000);
        fd = socket(AF_UNIX, SOCK_STREAM, 0);
        if (fd < 0) return -1;
        if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) == 0) {
            vfl_helper_req req = {0}; req.op = 1;
            vfl_helper_rep rep = {0};
            if (vfl_send_req(fd, &req, &rep) == 0) {
                if (rep.result != 0xA64) {
                    snprintf(err, errsz, "helper 不是纯 arm64 进程（PING=0x%llx）", (unsigned long long)rep.result);
                    close(fd);
                    return -1;
                }
                return fd;
            }
        }
        close(fd);
        fd = -1;
    }
    snprintf(err, errsz, "arm64 helper socket connect timeout");
    return -1;
}

static int g_helper_fds[64];
static int g_helper_ref = 0;

vfl_gpu_lib *vfl_gpu_import(const char *path, const char *mode, char *err, size_t errsz) {
    if (!path) return NULL;
    if (!mode || !mode[0]) {
        mode = getenv("VFL_GPU_ARCH_MODE");
    }
    char modebuf[32];
    if (!mode || !mode[0]) {
        FILE *f = fopen("/var/mobile/Media/VFL/run/gpu-arch-mode", "r");
        if (f) { if (fscanf(f, "%31s", modebuf) != 1) modebuf[0] = 0; fclose(f); mode = modebuf; }
    }
    if (!mode || !mode[0]) mode = "auto";

    int mask = vfl_macho_slice_mask(path);
    int want_remote = 0;
    if (!strcmp(mode, "arm64")) {
        want_remote = 1;
        if (!(mask & 1)) {
            snprintf(err, errsz, "指定 arm64 模式但 %s 无 arm64 切片", path);
            return NULL;
        }
    } else if (!strcmp(mode, "arm64e")) {
        if (!(mask & 2)) {
            snprintf(err, errsz, "指定 arm64e 模式但 %s 无 arm64e 切片", path);
            return NULL;
        }
    } else {
        /* auto：有 arm64e 就进程内加载，否则若只有 arm64 就切外部进程 */
        want_remote = !(mask & 2);
        if (!mask) {
            snprintf(err, errsz, "%s 没有 arm64/arm64e 切片", path);
            return NULL;
        }
    }

    vfl_gpu_lib *lib = calloc(1, sizeof(*lib));
    if (!lib) return NULL;
    lib->magic = VFL_LIB_MAGIC;
    if (!want_remote) {
        lib->local = dlopen(path, RTLD_NOW | RTLD_GLOBAL);
        if (!lib->local) {
            snprintf(err, errsz, "dlopen %s 失败: %s", path, dlerror());
            free(lib);
            return NULL;
        }
        lib->remote = 0;
        return lib;
    }

    int fd = vfl_helper_connect_start(err, errsz);
    if (fd < 0) { free(lib); return NULL; }
    vfl_helper_req req = {0}; req.op = 2;
    strncpy(req.name, path, sizeof(req.name) - 1);
    vfl_helper_rep rep = {0};
    if (vfl_send_req(fd, &req, &rep) != 0 || rep.result < 0) {
        snprintf(err, errsz, "arm64 辅助进程内 dlopen %s 失败（错误码 %lld）", path, (long long)rep.result);
        close(fd);
        free(lib);
        return NULL;
    }
    lib->remote = 1;
    lib->slot = (int)rep.result;
    if (lib->slot >= 64) { close(fd); free(lib); return NULL; }
    g_helper_fds[lib->slot] = fd;
    g_helper_ref++;
    return lib;
}

void *vfl_gpu_lib_handle(vfl_gpu_lib *lib) {
    if (!lib || lib->magic != VFL_LIB_MAGIC || lib->remote) return NULL;
    return lib->local;
}

int vfl_gpu_lib_is_remote(vfl_gpu_lib *lib) {
    return (lib && lib->magic == VFL_LIB_MAGIC) ? lib->remote : 0;
}

uint64_t vfl_gpu_lib_call(vfl_gpu_lib *lib, const char *sym,
                          uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (!lib || lib->magic != VFL_LIB_MAGIC || !sym) return 0;
    if (!lib->remote) {
        void *fp = dlsym(lib->local, sym);
        if (!fp) return 0;
        return ((uint64_t (*)(uint64_t, uint64_t, uint64_t, uint64_t))fp)(a0, a1, a2, a3);
    }
    if (lib->slot >= 64) return 0;
    int fd = g_helper_fds[lib->slot];
    if (fd <= 0) return 0;
    vfl_helper_req req = {0};
    req.op = 4; req.slot = (uint32_t)lib->slot;
    req.a0 = a0; req.a1 = a1; req.a2 = a2; req.a3 = a3;
    strncpy(req.name, sym, sizeof(req.name) - 1);
    vfl_helper_rep rep = {0};
    if (vfl_send_req(fd, &req, &rep) != 0) return 0;
    return (uint64_t)rep.result;
}

void vfl_gpu_unimport(vfl_gpu_lib *lib) {
    if (!lib || lib->magic != VFL_LIB_MAGIC) return;
    if (lib->remote) {
        if (lib->slot >= 0 && lib->slot < 64 && g_helper_fds[lib->slot] > 0) {
            int fd = g_helper_fds[lib->slot];
            vfl_helper_req req = {0}; req.op = 3; req.slot = (uint32_t)lib->slot;
            vfl_helper_rep rep = {0};
            vfl_send_req(fd, &req, &rep);
            close(fd);
            g_helper_fds[lib->slot] = 0;
        }
    } else if (lib->local) {
        dlclose(lib->local);
    }
    lib->magic = 0;
    free(lib);
}

/* 启动自检：打印导入模块对当前已安装渲染相关库的切片探测结果（只记录，不改动现有加载） */
void VFLRendererImportProbe(const char *log_path) {
    static const char *libs[] = {
        "/var/jb/var/mobile/Media/VFL/gpu/angle/libGLESv2.dylib",
        "/var/jb/var/mobile/Media/VFL/gpu/virgl/libvirglrenderer.1.dylib",
        "/var/jb/var/mobile/Media/VFL/gpu/epoxy/libepoxy.0.dylib",
    };
    for (unsigned i = 0; i < sizeof(libs) / sizeof(libs[0]); i++) {
        int m = vfl_macho_slice_mask(libs[i]);
        int fd = open(log_path, O_WRONLY | O_CREAT | O_APPEND, 0666);
        if (fd >= 0) {
            char line[256];
            int n = snprintf(line, sizeof(line),
                             "[VFL import] %s slices mask=0x%x -> %s\n",
                             libs[i], m, (m & 2) ? "进程内 arm64e (auto)" : "外部 arm64 辅助进程 (auto)");
            ssize_t w = write(fd, line, (size_t)n);
            (void)w;
            close(fd);
        }
    }
}
