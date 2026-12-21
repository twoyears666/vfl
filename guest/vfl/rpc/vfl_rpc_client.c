/* SPDX-License-Identifier: Apache-2.0
 * VFL RPC client：guest 侧 GL/VK 转发层使用的 vsock 客户端。
 * 目前只实现传输骨架，GL 函数拦截在 libGL override 里做。
 */
#include "vfl_rpc_protocol.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <errno.h>

/* vsock 地址族（Linux AF_VSOCK = 40） */
#ifndef AF_VSOCK
#define AF_VSOCK 40
#endif
struct sockaddr_vm {
    unsigned short svm_family;
    unsigned short svm_reserved1;
    unsigned int   svm_port;
    unsigned int   svm_cid;
    unsigned char  svm_zero[16];
};
#define VMADDR_CID_HOST 2

static int g_fd = -1;
static uint32_t g_seq = 0;

int vfl_rpc_connect(void) {
    if (g_fd >= 0) return 0;
    int fd = socket(AF_VSOCK, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    struct sockaddr_vm addr;
    memset(&addr, 0, sizeof(addr));
    addr.svm_family = AF_VSOCK;
    addr.svm_port = VFL_VSOCK_PORT;
    addr.svm_cid = VMADDR_CID_HOST;
    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        close(fd);
        return -1;
    }
    g_fd = fd;
    /* ping 验证 */
    VFLRpcRequestHeader req = { VFL_RPC_MAGIC, 0, VFL_OP_PING, 0 };
    if (write(g_fd, &req, sizeof(req)) != sizeof(req)) {
        close(g_fd); g_fd = -1; return -1;
    }
    VFLRpcResponseHeader resp;
    if (read(g_fd, &resp, sizeof(resp)) != sizeof(resp) || resp.status != 0) {
        close(g_fd); g_fd = -1; return -1;
    }
    return 0;
}

/* 发送一个 opcode + 参数，等待响应。result 缓冲区由调用方提供。 */
int vfl_rpc_call(uint32_t opcode, const void *params, uint32_t plen,
                 void *result, uint32_t *rlen) {
    if (g_fd < 0 && vfl_rpc_connect() < 0) return -1;
    VFLRpcRequestHeader req = { VFL_RPC_MAGIC, ++g_seq, opcode, plen };
    if (write(g_fd, &req, sizeof(req)) != sizeof(req)) return -1;
    if (plen > 0 && write(g_fd, params, plen) != (ssize_t)plen) return -1;

    VFLRpcResponseHeader resp;
    if (read(g_fd, &resp, sizeof(resp)) != sizeof(resp)) return -1;
    if (resp.magic != VFL_RPC_MAGIC || resp.seq != req.seq) return -1;
    if (resp.status != 0) return resp.status;
    if (resp.result_len > 0 && result) {
        uint32_t want = resp.result_len < *rlen ? resp.result_len : *rlen;
        if (read(g_fd, result, want) != (ssize_t)want) return -1;
        *rlen = want;
    }
    return 0;
}

void vfl_rpc_close(void) {
    if (g_fd >= 0) close(g_fd);
    g_fd = -1;
}
