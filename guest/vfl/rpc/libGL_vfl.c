/* SPDX-License-Identifier: Apache-2.0
 * guest 侧 libGL override：拦截 GL 函数，通过 vsock RPC 转发到 host ANGLE。
 * 用 LD_PRELOAD 注入，不改系统文件，兼容所有发行版。
 *
 * 核心函数集（可传到 host 执行的）；RPC 失败时 fallback 到本地 libGL。
 */
#define _GNU_SOURCE
#include "vfl_rpc_protocol.h"
#include "vfl_rpc_client.c"
#include <dlfcn.h>
#include <stdint.h>
#include <string.h>

/* GL 类型 */
typedef unsigned int GLenum;
typedef unsigned char GLboolean;
typedef unsigned int GLbitfield;
typedef void GLvoid;
typedef int GLint;
typedef unsigned int GLuint;
typedef float GLfloat;
typedef double GLdouble;
typedef int GLsizei;

/* 原始函数（RTLD_NEXT fallback） */
#define DEF_REAL(name, ret, args) static ret (*real_##name) args
DEF_REAL(glClearColor, void, (GLfloat, GLfloat, GLfloat, GLfloat));
DEF_REAL(glClear, void, (GLbitfield));
DEF_REAL(glViewport, void, (GLint, GLint, GLsizei, GLsizei));
DEF_REAL(glEnable, void, (GLenum));
DEF_REAL(glDisable, void, (GLenum));

static void init_real(void) {
    if (!real_glClearColor) real_glClearColor = dlsym(RTLD_NEXT, "glClearColor");
    if (!real_glClear) real_glClear = dlsym(RTLD_NEXT, "glClear");
    if (!real_glViewport) real_glViewport = dlsym(RTLD_NEXT, "glViewport");
    if (!real_glEnable) real_glEnable = dlsym(RTLD_NEXT, "glEnable");
    if (!real_glDisable) real_glDisable = dlsym(RTLD_NEXT, "glDisable");
}

void glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
    init_real();
    float p[4] = { r, g, b, a };
    if (vfl_rpc_call(VFL_GL_CLEAR_COLOR, p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glClearColor) real_glClearColor(r, g, b, a);
}
void glClear(GLbitfield mask) {
    init_real();
    uint32_t p = mask;
    if (vfl_rpc_call(VFL_GL_CLEAR, &p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glClear) real_glClear(mask);
}
void glViewport(GLint x, GLint y, GLsizei w, GLsizei h) {
    init_real();
    int32_t p[4] = { x, y, w, h };
    if (vfl_rpc_call(VFL_GL_VIEWPORT, p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glViewport) real_glViewport(x, y, w, h);
}
void glEnable(GLenum cap) {
    init_real();
    uint32_t p = cap;
    if (vfl_rpc_call(VFL_GL_ENABLE, &p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glEnable) real_glEnable(cap);
}
void glDisable(GLenum cap) {
    init_real();
    uint32_t p = cap;
    if (vfl_rpc_call(VFL_GL_DISABLE, &p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glDisable) real_glDisable(cap);
}
