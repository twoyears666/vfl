/* SPDX-License-Identifier: Apache-2.0
 * guest 侧 libGL override：拦截 GL 函数，通过 RPC 转发到 host ANGLE。
 * 最小 POC：只实现 glClearColor / glClear / glViewport。
 *
 * 用法：LD_PRELOAD=/opt/vfl/lib/libGL_vfl.so game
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

/* 原始函数指针（通过 dlsym RTLD_NEXT 获取系统 libGL） */
static void (*real_glClearColor)(GLfloat, GLfloat, GLfloat, GLfloat);
static void (*real_glClear)(GLbitfield);
static void (*real_glViewport)(GLint, GLint, GLsizei, GLsizei);

static void init_real(void) {
    if (!real_glClearColor) real_glClearColor = dlsym(RTLD_NEXT, "glClearColor");
    if (!real_glClear) real_glClear = dlsym(RTLD_NEXT, "glClear");
    if (!real_glViewport) real_glViewport = dlsym(RTLD_NEXT, "glViewport");
}

/* glClearColor(GLfloat r, g, b, a) */
void glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
    init_real();
    float params[4] = { r, g, b, a };
    if (vfl_rpc_call(VFL_GL_CLEAR_COLOR, params, sizeof(params), NULL, NULL) == 0) {
        return;  /* RPC 成功 */
    }
    if (real_glClearColor) real_glClearColor(r, g, b, a);  /* fallback */
}

/* glClear(GLbitfield mask) */
void glClear(GLbitfield mask) {
    init_real();
    uint32_t p = mask;
    if (vfl_rpc_call(VFL_GL_CLEAR, &p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glClear) real_glClear(mask);
}

/* glViewport(GLint x, y, GLsizei w, h) */
void glViewport(GLint x, GLint y, int w, int h) {
    init_real();
    int32_t params[4] = { x, y, w, h };
    if (vfl_rpc_call(VFL_GL_VIEWPORT, params, sizeof(params), NULL, NULL) == 0) return;
    if (real_glViewport) real_glViewport(x, y, w, h);
}
