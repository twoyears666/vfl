/* SPDX-License-Identifier: Apache-2.0
 * VFL RPC client：guest 侧 GL/VK 转发层使用的 vsock 客户端。
 *
 * 重要：host render server 是「一个连接一个请求」（处理完即 close），
 * 所以这里每次 vfl_rpc_call 都新建连接，不复用 fd。
 */
#include "vfl_rpc_protocol.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <errno.h>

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

static uint32_t g_seq = 0;

static int connect_once(void) {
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
    return fd;
}

static int read_full(int fd, void *buf, size_t n) {
    size_t off = 0;
    while (off < n) {
        ssize_t r = read(fd, (char *)buf + off, n - off);
        if (r <= 0) return -1;
        off += (size_t)r;
    }
    return 0;
}

/* 发送一个 opcode + 参数，等待响应。result 缓冲区由调用方提供，*rlen 是容量（返回时是实际长度）。 */
int vfl_rpc_call(uint32_t opcode, const void *params, uint32_t plen,
                 void *result, uint32_t *rlen) {
    int fd = connect_once();
    if (fd < 0) return -1;

    VFLRpcRequestHeader req = { VFL_RPC_MAGIC, ++g_seq, opcode, plen };
    if (write(fd, &req, sizeof(req)) != (ssize_t)sizeof(req)) { close(fd); return -1; }
    if (plen > 0 && write(fd, params, plen) != (ssize_t)plen) { close(fd); return -1; }

    VFLRpcResponseHeader resp;
    if (read_full(fd, &resp, sizeof(resp)) != 0) { close(fd); return -1; }
    if (resp.magic != VFL_RPC_MAGIC || resp.seq != req.seq) { close(fd); return -1; }
    int status = resp.status;
    if (status == 0 && resp.result_len > 0 && result && rlen) {
        uint32_t want = resp.result_len < *rlen ? resp.result_len : *rlen;
        if (read_full(fd, result, want) != 0) { close(fd); return -1; }
        *rlen = want;
    }
    close(fd);
    return status;
}

/* 兼容旧接口（vfl-run 等可能引用） */
int vfl_rpc_connect(void) { return 0; }  /* 每次 call 自建连接，无需持久连接 */
void vfl_rpc_close(void) {}
