/* SPDX-License-Identifier: Apache-2.0
 * VFL GPU 转发协议：guest RPC client ↔ host ANGLE server
 *
 * 简单的二进制协议，over vsock。所有数值小端。
 */
#ifndef VFL_RPC_PROTOCOL_H
#define VFL_RPC_PROTOCOL_H

#include <stdint.h>

/* 传输格式：
 * [4 bytes: payload length N] [N bytes: payload]
 * payload 第一个字节是 opcode，后面是参数。
 */
#define VFL_RPC_MAGIC   0x56464c52U  /* "VFLR" */

/* 请求头 */
typedef struct {
    uint32_t magic;       /* VFL_RPC_MAGIC */
    uint32_t seq;         /* 请求序号，用于匹配响应 */
    uint32_t opcode;      /* GL/VK 函数号 */
    uint32_t payload_len; /* 后续参数长度 */
} VFLRpcRequestHeader;

/* 响应头 */
typedef struct {
    uint32_t magic;
    uint32_t seq;
    uint32_t opcode;
    int32_t  status;      /* 0=成功, 负=错误 */
    uint32_t result_len;  /* 返回值长度 */
} VFLRpcResponseHeader;

/* opcode 分段 */
#define VFL_OP_GL_BASE    0x1000
#define VFL_OP_VK_BASE    0x2000
#define VFL_OP_SYS_BASE   0x100

/* 系统 opcode */
#define VFL_OP_PING        (VFL_OP_SYS_BASE + 0)
#define VFL_OP_CREATE_CTX  (VFL_OP_SYS_BASE + 1)
#define VFL_OP_DESTROY_CTX (VFL_OP_SYS_BASE + 2)
#define VFL_OP_FLUSH       (VFL_OP_SYS_BASE + 3)
#define VFL_OP_READ_PIXELS (VFL_OP_SYS_BASE + 4)

/* GL opcode（只列最小 POC 需要的，后续扩展） */
#define VFL_GL_CLEAR_COLOR      (VFL_OP_GL_BASE + 0)
#define VFL_GL_CLEAR            (VFL_OP_GL_BASE + 1)
#define VFL_GL_VIEWPORT         (VFL_OP_GL_BASE + 2)
#define VFL_GL_ENABLE           (VFL_OP_GL_BASE + 3)
#define VFL_GL_DISABLE          (VFL_OP_GL_BASE + 4)
#define VFL_GL_CREATE_SHADER    (VFL_OP_GL_BASE + 5)
#define VFL_GL_SHADER_SOURCE    (VFL_OP_GL_BASE + 6)
#define VFL_GL_COMPILE_SHADER   (VFL_OP_GL_BASE + 7)
#define VFL_GL_CREATE_PROGRAM   (VFL_OP_GL_BASE + 8)
#define VFL_GL_LINK_PROGRAM     (VFL_OP_GL_BASE + 9)
#define VFL_GL_USE_PROGRAM      (VFL_OP_GL_BASE + 10)
#define VFL_GL_CREATE_BUFFER    (VFL_OP_GL_BASE + 11)
#define VFL_GL_BIND_BUFFER      (VFL_OP_GL_BASE + 12)
#define VFL_GL_BUFFER_DATA      (VFL_OP_GL_BASE + 13)
#define VFL_GL_DRAW_ARRAYS      (VFL_OP_GL_BASE + 14)
#define VFL_GL_DRAW_ELEMENTS    (VFL_OP_GL_BASE + 15)
#define VFL_GL_SWAP_BUFFERS     (VFL_OP_GL_BASE + 16)

/* 默认 vsock 端口（guest → host） */
#define VFL_VSOCK_PORT  6666

#endif /* VFL_RPC_PROTOCOL_H */
