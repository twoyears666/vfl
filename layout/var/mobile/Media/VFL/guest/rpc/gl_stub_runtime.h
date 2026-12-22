/* SPDX-License-Identifier: Apache-2.0
 * GL stub 运行时：通用参数序列化（配合 gen_gl_stubs.py 生成的代码）。
 * 标量直接 memcpy；指针按值传递（host 侧需要 guest 内存映射才能解引用）。
 */
#ifndef GL_STUB_RUNTIME_H
#define GL_STUB_RUNTIME_H

#include <stdint.h>
#include <string.h>
#include "vfl_rpc_protocol.h"
#include "gl_types.h"

/* 前向声明（vfl_rpc_client.c 提供） */
int vfl_rpc_call(uint32_t opcode, const void *params, uint32_t plen,
                 void *result, uint32_t *rlen);

/* 每个 stub 的上下文 */
typedef struct {
    uint8_t  buf[4096];   /* 参数 buffer */
    uint32_t off;         /* 当前偏移 */
    uint32_t opcode;      /* 函数号（由函数名 hash 或查表） */
} GLStubCtx;
static GLStubCtx g_ctx;

#define GL_STUB_ENTER(fnname) \
    do { \
        g_ctx.off = 0; \
        g_ctx.opcode = VFL_GL_OPCODE_##fnname; \
    } while (0)

/* 标量参数：按实际大小 memcpy */
#define GL_STUB_PARAM(p) \
    do { \
        uint32_t _sz = sizeof(p); \
        memcpy(g_ctx.buf + g_ctx.off, &(p), _sz); \
        g_ctx.off += _sz; \
    } while (0)

/* 指针参数：先写指针值（host 侧通过共享内存/映射解引用）。
 * TODO: 对已知长度的字符串/数据做深拷贝 */
#define GL_STUB_PARAM_PTR(p) \
    do { \
        uintptr_t _ptr = (uintptr_t)(p); \
        memcpy(g_ctx.buf + g_ctx.off, &_ptr, sizeof(_ptr)); \
        g_ctx.off += sizeof(_ptr); \
    } while (0)

/* 发起 RPC 调用 */
#define GL_STUB_CALL() \
    do { \
        vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, NULL, NULL); \
    } while (0)

#endif /* GL_STUB_RUNTIME_H */
