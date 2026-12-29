/* SPDX-License-Identifier: Apache-2.0
 * VFL ANGLE 后端：在 VMM 进程里加载 ANGLE dylib，用 EGL + Metal 平台
 * 创建 context，执行 guest 转发过来的 GL 命令。
 *
 * 编译进 LaunchServicesCompat.dylib（VMM hook）。
 */
#include "VFLANGLEBackend.h"
#include "VFLDisplaySurface.h"
#include "vfl_rpc_protocol.h"
#include "VFLGLDispatch.h"
#include "gl_opcodes.h"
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
/* GLES1 client arrays（立即模式兼容层用） */
static void (*p_glEnableClientState)(unsigned int);
static void (*p_glDisableClientState)(unsigned int);
static void (*p_glVertexPointer)(int, unsigned int, int, const void *);
static void (*p_glColorPointer)(int, unsigned int, int, const void *);
static void (*p_glNormalPointer)(unsigned int, int, const void *);
static void (*p_glTexCoordPointer)(int, unsigned int, int, const void *);
static void (*p_glDrawArrays)(unsigned int, int, int);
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

/* ---- generated GL dispatch 支持 ---- */
static uint8_t *g_result_buf = NULL;
static uint32_t g_result_cap = 0;
static uint32_t g_result_len = 0;

void *VFLGLLookup(const char *name) {
    if (!g_angle || !name) return NULL;
    return dlsym(g_angle, name);
}
void VFLSetResult(const void *data, uint32_t size) {
    if (!g_result_buf || size > g_result_cap) return;
    memcpy(g_result_buf, data, size);
    g_result_len = size;
}
void VFLSetString(const char *s) {
    if (!s || !g_result_buf) return;
    size_t n = strlen(s) + 1;
    if (n > g_result_cap) return;
    memcpy(g_result_buf, s, n);
    g_result_len = (uint32_t)n;
}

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
    p_glEnableClientState = (void *)dlsym(g_angle, "glEnableClientState");
    p_glDisableClientState = (void *)dlsym(g_angle, "glDisableClientState");
    p_glVertexPointer = (void *)dlsym(g_angle, "glVertexPointer");
    p_glColorPointer = (void *)dlsym(g_angle, "glColorPointer");
    p_glNormalPointer = (void *)dlsym(g_angle, "glNormalPointer");
    p_glTexCoordPointer = (void *)dlsym(g_angle, "glTexCoordPointer");
    p_glDrawArrays = (void *)dlsym(g_angle, "glDrawArrays");
    logf_("[VFL ANGLE] GL syms: clearColor=%p clear=%p viewport=%p",
          p_glClearColor, p_glClear, p_glViewport);

    g_ready = 1;
    logf_("[VFL ANGLE] READY (Metal backend)");
    return 0;
}

/* 立即模式批量绘制：guest 已把顶点累积成数组，这里用 GLES1 client arrays 画。 */
typedef struct {
    float x, y, z;
    float r, g, b, a;
    float nx, ny, nz;
    float s, t;
} VFLImmVertexHost;

static int VFLANGLEImmediate(const uint8_t *p, uint32_t plen) {
    if (plen < 8) return -2;
    uint32_t mode, count;
    memcpy(&mode, p, 4);
    memcpy(&count, p + 4, 4);
    if (count == 0) return 0;
    if (plen < 8 + count * (uint32_t)sizeof(VFLImmVertexHost)) return -2;
    if (!p_glVertexPointer || !p_glDrawArrays) return -99;
    const VFLImmVertexHost *v = (const VFLImmVertexHost *)(p + 8);
    int stride = (int)sizeof(VFLImmVertexHost);
    p_glEnableClientState(0x8074 /*GL_VERTEX_ARRAY*/);
    p_glVertexPointer(3, 0x1406 /*GL_FLOAT*/, stride, &v->x);
    p_glEnableClientState(0x8076 /*GL_COLOR_ARRAY*/);
    p_glColorPointer(4, 0x1406, stride, &v->r);
    p_glEnableClientState(0x8075 /*GL_NORMAL_ARRAY*/);
    p_glNormalPointer(0x1406, stride, &v->nx);
    p_glEnableClientState(0x8078 /*GL_TEXTURE_COORD_ARRAY*/);
    p_glTexCoordPointer(2, 0x1406, stride, &v->s);
    p_glDrawArrays(mode, 0, (int)count);
    if (p_glDisableClientState) {
        p_glDisableClientState(0x8074);
        p_glDisableClientState(0x8076);
        p_glDisableClientState(0x8075);
        p_glDisableClientState(0x8078);
    }
    return 0;
}

