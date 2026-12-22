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
#include <sys/un.h>
#include <sys/stat.h>
#include <pthread.h>
#include <stdint.h>

#include "vfl_rpc_protocol.h"  /* 复用协议定义 */
#include "VFLANGLEBackend.h"
extern void (*vfl_hook_logf)(const char *fmt, ...);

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

/* 处理一个 RPC 请求（目前只有 PING，后续接 ANGLE） */
static void handle_request(int client, const VFLRpcRequestHeader *req,
                           const void *params) {
    VFLRpcResponseHeader resp = { VFL_RPC_MAGIC, req->seq, req->opcode, 0, 0 };
    /* 像素回传缓冲：动态大小，先支持到 640x480 RGBA（1.2MB），堆分配避免栈溢出 */
    static uint8_t *s_result = NULL;
    static uint32_t s_result_cap = 0;
    const uint32_t kNeedCap = 640 * 480 * 4;
    if (!s_result || s_result_cap < kNeedCap) {
        free(s_result);
        s_result = malloc(kNeedCap);
        s_result_cap = s_result ? kNeedCap : 0;
    }
    uint8_t *result = s_result;
    uint32_t rlen = 0;

    if (vfl_hook_logf) vfl_hook_logf("[VFL render] opcode=0x%x plen=%u",
                                      req->opcode, req->payload_len);
    switch (req->opcode) {
        case VFL_OP_PING:
            /* PONG：无返回值 */
            break;
        case VFL_OP_CREATE_CTX:
            resp.status = VFLANGLEInit();
            break;
        case VFL_GL_CLEAR_COLOR:
        case VFL_GL_CLEAR:
        case VFL_GL_VIEWPORT:
        case VFL_GL_ENABLE:
        case VFL_GL_DISABLE:
        /* glxgears 固定管线函数集 */
        case VFL_GL_BEGIN:
        case VFL_GL_END:
        case VFL_GL_MATRIX_MODE:
        case VFL_GL_LOAD_IDENTITY:
        case VFL_GL_PUSH_MATRIX:
        case VFL_GL_POP_MATRIX:
        case VFL_GL_ROTATEF:
        case VFL_GL_TRANSLATEF:
        case VFL_GL_TRANSLATED:
        case VFL_GL_VERTEX3F:
        case VFL_GL_NORMAL3F:
        case VFL_GL_SHADE_MODEL:
        case VFL_GL_DRAW_BUFFER:
        case VFL_GL_FRUSTUM:
        case VFL_GL_LIGHTFV:
        case VFL_GL_MATERIALFV:
        case VFL_GL_GET_STRING:
        case VFL_OP_FLUSH:
        case VFL_OP_READ_PIXELS:
            resp.status = VFLANGLECall(req->opcode, params, req->payload_len,
                                       result, &rlen);
            break;
        default:
            resp.status = -2;  /* 未知 opcode */
            break;
    }
    resp.result_len = rlen;
    write_full(client, &resp, sizeof(resp));
    if (rlen > 0) write_full(client, result, rlen);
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
    for (;;) {
        int client = accept(server, NULL, NULL);
        if (client < 0) {
            if (errno == EINTR) continue;
            break;
        }
        VFLRpcRequestHeader req;
        if (read_full(client, &req, sizeof(req)) && req.magic == VFL_RPC_MAGIC) {
            uint8_t *params = req.payload_len ? malloc(req.payload_len) : NULL;
            if (!params || read_full(client, params, req.payload_len)) {
                handle_request(client, &req, params);
            }
            free(params);
        }
        close(client);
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
