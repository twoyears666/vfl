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
static void *g_angle = NULL;   /* libGLESv2（自包含 EGL + GL 所有 entry points） */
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
static void (*p_glReadPixels)(int, int, int, int, unsigned int, unsigned int, void *);
/* glxgears 固定管线函数 */
static void (*p_glBegin)(unsigned int);
static void (*p_glEnd)(void);
static void (*p_glMatrixMode)(unsigned int);
static void (*p_glLoadIdentity)(void);
static void (*p_glPushMatrix)(void);
static void (*p_glPopMatrix)(void);
static void (*p_glRotatef)(float, float, float, float);
static void (*p_glTranslatef)(float, float, float);
static void (*p_glTranslated)(double, double, double);
static void (*p_glVertex3f)(float, float, float);
static void (*p_glNormal3f)(float, float, float);
static void (*p_glShadeModel)(unsigned int);
static void (*p_glDrawBuffer)(unsigned int);
static void (*p_glFrustum)(double, double, double, double, double, double);
static void (*p_glLightfv)(unsigned int, unsigned int, const float *);
static void (*p_glMaterialfv)(unsigned int, unsigned int, const float *);
static const unsigned char *(*p_glGetString)(unsigned int);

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
    /* libGLESv2 自包含所有 EGL + GL entry points（状态单一）。
     * dlsym 用 C 名字（无下划线）。 */
    p_eglGetPlatformDisplayEXT = (void *)dlsym(g_angle, "EGL_GetPlatformDisplayEXT");
    p_eglInitialize = (void *)dlsym(g_angle, "EGL_Initialize");
    p_eglChooseConfig = (void *)dlsym(g_angle, "EGL_ChooseConfig");
    p_eglCreatePbufferSurface = (void *)dlsym(g_angle, "EGL_CreatePbufferSurface");
    p_eglCreateContext = (void *)dlsym(g_angle, "EGL_CreateContext");
    p_eglMakeCurrent = (void *)dlsym(g_angle, "EGL_MakeCurrent");
    p_eglGetError = (void *)dlsym(g_angle, "EGL_GetError");
    p_eglGetCurrentContext = (void *)dlsym(g_angle, "EGL_GetCurrentContext");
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
        EGLDisplay (*p_eglGetDisplay)(void *) = (void *)dlsym(g_angle, "EGL_GetDisplay");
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
    /* Pbuffer 初始就按 640x480 创建，匹配 guest 常见窗口尺寸，
     * 避免 readPixels 读到 pbuffer 外。 */
    const EGLint pbAttribs[] = { EGL_WIDTH, 640, EGL_HEIGHT, 480, EGL_NONE };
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
    p_glReadPixels = (void *)dlsym(g_angle, "glReadPixels");
    p_glBegin = (void *)dlsym(g_angle, "glBegin");
    p_glEnd = (void *)dlsym(g_angle, "glEnd");
    p_glMatrixMode = (void *)dlsym(g_angle, "glMatrixMode");
    p_glLoadIdentity = (void *)dlsym(g_angle, "glLoadIdentity");
    p_glPushMatrix = (void *)dlsym(g_angle, "glPushMatrix");
    p_glPopMatrix = (void *)dlsym(g_angle, "glPopMatrix");
    p_glRotatef = (void *)dlsym(g_angle, "glRotatef");
    p_glTranslatef = (void *)dlsym(g_angle, "glTranslatef");
    p_glTranslated = (void *)dlsym(g_angle, "glTranslated");
    p_glVertex3f = (void *)dlsym(g_angle, "glVertex3f");
    p_glNormal3f = (void *)dlsym(g_angle, "glNormal3f");
    p_glShadeModel = (void *)dlsym(g_angle, "glShadeModel");
    p_glDrawBuffer = (void *)dlsym(g_angle, "glDrawBuffer");
    p_glFrustum = (void *)dlsym(g_angle, "glFrustum");
    p_glLightfv = (void *)dlsym(g_angle, "glLightfv");
    p_glMaterialfv = (void *)dlsym(g_angle, "glMaterialfv");
    p_glGetString = (void *)dlsym(g_angle, "glGetString");
    logf_("[VFL ANGLE] GL syms: clearColor=%p clear=%p viewport=%p",
          p_glClearColor, p_glClear, p_glViewport);

    g_ready = 1;
    logf_("[VFL ANGLE] READY (Metal backend)");
    return 0;
}