/* ANGLE 没有的 GL 函数：每个名字只记一次，避免刷屏 */
void VFLGLLogMissing(const char *name) {
    static const char *logged[128];
    static int count = 0;
    if (!name) return;
    for (int i = 0; i < count; ++i)
        if (strcmp(logged[i], name) == 0) return;
    if (count < 128) logged[count++] = name;
    logf_("[VFL GL] missing in ANGLE: %s", name);
}

int VFLANGLECall(uint32_t opcode, const void *params, uint32_t plen,
                 void *result, uint32_t *rlen) {
    if (!g_ready && VFLANGLEInit() != 0) return -1;
    if (opcode == VFL_OP_FLUSH) return 0;
    if (opcode == VFL_OP_GL_IMMEDIATE)
        return VFLANGLEImmediate((const uint8_t *)params, plen);
    if (opcode == VFL_OP_PRESENT) {
        /* 呈现：把当前帧读回并发布成 IOSurface，App 直接显示（不回传 guest）。
         * params: x,y,w,h 四个 int32；result 仅作读回缓冲。 */
        if (plen < 16 || !p_glReadPixels || !result || !rlen) return -2;
        const int *r = (const int *)params;
        int x = r[0], y = r[1], w = r[2], h = r[3];
        if (w <= 0 || h <= 0 || (uint64_t)w * (uint64_t)h * 4ULL > (uint64_t)(*rlen)) return -3;
        p_glReadPixels(x, y, w, h, 0x1908 /*GL_RGBA*/, 0x1401 /*GL_UNSIGNED_BYTE*/, result);
        VFLDisplayPublish(result, (uint32_t)w, (uint32_t)h);
        *rlen = 0;
        return 0;
    }
    if (opcode == VFL_OP_READ_PIXELS) {
        /* params: x,y,w,h (4 x int32)；result: RGBA8888 像素 */
        if (plen < 16 || !p_glReadPixels || !result || !rlen) return -2;
        const int *r = (const int *)params;
        int x = r[0], y = r[1], w = r[2], h = r[3];
        uint32_t need = (uint32_t)(w * h * 4);
        if (need > 640 * 480 * 4) return -3;
        p_glReadPixels(x, y, w, h, 0x1908 /*GL_RGBA*/, 0x1401 /*GL_UNSIGNED_BYTE*/, result);
        *rlen = need;
        return 0;
    }
    /* 生成的 GL dispatch：666 个核心函数，opcode = VFL_GL_OP_BASE + 索引 */
    if (opcode >= VFL_GL_OP_BASE && opcode < VFL_GL_OP_BASE + gVFLGLDispatchCount) {
        VFLStubReader rd;
        rd.buf = (const uint8_t *)params;
        rd.off = 0;
        rd.len = plen;
        g_result_buf = (uint8_t *)result;
        g_result_cap = rlen ? *rlen : 0;
        g_result_len = 0;
        gVFLGLDispatch[opcode - VFL_GL_OP_BASE](&rd);
        if (rlen) *rlen = g_result_len;
        return 0;
    }
    return -99;  /* 未实现 */
}

void VFLANGLEShutdown(void) {
    g_ready = 0;
    if (g_angle) { dlclose(g_angle); g_angle = NULL; }
}
