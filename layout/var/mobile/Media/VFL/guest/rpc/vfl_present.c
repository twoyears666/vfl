/* SPDX-License-Identifier: Apache-2.0
 * guest 侧像素回贴骨架（X11-first；EGL/Wayland 预留）
 *
 * 设计文档：docs/GPU-加速-像素显示设计.md
 *
 * 只做三件事：
 *   1) swap 前用 VFL_OP_READ_PIXELS 把 host RGBA 读回 guest；
 *   2) 贴到 guest drawing buffer（真 glDrawPixels 写 back buffer；
 *      或真 swap 后用 XShmPutImage 写窗口 front buffer）；
 *   3) 调真正的 swap（dlsym RTLD_NEXT）。
 * 不实现任何渲染逻辑。
 *
 * 【集成约束】必须与 libGL_vfl override 编进同一个 .so，否则 RTLD_NEXT
 * 会解析到另一个 override 库而不是系统 libGL，导致递归。
 * 当前 libGL_vfl.c 未定义 swap，接入无符号冲突；将来接入 gl_stubs.c
 * （666 函数）时，须从生成列表排除 glXSwapBuffers/eglSwapBuffers。
 */

#define _GNU_SOURCE
#include "vfl_rpc_protocol.h"

#include <dlfcn.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* X11 回退路径：需要 X11 开发头。没有则只保留 GL blit 路径。 */
#ifdef VFL_HAVE_X11
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XShm.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#endif

/* 常量：guest 有 GL/glx.h、EGL/egl.h 时可直接 include；骨架自包含定义。 */
#ifndef GL_RGBA
#define GL_RGBA 0x1908
#endif
#ifndef GL_UNSIGNED_BYTE
#define GL_UNSIGNED_BYTE 0x1401
#endif
/* 取值与系统 glx.h 一致；集成时应以系统头为准。 */
#ifndef GLX_WIDTH
#define GLX_WIDTH 0x20D7
#endif
#ifndef GLX_HEIGHT
#define GLX_HEIGHT 0x20D5
#endif
#ifndef EGL_WIDTH
#define EGL_WIDTH 0x3057
#endif
#ifndef EGL_HEIGHT
#define EGL_HEIGHT 0x3056
#endif

/* 由 vfl_rpc_client.c 提供（libGL_vfl.c 当前用 #include 内联了它，
 * 本文件不要再链接/包含 vfl_rpc_client.c，避免重复定义）。 */
extern int vfl_rpc_call(uint32_t opcode, const void *params, uint32_t plen,
                        void *result, uint32_t *rlen);

/* 用 opaque 类型，避免绑定具体 GLX/EGL 头文件版本 */
typedef void   *VFLDisplay;
typedef unsigned long VFLDrawable;      /* XID / GLXDrawable */
typedef void   *VFLEGLDisplay;
typedef void   *VFLEGLSurface;

#define VFL_PRESENT_MAX_W   1920u
#define VFL_PRESENT_MAX_H   1080u
#define VFL_PRESENT_POC_W   640u        /* host 上限：640x480 */
#define VFL_PRESENT_POC_H   480u

/* ---------- 真函数（唯一允许调用 GL/EGL/GLX 的地方） ---------- */
static int  g_real_resolved;
static void (*real_glXSwapBuffers)(VFLDisplay, VFLDrawable);
static void (*real_glDrawPixels)(int, int, unsigned int, unsigned int, const void *);
static void (*real_glXQueryDrawable)(VFLDisplay, VFLDrawable, int, unsigned int *);
static void (*real_glXWaitGL)(VFLDisplay);
static void (*real_glXWaitX)(VFLDisplay);
static void (*real_eglSwapBuffers)(VFLEGLDisplay, VFLEGLSurface);
static int  (*real_eglQuerySurface)(VFLEGLDisplay, VFLEGLSurface, int, int *);
#ifdef VFL_HAVE_X11
static int  (*real_XShmQueryExtension)(Display *);
#endif