int VFLANGLECall(uint32_t opcode, const void *params, uint32_t plen,
                 void *result, uint32_t *rlen) {
    if (!g_ready && VFLANGLEInit() != 0) return -1;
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
        /* glxgears 固定管线函数 */
        case VFL_GL_BEGIN: { if (plen<4||!p_glBegin) return -2; unsigned int m; memcpy(&m,params,4); p_glBegin(m); return 0; }
        case VFL_GL_END: { if(!p_glEnd) return -2; p_glEnd(); return 0; }
        case VFL_GL_MATRIX_MODE: { if(plen<4||!p_glMatrixMode) return -2; unsigned int m; memcpy(&m,params,4); p_glMatrixMode(m); return 0; }
        case VFL_GL_LOAD_IDENTITY: { if(!p_glLoadIdentity) return -2; p_glLoadIdentity(); return 0; }
        case VFL_GL_PUSH_MATRIX: { if(!p_glPushMatrix) return -2; p_glPushMatrix(); return 0; }
        case VFL_GL_POP_MATRIX: { if(!p_glPopMatrix) return -2; p_glPopMatrix(); return 0; }
        case VFL_GL_ROTATEF: { if(plen<16||!p_glRotatef) return -2; const float*f=(const float*)params; p_glRotatef(f[0],f[1],f[2],f[3]); return 0; }
        case VFL_GL_TRANSLATEF: { if(plen<12||!p_glTranslatef) return -2; const float*f=(const float*)params; p_glTranslatef(f[0],f[1],f[2]); return 0; }
        case VFL_GL_TRANSLATED: { if(plen<24||!p_glTranslated) return -2; const double*d=(const double*)params; p_glTranslated(d[0],d[1],d[2]); return 0; }
        case VFL_GL_VERTEX3F: { if(plen<12||!p_glVertex3f) return -2; const float*f=(const float*)params; p_glVertex3f(f[0],f[1],f[2]); return 0; }
        case VFL_GL_NORMAL3F: { if(plen<12||!p_glNormal3f) return -2; const float*f=(const float*)params; p_glNormal3f(f[0],f[1],f[2]); return 0; }
        case VFL_GL_SHADE_MODEL: { if(plen<4||!p_glShadeModel) return -2; unsigned int m; memcpy(&m,params,4); p_glShadeModel(m); return 0; }
        case VFL_GL_DRAW_BUFFER: { if(plen<4||!p_glDrawBuffer) return -2; unsigned int m; memcpy(&m,params,4); p_glDrawBuffer(m); return 0; }
        case VFL_GL_FRUSTUM: { if(plen<48||!p_glFrustum) return -2; const double*d=(const double*)params; p_glFrustum(d[0],d[1],d[2],d[3],d[4],d[5]); return 0; }
        case VFL_GL_LIGHTFV: { if(plen<20||!p_glLightfv) return -2; const int*i=(const int*)params; const float*f=(const float*)(i+2); p_glLightfv((unsigned int)i[0],(unsigned int)i[1],f); return 0; }
        case VFL_GL_MATERIALFV: { if(plen<20||!p_glMaterialfv) return -2; const int*i=(const int*)params; const float*f=(const float*)(i+2); p_glMaterialfv((unsigned int)i[0],(unsigned int)i[1],f); return 0; }
        case VFL_GL_GET_STRING: {
            if (plen<4||!p_glGetString||!result||!rlen) return -2;
            unsigned int name; memcpy(&name,params,4);
            const unsigned char *str = p_glGetString(name);
            if (!str) { *rlen=0; return 0; }
            size_t slen = strlen((const char*)str);
            if (slen+1 > *rlen) return -3;
            memcpy(result, str, slen+1); *rlen = (uint32_t)(slen+1); return 0;
        }
        case VFL_OP_FLUSH:
            return 0;
        case VFL_OP_READ_PIXELS: {
            /* params: x,y,w,h (4 x int32)；result: RGBA8888 像素 */
            if (plen < 16 || !p_glReadPixels || !result || !rlen) return -2;
            const int *r = (const int *)params;
            int x = r[0], y = r[1], w = r[2], h = r[3];
            uint32_t need = (uint32_t)(w * h * 4);
            if (need > 640 * 480 * 4) return -3;  /* 超过 render server result buffer 上限 */
            p_glReadPixels(x, y, w, h, 0x1908 /*GL_RGBA*/, 0x1401 /*GL_UNSIGNED_BYTE*/, result);
            *rlen = need;
            return 0;
        }
        default:
            return -99;  /* 未实现 */
    }
}

void VFLANGLEShutdown(void) {
    g_ready = 0;
    if (g_angle) { dlclose(g_angle); g_angle = NULL; }
}
