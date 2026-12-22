/* SPDX-License-Identifier: Apache-2.0
 * VFL ANGLE 后端：在 VMM 进程里加载 ANGLE dylib，用 EGL + Metal 平台
 * 创建 context，执行 guest 转发过来的 GL 命令。
 *
 * 编译进 LaunchServicesCompat.dylib（VMM hook）。
 */
#include "VFLANGLEBackend.h"
#include "vfl_rpc_protocol.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>

/* EGL 类型（避免依赖 EGL 头文件） */
typedef void *EGLDisplay;
typedef void *EGLConfig;
typedef void *EGLSurface;
typedef void *EGLContext;
typedef int   EGLint;
typedef unsigned int EGLBoolean;
typedef unsigned int EGLenum;

#define EGL_NO_DISPLAY   ((EGLDisplay)0)
#define EGL_NO_SURFACE   ((EGLSurface)0)
#define EGL_NO_CONTEXT   ((EGLContext)0)
#define EGL_DEFAULT_DISPLAY ((void *)0)
#define EGL_NONE         0x3038
#define EGL_SURFACE_TYPE 0x3033
#define EGL_PBUFFER_BIT  0x0001
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_OPENGL_ES2_BIT 0x0004
#define EGL_RED_SIZE     0x3024
#define EGL_GREEN_SIZE   0x3023
#define EGL_BLUE_SIZE    0x3022
#define EGL_ALPHA_SIZE   0x3021
#define EGL_WIDTH        0x3057
#define EGL_HEIGHT       0x3056
#define EGL_CONTEXT_CLIENT_VERSION 0x3098

/* ANGLE Metal platform */
#define EGL_PLATFORM_ANGLE_ANGLE 0x3202
#define EGL_PLATFORM_ANGLE_TYPE_ANGLE 0x3203
#define EGL_PLATFORM_ANGLE_TYPE_METAL_ANGLE 0x3489

#define ANGLE_DYLIB "/var/jb/var/mobile/Media/VFL/gpu/angle/libGLESv2.dylib"

/* EGL/GL 函数指针 */
static void *g_angle = NULL;   /* libGLESv2 (GL 符号) */
static void *g_egl = NULL;     /* libEGL (EGL 入口点) */
static EGLDisplay (*p_eglGetPlatformDisplayEXT)(EGLenum, void *, const EGLint *);
static EGLBoolean (*p_eglInitialize)(EGLDisplay, EGLint *, EGLint *);
static EGLBoolean (*p_eglChooseConfig)(EGLDisplay, const EGLint *, EGLConfig *, EGLint, EGLint *);
static EGLSurface (*p_eglCreatePbufferSurface)(EGLDisplay, EGLConfig, const EGLint *);
static EGLContext (*p_eglCreateContext)(EGLDisplay, EGLConfig, EGLContext, const EGLint *);
static EGLBoolean (*p_eglMakeCurrent)(EGLDisplay, EGLSurface, EGLSurface, EGLContext);
static EGLint (*p_eglGetError)(void);
static EGLContext (*p_eglGetCurrentContext)(void);

static void (*p_glClearColor)(float, float, float, float);
static void (*p_glClear)(unsigned int);
static void (*p_glViewport)(int, int, int, int);
static void (*p_glEnable)(unsigned int);
static void (*p_glDisable)(unsigned int);

static EGLDisplay g_display = EGL_NO_DISPLAY;
static EGLContext g_context = EGL_NO_CONTEXT;
static EGLSurface g_surface = EGL_NO_SURFACE;
static int g_ready = 0;

/* hook 注入的共享日志函数（写 vmmhook.log） */
extern void (*vfl_hook_logf)(const char *fmt, ...);

static void logf_(const char *fmt, ...) {
    /* 优先用 hook 的日志（一定能写 vmmhook.log） */
    if (vfl_hook_logf) {
        va_list ap;
        va_start(ap, fmt);
        // 可变参数转发：直接用 vfprintf 风格不行，用简单方式——格式化后传
        char buf[512];
        vsnprintf(buf, sizeof(buf), fmt, ap);
        va_end(ap);
        vfl_hook_logf("%s", buf);
        return;
    }
    /* 回退：open/write 写独立日志 */
    int fd = open("/var/mobile/Media/VFL/angle-backend.log",
                  O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd < 0) return;
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n > 0) {
        if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
        buf[n] = '\n';
        write(fd, buf, n + 1);
    }
    close(fd);
}

int VFLANGLEIsReady(void) { return g_ready; }

