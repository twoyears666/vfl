/* SPDX-License-Identifier: Apache-2.0
 * VFL host 渲染服务：在 VMM 进程里开 unix socket，接收 guest RPC 请求，
 * 调用 ANGLE（GL/VK → Metal）执行。
 *
 * 编译进 LaunchServicesCompat.dylib（VMM hook）。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <sys/un.h>
#include <sys/stat.h>
#include <pthread.h>
#include <stdint.h>

#include "vfl_rpc_protocol.h"  /* 复用协议定义 */
#include "VFLANGLEBackend.h"
#include "VFLVulkanBackend.h"
#include "VFLGLDispatch.h"
#include "gl_opcodes.h"
extern void (*vfl_hook_logf)(const char *fmt, ...);
extern int VFLVkCaptureDesktop(const char *path);

#define VFL_RENDER_SOCKET "/var/mobile/Media/VFL/run/render.sock"

static int g_server_started = 0;

/* 读取精确 n 字节 */
static int read_full(int fd, void *buf, size_t n) {
    size_t off = 0;
    while (off < n) {
        ssize_t r = read(fd, (char *)buf + off, n - off);
        if (r <= 0) return 0;
        off += r;
    }
    return 1;
}

static int write_full(int fd, const void *buf, size_t n) {
    size_t off = 0;
    while (off < n) {
        ssize_t w = write(fd, (const char *)buf + off, n - off);
        if (w <= 0) return 0;
        off += w;
    }
    return 1;
}

/* 后端（ANGLE / Vulkan）有进程级全局状态，并发调用必须串行化。
 * 但网络读写不持锁：某个客户端卡住只会阻塞它自己的线程。 */
static pthread_mutex_t g_backend_lock = PTHREAD_MUTEX_INITIALIZER;
/* 卡死诊断：记录当前后端调用及其开始时间，看门狗定期检查 */
static volatile uint32_t g_cur_opcode = 0;
static volatile uint64_t g_cur_start_ms = 0;

static uint64_t vfl_now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)(ts.tv_nsec / 1000000);
}

static void *watchdog_thread(void *arg) {
    (void)arg;
    for (;;) {
        sleep(5);
        uint32_t op = g_cur_opcode;
        if (!op) continue;
        uint64_t held = vfl_now_ms() - g_cur_start_ms;
        if (held > 5000 && vfl_hook_logf)
            vfl_hook_logf("[VFL render] WEDGE opcode=0x%x held=%llums", op, (unsigned long long)held);
    }
    return NULL;
}

/* host 直接抓桌面帧线程：每 100ms 从当前 color attachment VkImage 读回，
 * 写 frame.rgba 供 App 显示，不需要 guest 的 XGetImage / vsock 帧回传。 */
static void *desktop_capture_thread(void *arg) {
    (void)arg;
    for (;;) {
        usleep(100000);
        pthread_mutex_lock(&g_backend_lock);
        VFLVkCaptureDesktop("/var/mobile/Media/VFL/run/frame.rgba");
        pthread_mutex_unlock(&g_backend_lock);
    }
    return NULL;
}