static void ensure_real(void) {
    if (g_real_resolved) return;
    g_real_resolved = 1;
    real_glXSwapBuffers   = (void *)dlsym(RTLD_NEXT, "glXSwapBuffers");
    real_glDrawPixels     = (void *)dlsym(RTLD_NEXT, "glDrawPixels");
    real_glXQueryDrawable = (void *)dlsym(RTLD_NEXT, "glXQueryDrawable");
    real_glXWaitGL        = (void *)dlsym(RTLD_NEXT, "glXWaitGL");
    real_glXWaitX         = (void *)dlsym(RTLD_NEXT, "glXWaitX");
    real_eglSwapBuffers   = (void *)dlsym(RTLD_NEXT, "eglSwapBuffers");
    real_eglQuerySurface  = (void *)dlsym(RTLD_NEXT, "eglQuerySurface");
#ifdef VFL_HAVE_X11
    real_XShmQueryExtension = (void *)dlsym(RTLD_NEXT, "XShmQueryExtension");
#endif
}

/* ---------- 全局状态 ---------- */
static uint8_t *g_pixels;
static uint32_t g_cap;
static int      g_vp_x, g_vp_y;
static uint32_t g_vp_w = VFL_PRESENT_POC_W, g_vp_h = VFL_PRESENT_POC_H;
static uint32_t g_host_max_w = VFL_PRESENT_POC_W;   /* 0 = 不限制（host 放宽后改） */
static uint32_t g_host_max_h = VFL_PRESENT_POC_H;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static __thread int g_in_present;    /* 递归二道防线 */

/* 供 host 能力升级后调用：n=0 表示按 drawable 真实尺寸读回。 */
void vfl_present_set_host_max(uint32_t n) {
    pthread_mutex_lock(&g_lock);
    g_host_max_w = g_host_max_h = n;
    pthread_mutex_unlock(&g_lock);
}

/* 由 glViewport 拦截器喂尺寸（未来接线；本次不修改 libGL_vfl.c）。 */
void vfl_present_set_viewport(int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    pthread_mutex_lock(&g_lock);
    g_vp_x = x; g_vp_y = y;
    g_vp_w = (uint32_t)w; g_vp_h = (uint32_t)h;
    pthread_mutex_unlock(&g_lock);
}

static void clamp_size(uint32_t *w, uint32_t *h) {
    if (*w == 0 || *h == 0) { *w = g_vp_w; *h = g_vp_h; }
    if (*w > VFL_PRESENT_MAX_W) *w = VFL_PRESENT_MAX_W;
    if (*h > VFL_PRESENT_MAX_H) *h = VFL_PRESENT_MAX_H;
    if (g_host_max_w && *w > g_host_max_w) *w = g_host_max_w;
    if (g_host_max_h && *h > g_host_max_h) *h = g_host_max_h;
}

static void query_glx_size(VFLDisplay dpy, VFLDrawable drw, uint32_t *w, uint32_t *h) {
    unsigned int vw = 0, vh = 0;
    if (real_glXQueryDrawable) {
        real_glXQueryDrawable(dpy, drw, GLX_WIDTH, &vw);
        real_glXQueryDrawable(dpy, drw, GLX_HEIGHT, &vh);
    }
    *w = vw ? (uint32_t)vw : g_vp_w;
    *h = vh ? (uint32_t)vh : g_vp_h;
    clamp_size(w, h);
}

static void query_egl_size(VFLEGLDisplay dpy, VFLEGLSurface surf,
                           uint32_t *w, uint32_t *h) {
    int vw = 0, vh = 0;
    if (real_eglQuerySurface) {
        real_eglQuerySurface(dpy, surf, EGL_WIDTH, &vw);
        real_eglQuerySurface(dpy, surf, EGL_HEIGHT, &vh);
    }
    *w = vw > 0 ? (uint32_t)vw : g_vp_w;
    *h = vh > 0 ? (uint32_t)vh : g_vp_h;
    clamp_size(w, h);
}

static int ensure_buffer(uint32_t need) {
    if (g_cap >= need) return 0;
    uint8_t *p = (uint8_t *)realloc(g_pixels, need);
    if (!p) return -1;
    g_pixels = p;
    g_cap = need;
    return 0;
}

