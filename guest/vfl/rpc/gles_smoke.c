/* SPDX-License-Identifier: Apache-2.0
 * GLES 路径验证：EGL 建 context → GLES2 调用（LD_PRELOAD libGL_vfl.so）→ ANGLE。
 * 无 GLES/EGL 头文件，手写声明。 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef void *EGLDisplay;
typedef void *EGLConfig;
typedef void *EGLSurface;
typedef void *EGLContext;
typedef int32_t EGLint;
typedef uint32_t EGLBoolean;
typedef uint32_t EGLenum;
#define EGL_DEFAULT_DISPLAY ((void *)0)
#define EGL_NO_CONTEXT ((EGLContext)0)
#define EGL_NO_SURFACE ((EGLSurface)0)
#define EGL_NONE 0x3038
#define EGL_SURFACE_TYPE 0x3033
#define EGL_PBUFFER_BIT 0x0001
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_OPENGL_ES2_BIT 0x0004
#define EGL_RED_SIZE 0x3024
#define EGL_GREEN_SIZE 0x3023
#define EGL_BLUE_SIZE 0x3022
#define EGL_ALPHA_SIZE 0x3021
#define EGL_WIDTH 0x3057
#define EGL_HEIGHT 0x3056
#define EGL_CONTEXT_CLIENT_VERSION 0x3098
#define EGL_OPENGL_ES_API 0x30A0

EGLDisplay eglGetDisplay(void *);
EGLBoolean eglInitialize(EGLDisplay, EGLint *, EGLint *);
EGLBoolean eglChooseConfig(EGLDisplay, const EGLint *, EGLConfig *, EGLint, EGLint *);
EGLSurface eglCreatePbufferSurface(EGLDisplay, EGLConfig, const EGLint *);
EGLBoolean eglBindAPI(EGLenum);
EGLContext eglCreateContext(EGLDisplay, EGLConfig, EGLContext, const EGLint *);
EGLBoolean eglMakeCurrent(EGLDisplay, EGLSurface, EGLSurface, EGLContext);

const unsigned char *glGetString(unsigned int);
void glClearColor(float, float, float, float);
void glClear(unsigned int);
void glFinish(void);
void glReadPixels(int, int, int, int, unsigned int, unsigned int, void *);
unsigned int glGetError(void);

int main(void) {
    EGLDisplay dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    EGLint maj = 0, min = 0;
    if (!eglInitialize(dpy, &maj, &min)) { printf("eglInitialize failed\n"); return 1; }
    printf("1 egl %d.%d\n", maj, min); fflush(stdout);
    EGLint cfgAttr[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_NONE
    };
    EGLConfig cfg = 0;
    EGLint n = 0;
    if (!eglChooseConfig(dpy, cfgAttr, &cfg, 1, &n) || n < 1) { printf("chooseConfig failed\n"); return 1; }
    EGLint pbAttr[] = { EGL_WIDTH, 64, EGL_HEIGHT, 64, EGL_NONE };
    EGLSurface surf = eglCreatePbufferSurface(dpy, cfg, pbAttr);
    if (!surf) { printf("pbuffer failed\n"); return 1; }
    eglBindAPI(EGL_OPENGL_ES_API);
    EGLint ctxAttr[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
    EGLContext ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ctxAttr);
    if (!ctx) { printf("context failed\n"); return 1; }
    if (!eglMakeCurrent(dpy, surf, surf, ctx)) { printf("makeCurrent failed\n"); return 1; }
    printf("2 VENDOR=%s\n", glGetString(0x1F00)); fflush(stdout);
    printf("3 RENDERER=%s\n", glGetString(0x1F01)); fflush(stdout);
    printf("4 VERSION=%s\n", glGetString(0x1F02)); fflush(stdout);
    glClearColor(0.0f, 1.0f, 0.0f, 1.0f);
    glClear(0x4000);
    glFinish();
    unsigned char px[4] = {0,0,0,0};
    glReadPixels(0, 0, 1, 1, 0x1908, 0x1401, px);
    printf("5 px=%d,%d,%d,%d\n", px[0], px[1], px[2], px[3]); fflush(stdout);
    printf("6 err=0x%x\n", glGetError()); fflush(stdout);
    return 0;
}
