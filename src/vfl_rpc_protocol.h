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
#define VFL_OP_FRAME       (VFL_OP_SYS_BASE + 5)
/* 呈现：host 渲染器把当前帧直接发布给 App 显示（payload: x,y,w,h 四个 int32） */
#define VFL_OP_PRESENT     (VFL_OP_SYS_BASE + 6)

/* GL opcode 由 gl_opcodes.h 生成（VFL_GL_OP_BASE + 函数索引），
 * 与 guest 侧 gl_stubs.c 的 VFL_GL_OPCODE_glXXX 一一对应。 */

/* 立即模式批量绘制（guest 累积顶点 → host GLES1 client arrays） */
#define VFL_OP_GL_IMMEDIATE 0x1F00

/* 默认 vsock 端口（guest → host） */
#define VFL_VSOCK_PORT  6666

#endif /* VFL_RPC_PROTOCOL_H */
