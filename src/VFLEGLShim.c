// SPDX-License-Identifier: Apache-2.0
// ANGLE 的 libGLESv2.dylib 同时带 GL 和 EGL（导出的是 EGL_* 前缀名），
// 而 epoxy/virglrenderer 找的是标准 egl* 名字。这个 shim 把标准 egl* 转发到
// libGLESv2 的 EGL_*，让 epoxy 和 GL 走同一份 ANGLE 状态（libEGL.dylib 是另一套
// 独立状态，混用会导致 glGetString 拿到空上下文）。
#include <stddef.h>

typedef void *EGLDisplay;
typedef void *EGLContext;
typedef void *EGLSurface;
typedef void *EGLConfig;
typedef void *EGLImage;
typedef void *EGLSync;
typedef void *EGLClientBuffer;
typedef void *EGLNativeDisplayType;
typedef void *EGLNativePixmapType;
typedef void *EGLNativeWindowType;
typedef unsigned int EGLBoolean;
typedef unsigned int EGLenum;
typedef int EGLint;
typedef long long EGLAttrib;
typedef long long EGLTime;
typedef long long EGLuint64KHR;
typedef void (*__eglMustCastToProperFunctionPointerType)(void);

#define FWD(ret, name, eglname, args, call) \
    extern ret eglname args;                 \
    ret name args { return eglname call; }

