/* SPDX-License-Identifier: Apache-2.0
 * host GL dispatch：解包 guest 参数并调用 ANGLE 的 glXXX。
 * 与 guest 侧 gl_stub_runtime.h 的打包布局严格对称。
 */
#ifndef VFL_GL_DISPATCH_H
#define VFL_GL_DISPATCH_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "gl_types.h"

typedef struct {
    const uint8_t *buf;
    uint32_t off;
    uint32_t len;
} VFLStubReader;

#define VFL_READ_SCALAR(rd, out, sz) \
    do { \
        if ((rd)->off + (sz) <= (rd)->len) { \
            memcpy((out), (rd)->buf + (rd)->off, (sz)); \
            (rd)->off += (sz); \
        } else { memset((out), 0, (sz)); } \
    } while (0)

/* 指针参数：[8 字节指针][4 字节长度][数据]；返回指向 host 缓冲里数据的指针 */
#define VFL_READ_PTR(rd, out) \
    do { \
        uint64_t _ptr = 0; uint32_t _len = 0; \
        VFL_READ_SCALAR(rd, &_ptr, 8); \
        VFL_READ_SCALAR(rd, &_len, 4); \
        if (_len > 0 && (rd)->off + _len <= (rd)->len) { \
            *(out) = (void *)((rd)->buf + (rd)->off); \
            (rd)->off += _len; \
        } else { *(out) = NULL; } \
        (void)_ptr; \
    } while (0)

typedef void (*VFLGLDispatchFn)(VFLStubReader *);
extern const VFLGLDispatchFn gVFLGLDispatch[];
extern const uint32_t gVFLGLDispatchCount;

void *VFLGLLookup(const char *name);
void VFLSetResult(const void *data, uint32_t size);
/* ANGLE 没有的 GL 函数（或 lookup 失败）——记一次日志，避免刷屏 */
void VFLGLLogMissing(const char *name);
void VFLSetString(const char *s);
#define VFL_SET_RESULT(p, sz) VFLSetResult((p), (sz))
#define VFL_SET_STRING(s) VFLSetString(s)
#endif