/* 直显：让 host 渲染器把当前帧发布成 IOSurface，App 用 Metal 直接显示。
 * 不回传像素，不依赖 X11/Wayland。 */
static void present_to_host(uint32_t w, uint32_t h) {
    int32_t params[4] = { g_vp_x, g_vp_y, (int32_t)w, (int32_t)h };
    uint32_t rlen = 0;
    (void)vfl_rpc_call(VFL_OP_PRESENT, params, (uint32_t)sizeof(params), NULL, &rlen);
}

/* 返回： 0 = 已画入 back buffer；1 = 像素已就绪但 GL blit 不可用（走 X11 回退）；
 *       -1 = 读回失败（不贴图，只做真 swap）。 */
static int present_readback(uint32_t w, uint32_t h) {
    uint64_t need64 = (uint64_t)w * (uint64_t)h * 4u;
    if (w == 0 || h == 0 || need64 > (uint64_t)VFL_PRESENT_MAX_W * VFL_PRESENT_MAX_H * 4u)
        return -1;
    uint32_t need = (uint32_t)need64;
    if (ensure_buffer(need) != 0) return -1;

    int32_t params[4] = { g_vp_x, g_vp_y, (int32_t)w, (int32_t)h };
    uint32_t got = need;
    if (vfl_rpc_call(VFL_OP_READ_PIXELS, params, (uint32_t)sizeof(params),
                     g_pixels, &got) != 0 || got != need)
        return -1;

    if (!real_glDrawPixels) return 1;

    /* TODO(生产版)：保存并恢复 GL_UNPACK_ALIGNMENT / GL_PIXEL_UNPACK_BUFFER 绑定。
     * RGBA8888 且 bytes_per_line=w*4，默认 ALIGNMENT=4 下无需调整；
     * 骨架假设 guest app 使用默认 pixel-store 状态。 */
    real_glDrawPixels((int)w, (int)h, GL_RGBA, GL_UNSIGNED_BYTE, g_pixels);
    return 0;
}

/* ---------- X11 回退：真 swap 之后写窗口 front buffer ---------- */
#ifdef VFL_HAVE_X11
static Display    *g_xdpy;
static XImage     *g_ximage;
static XShmSegmentInfo g_shm;
static uint32_t    g_shm_w, g_shm_h;

static void xshm_destroy(void) {
    if (!g_ximage) return;
    char *shmaddr = g_shm.shmaddr;
    if (g_xdpy) XShmDetach(g_xdpy, &g_shm);
    g_ximage->data = NULL;          /* 避免 XDestroyImage free 掉 shm 指针 */
    XDestroyImage(g_ximage);
    if (shmaddr && shmaddr != (char *)-1) shmdt(shmaddr);
    if (g_shm.shmid >= 0) shmctl(g_shm.shmid, IPC_RMID, NULL);
    memset(&g_shm, 0, sizeof(g_shm));
    g_shm.shmid = -1;
    g_ximage = NULL;
    g_xdpy = NULL;
    g_shm_w = g_shm_h = 0;
}

static int ensure_xshm(Display *dpy, uint32_t w, uint32_t h) {
    if (g_ximage && g_xdpy == dpy && g_shm_w == w && g_shm_h == h) return 0;
    xshm_destroy();
    if (!dpy || !real_XShmQueryExtension || !real_XShmQueryExtension(dpy)) return -1;

    int scr = DefaultScreen(dpy);
    g_ximage = XShmCreateImage(dpy, DefaultVisual(dpy, scr), DefaultDepth(dpy, scr),
                               ZPixmap, NULL, &g_shm, (unsigned int)w, (unsigned int)h);
    if (!g_ximage) return -2;

    size_t bytes = (size_t)g_ximage->bytes_per_line * h;
    g_shm.shmid = shmget(IPC_PRIVATE, bytes, IPC_CREAT | 0777);
    if (g_shm.shmid < 0) { xshm_destroy(); return -3; }
    g_shm.shmaddr = (char *)shmat(g_shm.shmid, NULL, 0);
    if (!g_shm.shmaddr || g_shm.shmaddr == (char *)-1) {
        g_shm.shmaddr = NULL; xshm_destroy(); return -4;
    }
    g_ximage->data = g_shm.shmaddr;
    g_shm.readOnly = False;
    if (!XShmAttach(dpy, &g_shm)) { xshm_destroy(); return -5; }
    XSync(dpy, False);

    g_xdpy = dpy;
    g_shm_w = w; g_shm_h = h;
    return 0;
}