/* 处理一个 RPC 请求（目前只有 PING，后续接 ANGLE） */
static int handle_request(int client, const VFLRpcRequestHeader *req,
                          const void *params) {
    VFLRpcResponseHeader resp = { VFL_RPC_MAGIC, req->seq, req->opcode, 0, 0 };
    /* 像素回传缓冲：每线程一份，避免多客户端并发时互相覆盖 */
    static __thread uint8_t *s_result = NULL;
    static __thread uint32_t s_result_cap = 0;
    const uint32_t kNeedCap = 1600 * 1200 * 4;
    if (!s_result || s_result_cap < kNeedCap) {
        free(s_result);
        s_result = malloc(kNeedCap);
        s_result_cap = s_result ? kNeedCap : 0;
    }
    uint8_t *result = s_result;
    /* rlen 既是输入（result 容量）也是输出（实际长度）：GL dispatch 用它当容量检查，
     * VK 路径会直接覆盖成实际长度。 */
    uint32_t rlen = s_result_cap;

    if (vfl_hook_logf) vfl_hook_logf("[VFL render] opcode=0x%x plen=%u",
                                      req->opcode, req->payload_len);
    /* 所有 GL opcode（≥ VFL_GL_OP_BASE）走生成的 dispatch；系统 opcode 单独处理。 */
    if (req->opcode == VFL_OP_FRAME) {
        /* guest 桌面帧流：payload = [w u32][h u32][seq u32][RGBA bytes]
         * 落盘到 frame.rgba（临时文件 + rename 原子替换），App 侧按帧读取显示。 */
        if (req->payload_len >= 12 && params) {
            const char *tmp = "/var/mobile/Media/VFL/run/frame.rgba.tmp";
            const char *dst = "/var/mobile/Media/VFL/run/frame.rgba";
            FILE *f = fopen(tmp, "wb");
            if (f) {
                fwrite(params, 1, req->payload_len, f);
                fclose(f);
                rename(tmp, dst);
            }
        }
        rlen = 0;
    } else if (req->opcode == VFL_OP_PING) {
        rlen = 0;  /* PONG：无返回值 */
    } else if (req->opcode == VFL_OP_CREATE_CTX) {
        pthread_mutex_lock(&g_backend_lock);
        resp.status = VFLANGLEInit();
        pthread_mutex_unlock(&g_backend_lock);
        rlen = 0;
    } else if (req->opcode == VFL_OP_FLUSH || req->opcode == VFL_OP_READ_PIXELS ||
               (req->opcode >= VFL_GL_OP_BASE &&
                req->opcode < VFL_GL_OP_BASE + gVFLGLDispatchCount)) {
        pthread_mutex_lock(&g_backend_lock);
        resp.status = VFLANGLECall(req->opcode, params, req->payload_len,
                                   result, &rlen);
        pthread_mutex_unlock(&g_backend_lock);
    } else if (req->opcode >= VFL_OP_VK_BASE && req->opcode < VFL_OP_VK_BASE + 0x2000) {
        pthread_mutex_lock(&g_backend_lock);
        g_cur_opcode = req->opcode; g_cur_start_ms = vfl_now_ms();
        resp.status = VFLVulkanCall(req->opcode, params, req->payload_len,
                                    result, &rlen);
        g_cur_opcode = 0;
        pthread_mutex_unlock(&g_backend_lock);
    } else {
        resp.status = -2;  /* 未知 opcode */
    }
    resp.result_len = rlen;
    if (!write_full(client, &resp, sizeof(resp))) return 0;
    if (rlen > 0 && !write_full(client, result, rlen)) return 0;
    return 1;
}

/* 每个连接一个线程：单个客户端卡住（或响应写不出去）不会堵死整个 GPU 桥 */
static void *client_thread(void *arg) {
    int client = (int)(intptr_t)arg;
    struct timeval tv;
    tv.tv_sec = 300;   /* 空闲连接 5 分钟回收（guest 侧会重连） */
    tv.tv_usec = 0;
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    tv.tv_sec = 30;
    setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
    /* 一条连接可以连续承载多个请求（guest 每线程复用连接） */
    for (;;) {
        VFLRpcRequestHeader req;
        if (!read_full(client, &req, sizeof(req))) break;
        if (req.magic != VFL_RPC_MAGIC) break;
        uint8_t *params = NULL;
        int ok = 1;
        if (req.payload_len) {
            params = malloc(req.payload_len);
            ok = params && read_full(client, params, req.payload_len);
        }
        if (!ok) { free(params); break; }
        int wr = handle_request(client, &req, params);
        free(params);
        if (!wr) break;
    }
    close(client);
    return NULL;
}

static void *server_thread(void *arg) {
    (void)arg;
    /* 确保 socket 目录存在（rootless 下 /var/mobile/... 映射到 /var/jb/var/mobile/...） */
    mkdir("/var/mobile/Media/VFL/run", 0777);
    mkdir("/var/jb/var/mobile/Media/VFL/run", 0777);
    unlink(VFL_RENDER_SOCKET);
    int server = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server < 0) return NULL;
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strlcpy(addr.sun_path, VFL_RENDER_SOCKET, sizeof(addr.sun_path));
    if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) < 0 ||
        chmod(VFL_RENDER_SOCKET, 0666) < 0 ||
        listen(server, 16) < 0) {
        close(server);
        return NULL;
    }
    pthread_t wtid;
    if (pthread_create(&wtid, NULL, watchdog_thread, NULL) == 0)
        pthread_detach(wtid);
    pthread_t ctid_cap;
    if (pthread_create(&ctid_cap, NULL, desktop_capture_thread, NULL) == 0)
        pthread_detach(ctid_cap);
    for (;;) {
        int client = accept(server, NULL, NULL);
        if (client < 0) {
            if (errno == EINTR) continue;
            break;
        }
        pthread_t ctid;
        if (pthread_create(&ctid, NULL, client_thread, (void *)(intptr_t)client) == 0) {
            pthread_detach(ctid);
        } else {
            close(client);
        }
    }
    close(server);
    unlink(VFL_RENDER_SOCKET);
    return NULL;
}

void VFLRenderServerStart(void) {
    if (__atomic_exchange_n(&g_server_started, 1, __ATOMIC_ACQ_REL)) return;
    pthread_t tid;
    pthread_create(&tid, NULL, server_thread, NULL);
    pthread_detach(tid);
}