int VFLANGLEInit(void) {
    if (g_ready) return 0;
    logf_("[VFL ANGLE] VFLANGLEInit ENTER");
    g_angle = dlopen(ANGLE_DYLIB, RTLD_NOW | RTLD_LOCAL);
    if (!g_angle) {
        logf_("[VFL ANGLE] dlopen failed: %s", dlerror());
        return -1;
    }
    logf_("[VFL ANGLE] dlopen libGLESv2 ok: %p", g_angle);
    g_egl = dlopen("/var/jb/var/mobile/Media/VFL/gpu/angle/libEGL.dylib",
                   RTLD_NOW | RTLD_LOCAL);
    if (!g_egl) {
        logf_("[VFL ANGLE] dlopen libEGL failed: %s", dlerror());
        return -1;
    }
    logf_("[VFL ANGLE] dlopen libEGL ok: %p", g_egl);

    /* EGL 入口点在 libEGL，GL 入口点在 libGLESv2。
     * dlsym 用 C 名字（无下划线）。 */
    p_eglGetPlatformDisplayEXT = (void *)dlsym(g_egl, "eglGetPlatformDisplayEXT");
    p_eglInitialize = (void *)dlsym(g_egl, "eglInitialize");
    p_eglChooseConfig = (void *)dlsym(g_egl, "eglChooseConfig");
    p_eglCreatePbufferSurface = (void *)dlsym(g_egl, "eglCreatePbufferSurface");
    p_eglCreateContext = (void *)dlsym(g_egl, "eglCreateContext");
    p_eglMakeCurrent = (void *)dlsym(g_egl, "eglMakeCurrent");
    p_eglGetError = (void *)dlsym(g_egl, "eglGetError");
    p_eglGetCurrentContext = (void *)dlsym(g_egl, "eglGetCurrentContext");
    logf_("[VFL ANGLE] EGL syms: getPlatform=%p init=%p choose=%p pbuffer=%p ctx=%p make=%p",
          p_eglGetPlatformDisplayEXT, p_eglInitialize, p_eglChooseConfig,
          p_eglCreatePbufferSurface, p_eglCreateContext, p_eglMakeCurrent);
    if (!p_eglInitialize || !p_eglCreateContext || !p_eglMakeCurrent) {
        logf_("[VFL ANGLE] missing EGL symbols");
        return -2;
    }

    /* 强制 Metal 后端：ANGLE 默认走 Vulkan(MoltenVK)，而 MoltenVK 在此环境
     * dlopen/初始化会 SIGBUS。设 ANGLE_DEFAULT_PLATFORM=metal 让 eglGetDisplay
     * 选 Metal 后端。需要在 eglInitialize 之前设置。 */
    setenv("ANGLE_DEFAULT_PLATFORM", "metal", 1);
    /* 优先用 eglGetPlatformDisplayEXT(METAL)；失败则用 eglGetDisplay（配合环境变量）。 */
    const EGLint dpyAttribs[] = {
        EGL_PLATFORM_ANGLE_TYPE_ANGLE, EGL_PLATFORM_ANGLE_TYPE_METAL_ANGLE,
        EGL_NONE
    };
    if (p_eglGetPlatformDisplayEXT) {
        g_display = p_eglGetPlatformDisplayEXT(EGL_PLATFORM_ANGLE_ANGLE,
                                               EGL_DEFAULT_DISPLAY, dpyAttribs);
    }
    if (g_display == EGL_NO_DISPLAY) {
        /* fallback: eglGetDisplay + ANGLE_DEFAULT_PLATFORM=metal */
        EGLDisplay (*p_eglGetDisplay)(void *) = (void *)dlsym(g_egl, "eglGetDisplay");
        if (p_eglGetDisplay) g_display = p_eglGetDisplay(EGL_DEFAULT_DISPLAY);
    }
    logf_("[VFL ANGLE] display=%p (ANGLE_DEFAULT_PLATFORM=metal)", g_display);
    if (g_display == EGL_NO_DISPLAY) return -3;

    EGLint major = 0, minor = 0;
    if (!p_eglInitialize(g_display, &major, &minor)) {
        logf_("[VFL ANGLE] eglInitialize failed err=0x%x", p_eglGetError ? p_eglGetError() : -1);
        return -4;
    }
    logf_("[VFL ANGLE] EGL %d.%d init ok", major, minor);

    /* 选 config + 创建 Pbuffer surface（16x16 占位，实际尺寸由 guest 指定时重建）。 */
    const EGLint cfgAttribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_NONE
    };
    EGLConfig config = NULL;
    EGLint ncfg = 0;
    if (!p_eglChooseConfig(g_display, cfgAttribs, &config, 1, &ncfg) || ncfg < 1) {
        logf_("[VFL ANGLE] eglChooseConfig failed err=0x%x", p_eglGetError ? p_eglGetError() : -1);
        return -5;
    }
    const EGLint pbAttribs[] = { EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE };
    g_surface = p_eglCreatePbufferSurface(g_display, config, pbAttribs);
    if (g_surface == EGL_NO_SURFACE) {
        logf_("[VFL ANGLE] createPbuffer failed err=0x%x", p_eglGetError ? p_eglGetError() : -1);
        return -6;
    }
    const EGLint ctxAttribs[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
    g_context = p_eglCreateContext(g_display, config, EGL_NO_CONTEXT, ctxAttribs);
    if (g_context == EGL_NO_CONTEXT) {
        logf_("[VFL ANGLE] createContext failed err=0x%x", p_eglGetError ? p_eglGetError() : -1);
        return -7;
    }
    if (!p_eglMakeCurrent(g_display, g_surface, g_surface, g_context)) {
        logf_("[VFL ANGLE] makeCurrent failed err=0x%x", p_eglGetError ? p_eglGetError() : -1);
        return -8;
    }

    /* GL 函数 */
    p_glClearColor = (void *)dlsym(g_angle, "glClearColor");
    p_glClear = (void *)dlsym(g_angle, "glClear");
    p_glViewport = (void *)dlsym(g_angle, "glViewport");
    p_glEnable = (void *)dlsym(g_angle, "glEnable");
    p_glDisable = (void *)dlsym(g_angle, "glDisable");
    logf_("[VFL ANGLE] GL syms: clearColor=%p clear=%p viewport=%p",
          p_glClearColor, p_glClear, p_glViewport);

    g_ready = 1;
    logf_("[VFL ANGLE] READY (Metal backend)");
    return 0;
}