FWD(EGLDisplay, eglGetDisplay, EGL_GetDisplay, (EGLNativeDisplayType d), (d))
FWD(EGLDisplay, eglGetPlatformDisplay, EGL_GetPlatformDisplay, (EGLenum p, void *d, const EGLAttrib *a), (p, d, a))
FWD(EGLDisplay, eglGetPlatformDisplayEXT, EGL_GetPlatformDisplayEXT, (EGLenum p, void *d, const EGLint *a), (p, d, a))
FWD(EGLBoolean, eglInitialize, EGL_Initialize, (EGLDisplay d, EGLint *maj, EGLint *min), (d, maj, min))
FWD(EGLBoolean, eglTerminate, EGL_Terminate, (EGLDisplay d), (d))
FWD(const char *, eglQueryString, EGL_QueryString, (EGLDisplay d, EGLint name), (d, name))
FWD(__eglMustCastToProperFunctionPointerType, eglGetProcAddress, EGL_GetProcAddress, (const char *n), (n))
FWD(EGLBoolean, eglChooseConfig, EGL_ChooseConfig, (EGLDisplay d, const EGLint *a, EGLConfig *c, EGLint n, EGLint *num), (d, a, c, n, num))
FWD(EGLBoolean, eglGetConfigs, EGL_GetConfigs, (EGLDisplay d, EGLConfig *c, EGLint n, EGLint *num), (d, c, n, num))
FWD(EGLBoolean, eglGetConfigAttrib, EGL_GetConfigAttrib, (EGLDisplay d, EGLConfig c, EGLint a, EGLint *v), (d, c, a, v))
FWD(EGLContext, eglCreateContext, EGL_CreateContext, (EGLDisplay d, EGLConfig c, EGLContext s, const EGLint *a), (d, c, s, a))
FWD(EGLBoolean, eglDestroyContext, EGL_DestroyContext, (EGLDisplay d, EGLContext c), (d, c))
FWD(EGLSurface, eglCreatePbufferSurface, EGL_CreatePbufferSurface, (EGLDisplay d, EGLConfig c, const EGLint *a), (d, c, a))
FWD(EGLSurface, eglCreateWindowSurface, EGL_CreateWindowSurface, (EGLDisplay d, EGLConfig c, EGLNativeWindowType w, const EGLint *a), (d, c, w, a))
FWD(EGLSurface, eglCreatePlatformWindowSurface, EGL_CreatePlatformWindowSurface, (EGLDisplay d, EGLConfig c, void *w, const EGLAttrib *a), (d, c, w, a))
FWD(EGLSurface, eglCreatePlatformWindowSurfaceEXT, EGL_CreatePlatformWindowSurfaceEXT, (EGLDisplay d, EGLConfig c, void *w, const EGLint *a), (d, c, w, a))
FWD(EGLSurface, eglCreatePixmapSurface, EGL_CreatePixmapSurface, (EGLDisplay d, EGLConfig c, EGLNativePixmapType p, const EGLint *a), (d, c, p, a))
FWD(EGLBoolean, eglDestroySurface, EGL_DestroySurface, (EGLDisplay d, EGLSurface s), (d, s))
FWD(EGLBoolean, eglMakeCurrent, EGL_MakeCurrent, (EGLDisplay d, EGLSurface draw, EGLSurface read, EGLContext c), (d, draw, read, c))
FWD(EGLContext, eglGetCurrentContext, EGL_GetCurrentContext, (void), ())
FWD(EGLDisplay, eglGetCurrentDisplay, EGL_GetCurrentDisplay, (void), ())
FWD(EGLSurface, eglGetCurrentSurface, EGL_GetCurrentSurface, (EGLint read), (read))
FWD(EGLBoolean, eglBindAPI, EGL_BindAPI, (EGLenum api), (api))
FWD(EGLenum, eglQueryAPI, EGL_QueryAPI, (void), ())
FWD(EGLBoolean, eglQueryContext, EGL_QueryContext, (EGLDisplay d, EGLContext c, EGLint a, EGLint *v), (d, c, a, v))
FWD(EGLBoolean, eglQuerySurface, EGL_QuerySurface, (EGLDisplay d, EGLSurface s, EGLint a, EGLint *v), (d, s, a, v))
FWD(EGLint, eglGetError, EGL_GetError, (void), ())
FWD(EGLBoolean, eglReleaseThread, EGL_ReleaseThread, (void), ())
FWD(EGLBoolean, eglSwapBuffers, EGL_SwapBuffers, (EGLDisplay d, EGLSurface s), (d, s))
FWD(EGLBoolean, eglSwapInterval, EGL_SwapInterval, (EGLDisplay d, EGLint i), (d, i))
FWD(EGLBoolean, eglWaitClient, EGL_WaitClient, (void), ())
FWD(EGLBoolean, eglWaitGL, EGL_WaitGL, (void), ())
FWD(EGLBoolean, eglWaitNative, EGL_WaitNative, (EGLint e), (e))
FWD(EGLBoolean, eglSurfaceAttrib, EGL_SurfaceAttrib, (EGLDisplay d, EGLSurface s, EGLint a, EGLint v), (d, s, a, v))
FWD(EGLImage, eglCreateImage, EGL_CreateImage, (EGLDisplay d, EGLContext c, EGLenum t, EGLClientBuffer b, const EGLAttrib *a), (d, c, t, b, a))
FWD(EGLBoolean, eglDestroyImage, EGL_DestroyImage, (EGLDisplay d, EGLImage i), (d, i))
FWD(EGLSync, eglCreateSync, EGL_CreateSync, (EGLDisplay d, EGLenum t, const EGLAttrib *a), (d, t, a))
FWD(EGLBoolean, eglDestroySync, EGL_DestroySync, (EGLDisplay d, EGLSync s), (d, s))
FWD(EGLint, eglClientWaitSync, EGL_ClientWaitSync, (EGLDisplay d, EGLSync s, EGLint f, EGLTime t), (d, s, f, t))
FWD(EGLBoolean, eglGetSyncAttrib, EGL_GetSyncAttrib, (EGLDisplay d, EGLSync s, EGLint a, EGLAttrib *v), (d, s, a, v))
FWD(EGLBoolean, eglWaitSync, EGL_WaitSync, (EGLDisplay d, EGLSync s, EGLint f), (d, s, f))
FWD(EGLImage, eglCreateImageKHR, EGL_CreateImageKHR, (EGLDisplay d, EGLContext c, EGLenum t, EGLClientBuffer b, const EGLint *a), (d, c, t, b, a))
FWD(EGLBoolean, eglDestroyImageKHR, EGL_DestroyImageKHR, (EGLDisplay d, EGLImage i), (d, i))
FWD(EGLSync, eglCreateSyncKHR, EGL_CreateSyncKHR, (EGLDisplay d, EGLenum t, const EGLint *a), (d, t, a))
FWD(EGLBoolean, eglDestroySyncKHR, EGL_DestroySyncKHR, (EGLDisplay d, EGLSync s), (d, s))
FWD(EGLint, eglClientWaitSyncKHR, EGL_ClientWaitSyncKHR, (EGLDisplay d, EGLSync s, EGLint f, EGLTime t), (d, s, f, t))
FWD(EGLBoolean, eglGetSyncAttribKHR, EGL_GetSyncAttribKHR, (EGLDisplay d, EGLSync s, EGLint a, EGLint *v), (d, s, a, v))
FWD(EGLBoolean, eglWaitSyncKHR, EGL_WaitSyncKHR, (EGLDisplay d, EGLSync s, EGLint f), (d, s, f))
FWD(EGLSurface, eglCreatePbufferFromClientBuffer, EGL_CreatePbufferFromClientBuffer, (EGLDisplay d, EGLenum b, EGLClientBuffer c, EGLConfig cfg, const EGLint *a), (d, b, c, cfg, a))
FWD(EGLBoolean, eglQueryDeviceAttribEXT, EGL_QueryDeviceAttribEXT, (void *dev, EGLint a, EGLint *v), (dev, a, v))
FWD(const char *, eglQueryDeviceStringEXT, EGL_QueryDeviceStringEXT, (void *dev, EGLint n), (dev, n))
FWD(EGLBoolean, eglQueryDisplayAttribEXT, EGL_QueryDisplayAttribEXT, (EGLDisplay d, EGLint a, EGLAttrib *v), (d, a, v))
FWD(const char *, eglQueryStringiANGLE, EGL_QueryStringiANGLE, (EGLDisplay d, EGLint name, EGLint index), (d, name, index))
FWD(EGLBoolean, eglQuerySurfacePointerANGLE, EGL_QuerySurfacePointerANGLE, (EGLDisplay d, EGLSurface s, EGLint a, void **v), (d, s, a, v))
