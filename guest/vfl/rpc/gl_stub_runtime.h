/* SPDX-License-Identifier: Apache-2.0
 * GL stub 运行时（guest 侧）：参数打包 + RPC 调用。
 * 与 host 侧 VFLGLDispatch.h 的读布局严格对称。
 */
#ifndef GL_STUB_RUNTIME_H
#define GL_STUB_RUNTIME_H

#include <stdint.h>
#include <string.h>
#include <dlfcn.h>
#include "vfl_rpc_protocol.h"
#include "gl_types.h"
#include "gl_opcodes.h"

int vfl_rpc_call(uint32_t opcode, const void *params, uint32_t plen,
                 void *result, uint32_t *rlen);

typedef struct {
    uint8_t  buf[4096];
    uint32_t off;
    uint32_t opcode;
} GLStubCtx;
static GLStubCtx g_ctx;

#define GL_STUB_ENTER(fnname) \
    do { g_ctx.off = 0; g_ctx.opcode = VFL_GL_OPCODE_##fnname; } while (0)

/* 标量参数 */
#define GL_STUB_PARAM(p) \
    do { \
        uint32_t _sz = (uint32_t)sizeof(p); \
        if (g_ctx.off + _sz <= sizeof(g_ctx.buf)) { \
            memcpy(g_ctx.buf + g_ctx.off, &(p), _sz); \
            g_ctx.off += _sz; \
        } \
    } while (0)

/* 指针参数：[8 字节指针][4 字节长度][数据] */
#define GL_STUB_PARAM_PTR(p, len_expr) \
    do { \
        uintptr_t _ptr = (uintptr_t)(p); \
        uint32_t _len = (uint32_t)(len_expr); \
        if (g_ctx.off + 12 <= sizeof(g_ctx.buf)) { \
            memcpy(g_ctx.buf + g_ctx.off, &_ptr, 8); g_ctx.off += 8; \
            memcpy(g_ctx.buf + g_ctx.off, &_len, 4); g_ctx.off += 4; \
            if (_len > 0 && (p) != NULL && g_ctx.off + _len <= sizeof(g_ctx.buf)) { \
                memcpy(g_ctx.buf + g_ctx.off, (const void *)(p), _len); \
                g_ctx.off += _len; \
            } \
        } \
    } while (0)

#define GL_STUB_RPC() \
    vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, NULL, NULL)

#endif