int VFLANGLECall(uint32_t opcode, const void *params, uint32_t plen,
                 void *result, uint32_t *rlen) {
    (void)result; (void)rlen;
    if (!g_ready && VFLANGLEInit() != 0) return -1;
    /* ANGLE Apple 平台用 pthread TLS；VMM hook 环境下 TLS 可能丢失，
     * 每次 GL 调用前重新 makeCurrent，确保 GetDisplayTLS() 有效。 */
    if (g_display && g_context && p_eglMakeCurrent) {
        if (!p_eglMakeCurrent(g_display, g_surface, g_surface, g_context)) {
            logf_("[VFL ANGLE] re-makeCurrent failed");
            return -3;
        }
    }
    /* 诊断：直接读 ANGLE 的全局 context 变量（dlsym 全局符号） */
    {
        void **pctx = (void **)dlsym(RTLD_DEFAULT, "gCurrentValidContext");
        void **pthread_ = (void **)dlsym(RTLD_DEFAULT, "gCurrentThread");
        logf_("[VFL ANGLE] gValidContext sym=%p val=%p | gCurrentThread sym=%p val=%p",
              pctx, pctx ? *pctx : NULL, pthread_, pthread_ ? *pthread_ : NULL);
    }
    switch (opcode) {
        case VFL_GL_CLEAR_COLOR: {
            if (plen < 16 || !p_glClearColor) return -2;
            const float *c = (const float *)params;
            p_glClearColor(c[0], c[1], c[2], c[3]);
            return 0;
        }
        case VFL_GL_CLEAR: {
            if (plen < 4 || !p_glClear) return -2;
            unsigned int mask;
            memcpy(&mask, params, 4);
            p_glClear(mask);
            return 0;
        }
        case VFL_GL_VIEWPORT: {
            if (plen < 16 || !p_glViewport) return -2;
            const int *v = (const int *)params;
            p_glViewport(v[0], v[1], v[2], v[3]);
            return 0;
        }
        case VFL_GL_ENABLE: {
            if (plen < 4 || !p_glEnable) return -2;
            unsigned int cap; memcpy(&cap, params, 4);
            p_glEnable(cap);
            return 0;
        }
        case VFL_GL_DISABLE: {
            if (plen < 4 || !p_glDisable) return -2;
            unsigned int cap; memcpy(&cap, params, 4);
            p_glDisable(cap);
            return 0;
        }
        case VFL_OP_FLUSH:
            return 0;
        default:
            return -99;  /* 未实现 */
    }
}

void VFLANGLEShutdown(void) {
    g_ready = 0;
    if (g_egl) { dlclose(g_egl); g_egl = NULL; }
    if (g_angle) { dlclose(g_angle); g_angle = NULL; }
}