static void present_xshm(VFLDisplay dpy, VFLDrawable drawable,
                         uint32_t w, uint32_t h) {
    if (ensure_xshm((Display *)dpy, w, h) != 0 || !g_pixels) return;

    /* host/glReadPixels：底行在前；XImage：顶行在前。逐行反向拷贝，不改 g_pixels。 */
    for (uint32_t y = 0; y < h; y++) {
        const uint8_t *src = g_pixels + (size_t)(h - 1u - y) * w * 4u;
        memcpy(g_ximage->data + (size_t)y * (size_t)g_ximage->bytes_per_line,
               src, (size_t)w * 4u);
    }

    if (real_glXWaitGL) real_glXWaitGL(dpy);     /* 真 swap 完成后 X 再写 */
    XShmPutImage((Display *)dpy, (Drawable)drawable,
                 DefaultGC((Display *)dpy, DefaultScreen((Display *)dpy)),
                 g_ximage, 0, 0, 0, 0, (int)w, (int)h, False);
    XSync((Display *)dpy, False);                /* 骨架简化；生产用 XShmCompletionEvent 双缓冲 */
    if (real_glXWaitX) real_glXWaitX(dpy);
}
#else
static void present_xshm(VFLDisplay dpy, VFLDrawable drawable,
                         uint32_t w, uint32_t h) {
    (void)dpy; (void)drawable; (void)w; (void)h;  /* 未启用 X11 回退 */
}
#endif

/* ---------- 拦截点 ---------- */

void glXSwapBuffers(VFLDisplay dpy, VFLDrawable drawable) {
    if (g_in_present) {                       /* 递归兜底 */
        if (real_glXSwapBuffers) real_glXSwapBuffers(dpy, drawable);
        return;
    }
    uint32_t w, h;
    int need_x11 = 0;

    pthread_mutex_lock(&g_lock);
    g_in_present = 1;
    ensure_real();
    query_glx_size(dpy, drawable, &w, &h);
    present_to_host(w, h);
    need_x11 = (present_readback(w, h) == 1);

    /* 真 swap 总是要调：RPC 失败也不能让应用卡死。 */
    if (real_glXSwapBuffers) real_glXSwapBuffers(dpy, drawable);

    /* 只有 GL blit 不可用时才走 X11；X 写 front buffer 必须在 swap 之后。 */
    if (need_x11) present_xshm(dpy, drawable, w, h);

    g_in_present = 0;
    pthread_mutex_unlock(&g_lock);
}

void eglSwapBuffers(VFLEGLDisplay dpy, VFLEGLSurface surf) {
    if (g_in_present) {
        if (real_eglSwapBuffers) real_eglSwapBuffers(dpy, surf);
        return;
    }
    uint32_t w, h;

    pthread_mutex_lock(&g_lock);
    g_in_present = 1;
    ensure_real();
    query_egl_size(dpy, surf, &w, &h);
    present_to_host(w, h);
    (void)present_readback(w, h);   /* 写入当前 GL back buffer，再让真 swap 翻出去 */
    if (real_eglSwapBuffers) real_eglSwapBuffers(dpy, surf);
    g_in_present = 0;
    pthread_mutex_unlock(&g_lock);

    /* TODO(v2)：EGL native window → X11 drawable 需 hook eglCreateWindowSurface 捕获；
     * Wayland 路径需 wl_shm/wl_buffer/wl_surface_attach。此处不猜测 native 类型。 */
}

/* ---------- 安装 ---------- */

void vfl_present_install(void) { ensure_real(); }

__attribute__((constructor))
static void vfl_present_auto_install(void) { vfl_present_install(); }
