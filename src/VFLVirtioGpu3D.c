/* SPDX-License-Identifier: Apache-2.0
 * 激活 VZ virtio-gpu 3D（virgl）。
 *
 * VZ 的 VMM 里 virtio-gpu 3D 命令处理是完整的，但被 renderer->supportsVirgl()
 * （vtable slot 4）门控，VZ 自带的 SoftwareVirtioGpuRenderer 返回 0。
 * 这里在 VMM 进程里找到 device 对象，把 device+0x1BE0 的 renderer 换成我们自己的
 * 对象：vtable 放可写内存，除 slot 4 返回 1 外其余槽重新签名后指向原实现。
 * 这样 VZ 会协商 VIRTIO_GPU_F_VIRGL，guest 的 Mesa virgl 就会开始发 3D 命令。
 *
 * 只在 /var/mobile/Media/VFL/run/virgl3d 存在时启用（安全开关）。
 */
#include "VFLVirtioGpu3D.h"

#include <dlfcn.h>
#include <sys/uio.h>
#include <mach/mach.h>
#include <mach-o/dyld.h>
#include <pthread.h>
#include <ptrauth.h>
#include <stdarg.h>
#include <stdint.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern void (*vfl_hook_logf)(const char *fmt, ...);

#define VFL_VGPU_RENDERER_OFF        0x1BE0u
#define VFL_VGPU_RENDERER_VTABLE_OFF 0x1B9358u
#define VFL_VGPU_DEVICE_VTABLE_OFF   0x1BE9A0u
#define VFL_VGPU_VPTR_DIVERSITY      0x0FA1u

static uint64_t g_vtable[16] __attribute__((aligned(16)));
static uint64_t g_object[2] __attribute__((aligned(16)));
static int g_done = 0;

static void vlog(const char *fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof(buf) - 2, fmt, ap);
    va_end(ap);
    if (n < 0) return;
    buf[n++] = '\n';
    int fd = open("/var/mobile/Media/VFL/vmmhook.log", O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        ssize_t w = write(fd, buf, (size_t)n);
        (void)w;
        close(fd);
    }
}

/* slot 4: supportsVirgl */
static uint64_t vfl_supports_virgl(void) { return 1; }

static void vfl_build_vtable(uintptr_t base) {
    uintptr_t orig_vt = base + VFL_VGPU_RENDERER_VTABLE_OFF;
    for (int i = 0; i < 16; i++) {
        uint64_t orig = *(volatile uint64_t *)(orig_vt + 8 * i);
        void *fn = ptrauth_strip((void *)(uintptr_t)orig, ptrauth_key_asia);
        uint64_t diversity = (orig >> 32) & 0xFFFF;
        if (i == 4) fn = (void *)vfl_supports_virgl;
        uintptr_t slot = (uintptr_t)&g_vtable[i];
        uint64_t modifier = (uint64_t)slot | (diversity << 48);
        g_vtable[i] = (uint64_t)(uintptr_t)ptrauth_sign_unauthenticated(
            fn, ptrauth_key_asia, modifier);
    }
    g_object[0] = (uint64_t)(uintptr_t)ptrauth_sign_unauthenticated(
        (void *)g_vtable, ptrauth_key_asda,
        (uint64_t)(uintptr_t)g_object | ((uint64_t)VFL_VGPU_VPTR_DIVERSITY << 48));
    g_object[1] = 0;
    vlog("vtable built: slot4=%llx vptr=%llx", (unsigned long long)g_vtable[4],
         (unsigned long long)g_object[0]);
}

typedef int (*vfl_match_fn)(uintptr_t addr, void *ctx);

/* 在可读、不大的内存区里枚举所有低 48 位等于 needle 的 8 字节值；
 * fn 返回非 0 时停止并返回 1。 */
static int vfl_scan_each(uint64_t needle, vfl_match_fn fn, void *ctx) {
    static int pass_count = 0;
    int this_pass = __sync_add_and_fetch(&pass_count, 1);
    vm_address_t address = 0;
    vm_size_t size = 0;
    uint64_t scanned_bytes = 0;
    natural_t depth = 0;
    vm_region_submap_info_data_64_t info;
    mach_msg_type_number_t count = VM_REGION_SUBMAP_INFO_COUNT_64;
    uint8_t *buf = malloc(1 << 20);
    if (buf == NULL) return 0;
    for (;;) {
        count = VM_REGION_SUBMAP_INFO_COUNT_64;
        kern_return_t kr = vm_region_recurse_64(mach_task_self(), &address, &size,
                                                &depth, (vm_region_recurse_info_t)&info, &count);
        if (kr != KERN_SUCCESS) break;
        if (info.is_submap) {          /* 子映射：下钻一层，别把整个子映射当成一块 */
            depth++;
            continue;
        }
        if (size > (1ULL << 32) || !(info.protection & VM_PROT_READ)) {
            static int skipped_logged = 0;
            if (skipped_logged < 12) {
                skipped_logged++;
                vlog("skip region %p size=%llu prot=%x", (void *)address,
                     (unsigned long long)size, (unsigned)info.protection);
            }
            address += size;
            continue;
        }
        vm_address_t p = address;
        while (p < address + size) {
            vm_size_t chunk = address + size - p;
            if (chunk > (1 << 20)) chunk = 1 << 20;
            vm_size_t out = 0;
            if (vm_read_overwrite(mach_task_self(), p, chunk,
                                  (vm_address_t)buf, &out) != KERN_SUCCESS) {
                p += chunk;   /* 这一块读不了，跳过，别丢掉整个区域 */
                continue;
            }
            scanned_bytes += out;
            for (vm_size_t i = 0; i + 8 <= out; i += 8) {
                uint64_t v = *(uint64_t *)(buf + i);
                if ((v & 0x0000FFFFFFFFFFFFULL) == needle) {
                    if (fn((uintptr_t)(p + i), ctx)) {
                        free(buf);
                        return 1;
                    }
                }
            }
            p += chunk;
        }
        address += size;
        depth = 0;
    }
    if (this_pass <= 2) vlog("scan pass %d needle=%llx scanned=%llu bytes",
                             this_pass, (unsigned long long)needle,
                             (unsigned long long)scanned_bytes);
    free(buf);
    return 0;
}

struct vfl_dev_ctx {
    uintptr_t renderer;
    uintptr_t device_vt;
    uintptr_t device;
};

static int vfl_check_device(uintptr_t ref, void *ctxp) {
    struct vfl_dev_ctx *ctx = (struct vfl_dev_ctx *)ctxp;
    uintptr_t device = ref - VFL_VGPU_RENDERER_OFF;
    uint64_t dvptr = 0;
    vm_size_t out = 0;
    if (vm_read_overwrite(mach_task_self(), (vm_address_t)device, 8,
                          (vm_address_t)&dvptr, &out) != KERN_SUCCESS || out != 8) {
        return 0;
    }
    if ((dvptr & 0x0000FFFFFFFFFFFFULL) != (uint64_t)ctx->device_vt) {
        if (ctx->device == 0) {
            ctx->device = device;
            vlog("candidate device @ %p vptr=%llx (want %llx)", (void *)device,
                 (unsigned long long)dvptr, (unsigned long long)ctx->device_vt);
            ctx->device = 0;
        }
        return 0;
    }
    ctx->device = device;
    return 1;
}

struct vfl_vptr_ctx { uintptr_t vt; uintptr_t device_vt; int replaced; };

/* 找到带有效 ptrauth 签名的 renderer vptr 就地把 vptr 换成我们的 vtable。
 * 不跑 autda（这台 CPU 上验签失败会 SIGBUS）：用构造函数写下的字段指纹确认
 * 对象确实是 SoftwareVirtioGpuRenderer（[56] = 1.0f，[64..88) 全 0）。 */
static int vfl_check_vptr(uintptr_t addr, void *ctxp) {
    struct vfl_vptr_ctx *ctx = (struct vfl_vptr_ctx *)ctxp;
    uint8_t obj[96];
    vm_size_t out = 0;
    if (vm_read_overwrite(mach_task_self(), (vm_address_t)addr, sizeof(obj),
                          (vm_address_t)obj, &out) != KERN_SUCCESS || out != sizeof(obj)) return 0;
    uint64_t vptr = *(uint64_t *)obj;
    if ((vptr & 0x0000FFFFFFFFFFFFULL) != (uint64_t)ctx->vt) return 0;
    static int logged = 0, logged_signed = 0;
    if ((vptr >> 48) != 0 && logged_signed < 4) {
        logged_signed++;
        vlog("signed cand @ %p vptr=%llx f56=%08x q8=%llx", (void *)addr,
             (unsigned long long)vptr, *(uint32_t *)(obj + 56),
             (unsigned long long)*(uint64_t *)(obj + 8));
    }
    if (logged < 4) {
        logged++;
        vlog("cand @ %p vptr=%llx f56=%08x q64=%llx q72=%llx q80=%llx", (void *)addr,
             (unsigned long long)vptr, *(uint32_t *)(obj + 56),
             (unsigned long long)*(uint64_t *)(obj + 64),
             (unsigned long long)*(uint64_t *)(obj + 72),
             (unsigned long long)*(uint64_t *)(obj + 80));
        if (logged == 1) {
            for (int row = 0; row < 8; row++) {
                vlog("  +%02x: %016llx %016llx", row * 16,
                     (unsigned long long)*(uint64_t *)(obj + row * 16),
                     (unsigned long long)*(uint64_t *)(obj + row * 16 + 8));
            }
        }
    }
    /* 构造函数写了 [8] = device + 0x1BC0；反推 device，核对它的 vptr。 */
    uint64_t q8 = *(uint64_t *)(obj + 8);
    if (q8 == 0) return 0;
    uintptr_t device = (uintptr_t)q8 - 0x1BC0;
    uint64_t dvptr = 0;
    vm_size_t dout = 0;
    if (vm_read_overwrite(mach_task_self(), (vm_address_t)device, 8,
                          (vm_address_t)&dvptr, &dout) != KERN_SUCCESS || dout != 8) return 0;
    if ((dvptr & 0x0000FFFFFFFFFFFFULL) != (uint64_t)ctx->device_vt) return 0;
    vlog("fingerprint hit: obj=%p q8=%llx device=%p f56=%08x", (void *)addr,
         (unsigned long long)q8, (void *)device, *(uint32_t *)(obj + 56));
    uintptr_t modifier = addr | ((uintptr_t)VFL_VGPU_VPTR_DIVERSITY << 48);
    uint64_t signed_ours = (uint64_t)(uintptr_t)ptrauth_sign_unauthenticated(
        (void *)g_vtable, ptrauth_key_asda, modifier);
    *(volatile uint64_t *)addr = signed_ours;
    vlog("REPLACED renderer vptr @ %p (orig=%llx sig=%llx)", (void *)addr,
         (unsigned long long)vptr, (unsigned long long)signed_ours);
    ctx->replaced = 1;
    return 1;
}

struct vfl_renderer_ctx { uintptr_t vt; uintptr_t obj; };
static int vfl_check_renderer(uintptr_t addr, void *ctxp) {
    struct vfl_renderer_ctx *ctx = (struct vfl_renderer_ctx *)ctxp;
    ctx->obj = addr;   /* vptr 在对象偏移 0，值所在地址就是对象地址 */
    return 1;
}

/* 按 device vtable 找 device 对象：vptr 在对象偏移 0，+0x1BE0 应指向 renderer */
struct vfl_dev_direct_ctx { uintptr_t renderer_vt; uintptr_t device; };
static int vfl_check_device_direct(uintptr_t vptr_addr, void *ctxp) {
    struct vfl_dev_direct_ctx *ctx = (struct vfl_dev_direct_ctx *)ctxp;
    uintptr_t device = vptr_addr;
    uint64_t renderer = 0;
    vm_size_t out = 0;
    if (vm_read_overwrite(mach_task_self(), (vm_address_t)(device + VFL_VGPU_RENDERER_OFF), 8,
                          (vm_address_t)&renderer, &out) != KERN_SUCCESS || out != 8) return 0;
    if (renderer == 0) return 0;
    uint64_t rvptr = 0;
    if (vm_read_overwrite(mach_task_self(), (vm_address_t)(uintptr_t)renderer, 8,
                          (vm_address_t)&rvptr, &out) != KERN_SUCCESS || out != 8) return 0;
    if ((rvptr & 0x0000FFFFFFFFFFFFULL) != (uint64_t)ctx->renderer_vt) return 0;
    ctx->device = device;
    return 1;
}

static void *vfl_vgpu3d_thread(void *arg) {
    (void)arg;
    if (access("/var/mobile/Media/VFL/run/virgl3d", F_OK) != 0) {
        vlog("disabled (create /var/mobile/Media/VFL/run/virgl3d to enable)");
        return NULL;
    }
    uintptr_t base = (uintptr_t)_dyld_get_image_header(0);
    uintptr_t renderer_vt = base + VFL_VGPU_RENDERER_VTABLE_OFF;
    uintptr_t device_vt = base + VFL_VGPU_DEVICE_VTABLE_OFF;
    vlog("start base=%p renderer_vt=%p device_vt=%p", (void *)base,
         (void *)renderer_vt, (void *)device_vt);
    vfl_build_vtable(base);
    for (int tries = 0; tries < 1500 && !g_done; tries++) {
        /* 直接改 renderer 对象的 vptr：找到值低 48 位等于 renderer vtable 的 8 字节，
         * 用 ptrauth 验签（diversity 0x0FA1，modifier = 对象地址）确认它确实是
         * 带签名的 vptr，再换成我们 vtable 的签名指针。 */
        struct vfl_vptr_ctx { uintptr_t vt; uintptr_t device_vt; int replaced; } vc = { renderer_vt, device_vt, 0 };
        if (vfl_scan_each(renderer_vt, vfl_check_vptr, &vc) && vc.replaced) {
            g_done = 1;
            break;
        }
        struct vfl_dev_direct_ctx ddc = { renderer_vt, 0 };
        if (vfl_scan_each(device_vt, vfl_check_device_direct, &ddc) && ddc.device != 0) {
            vlog("device (by vtable) @ %p", (void *)ddc.device);
            *(volatile uint64_t *)(ddc.device + VFL_VGPU_RENDERER_OFF) =
                (uint64_t)(uintptr_t)g_object;
            vlog("REPLACED device->renderer = %p", (void *)g_object);
            g_done = 1;
            break;
        }
        struct vfl_renderer_ctx rc = { renderer_vt, 0 };
        if (vfl_scan_each(renderer_vt, vfl_check_renderer, &rc) && rc.obj != 0) {
            vlog("renderer object @ %p vptr=%llx", (void *)rc.obj,
                 (unsigned long long)*(volatile uint64_t *)rc.obj);
            struct vfl_dev_ctx dc = { rc.obj, device_vt, 0 };
            if (vfl_scan_each(rc.obj, vfl_check_device, &dc) && dc.device != 0) {
                vlog("device @ %p", (void *)dc.device);
                *(volatile uint64_t *)(dc.device + VFL_VGPU_RENDERER_OFF) =
                    (uint64_t)(uintptr_t)g_object;
                vlog("REPLACED device->renderer = %p", (void *)g_object);
                g_done = 1;
                break;
            }
        }
        usleep(tries < 200 ? 20 * 1000 : 500 * 1000);
    }
    vlog("thread exit done=%d", g_done);
    return NULL;
}


/* 找 VMM 主映像（不要盲信 image 0：早期构造函数里它不一定是主程序）。 */
static uintptr_t vfl_vmm_base(void) {
    uint32_t count = _dyld_image_count();
    for (uint32_t i = 0; i < count; i++) {
        const char *name = _dyld_get_image_name(i);
        if (name != NULL && strstr(name, "VirtualMachine") != NULL) {
            return (uintptr_t)_dyld_get_image_header(i);
        }
    }
    return (uintptr_t)_dyld_get_image_header(0);
}


/* ---- virglrenderer 桥接 ---- */
typedef int (*vgr_init_fn)(void *cookie, int flags, void *cb);
typedef void (*vgr_get_cap_fn)(uint32_t set, uint32_t *ver, uint32_t *size);
typedef void (*vgr_fill_caps_fn)(uint32_t set, uint32_t ver, void *caps);
typedef int (*vgr_ctx_create_fn)(uint32_t handle, uint32_t nlen, const char *name);
typedef void (*vgr_ctx_destroy_fn)(uint32_t handle);
typedef int (*vgr_submit_fn)(void *buf, int ctx_id, int ndw);
typedef void (*vgr_ctx_res_fn)(int ctx_id, int res);
typedef int (*vgr_res_create_fn)(void *args, void *iov, uint32_t num);
typedef void (*vgr_res_unref_fn)(uint32_t handle);

static vgr_init_fn p_vgr_init;
static vgr_get_cap_fn p_vgr_get_cap;
static vgr_fill_caps_fn p_vgr_fill_caps;
static vgr_ctx_create_fn p_vgr_ctx_create;
static vgr_ctx_destroy_fn p_vgr_ctx_destroy;
static vgr_submit_fn p_vgr_submit;
static vgr_ctx_res_fn p_vgr_ctx_attach;
static vgr_ctx_res_fn p_vgr_ctx_detach;
static vgr_res_create_fn p_vgr_res_create;
static vgr_res_unref_fn p_vgr_res_unref;
typedef int (*vgr_res_attach_iov_fn)(int, struct iovec *, int);
static vgr_res_attach_iov_fn p_vgr_res_attach_iov;

static void vfl_vgr_resolve(void) {
    p_vgr_init = (vgr_init_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_init");
    p_vgr_get_cap = (vgr_get_cap_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_get_cap_set");
    p_vgr_fill_caps = (vgr_fill_caps_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_fill_caps");
    p_vgr_ctx_create = (vgr_ctx_create_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_context_create");
    p_vgr_ctx_destroy = (vgr_ctx_destroy_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_context_destroy");
    p_vgr_submit = (vgr_submit_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_submit_cmd");
    p_vgr_ctx_attach = (vgr_ctx_res_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_ctx_attach_resource");
    p_vgr_ctx_detach = (vgr_ctx_res_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_ctx_detach_resource");
    p_vgr_res_create = (vgr_res_create_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_resource_create");
    p_vgr_res_unref = (vgr_res_unref_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_resource_unref");
    p_vgr_res_attach_iov = (vgr_res_attach_iov_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_resource_attach_iov");
}

static void vfl_vgr_log(int level, const char *msg, void *ud) {
    (void)ud;
    vlog("virgl[%d] %s", level, msg ? msg : "(null)");
}

static void vfl_write_fence(void *cookie, uint32_t fence) { (void)cookie; (void)fence; }

/* ---- 外部 EGL winsys（darwin/iOS 上 virglrenderer 的 EGL 路径需要 ENABLE_GBM，
 *      用不了；它提供 v4 回调：调用方给 EGLDisplay + GL 上下文，这里用 ANGLE。---- */
typedef void *vfl_EGLDisplay, *vfl_EGLConfig, *vfl_EGLContext, *vfl_EGLSurface;
typedef unsigned int vfl_EGLBoolean, vfl_EGLenum, vfl_EGLint;

static void *g_angle_h;
static void *vfl_angle_sym(const char *name) {
    if (!g_angle_h) {
        g_angle_h = dlopen("/var/jb/var/mobile/Media/VFL/gpu/angle/libGLESv2.dylib", RTLD_NOW | RTLD_GLOBAL);
    }
    return g_angle_h ? dlsym(g_angle_h, name) : NULL;
}

static void *g_vfl_egl_dpy;
static void *g_vfl_egl_cfg;
static void *g_vfl_egl_surf;
static void *g_vfl_egl_master_ctx;   /* 所有 ANGLE 上下文共享同一个 share group */
static int g_vfl_egl_inited;
struct vfl_surf_entry { pthread_t thread; void *surf; };
static struct vfl_surf_entry g_vfl_surfs[32];
static int g_vfl_surf_count;

static void *vfl_egl_get_display(void *cookie) {
    (void)cookie;
    if (g_vfl_egl_dpy) return g_vfl_egl_dpy;
    /* 和 App 里一样：强制 ANGLE 的 Metal 后端（默认走 Vulkan/MoltenVK 会崩）。 */
    setenv("ANGLE_DEFAULT_PLATFORM", "metal", 1);
    void *(*getPlatformDisplay)(unsigned int, void *, const int *) =
        vfl_angle_sym("EGL_GetPlatformDisplayEXT");
    unsigned int (*initialize)(void *, int *, int *) = vfl_angle_sym("EGL_Initialize");
    void *d = NULL;
    if (getPlatformDisplay) {
        const int attribs[] = { 0x3203 /*EGL_PLATFORM_ANGLE_TYPE_ANGLE*/,
                                0x3489 /*EGL_PLATFORM_ANGLE_TYPE_METAL_ANGLE*/, 0x3038 };
        d = getPlatformDisplay(0x3202 /*EGL_PLATFORM_ANGLE_ANGLE*/, NULL, attribs);
    }
    if (!d) {
        void *(*getDisplay)(void *) = vfl_angle_sym("eglGetDisplay");
        if (getDisplay) d = getDisplay(NULL);
        initialize = dlsym(RTLD_DEFAULT, "eglInitialize");
    }
    if (!d) { vlog("EGL: 取 display 失败"); return NULL; }
    if (!initialize) initialize = vfl_angle_sym("eglInitialize");
    if (!initialize) { vlog("EGL: 缺 eglInitialize"); return NULL; }
    int maj = 0, min = 0;
    if (!initialize(d, &maj, &min)) { vlog("EGL: eglInitialize 失败"); return NULL; }
    vlog("EGL 初始化成功 %d.%d", maj, min);
    {
        const char *(*queryString)(void *, int) = vfl_angle_sym("EGL_QueryString");
        if (!queryString) queryString = vfl_angle_sym("eglQueryString");
        const char *ext = queryString ? queryString(d, 0x3055 /*EGL_EXTENSIONS*/) : NULL;
        vlog("EGL extensions: %s", ext ? ext : "(null)");
    }
    g_vfl_egl_dpy = d;
    return d;
}

static void *vfl_egl_create_context(void *cookie, int scanout_idx, void *param) {
    (void)cookie; (void)scanout_idx; (void)param;
    void *dpy = vfl_egl_get_display(NULL);
    if (!dpy) return NULL;
    unsigned int (*bindAPI)(unsigned int) = vfl_angle_sym("EGL_BindAPI");
    if (!bindAPI) bindAPI = vfl_angle_sym("eglBindAPI");
    if (bindAPI) bindAPI(0x30A0 /*EGL_OPENGL_ES_API*/);
    if (!g_vfl_egl_cfg) {
        unsigned int (*chooseConfig)(void *, const int *, void **, int, int *) =
            vfl_angle_sym("EGL_ChooseConfig");
        if (!chooseConfig) chooseConfig = vfl_angle_sym("eglChooseConfig");
        if (chooseConfig) {
            const int attribs[] = {
                0x3033 /*EGL_SURFACE_TYPE*/, 0x0001 /*EGL_PBUFFER_BIT*/,
                0x3040 /*EGL_RENDERABLE_TYPE*/, 0x0040 /*EGL_OPENGL_ES3_BIT*/,
                0x3024, 8, 0x3023, 8, 0x3022, 8, 0x3021, 8,
                0x3038
            };
            int n = 0;
            if (!chooseConfig(dpy, attribs, &g_vfl_egl_cfg, 1, &n) || n < 1 || !g_vfl_egl_cfg) {
                vlog("EGL: eglChooseConfig 失败");
                return NULL;
            }
        }
    }
    void *(*createContext)(void *, void *, void *, const int *) = vfl_angle_sym("EGL_CreateContext");
    if (!createContext) createContext = vfl_angle_sym("eglCreateContext");
    if (!createContext || !g_vfl_egl_cfg) { vlog("EGL: 缺 eglCreateContext"); return NULL; }
    const int ctx_attribs[] = { 0x3098 /*EGL_CONTEXT_CLIENT_VERSION*/, 3, 0x3038 };
    void *ctx = createContext(dpy, g_vfl_egl_cfg, g_vfl_egl_master_ctx, ctx_attribs);
    if (ctx && !g_vfl_egl_master_ctx) g_vfl_egl_master_ctx = ctx;
    vlog("EGL: createContext -> %p (share=%p cfg=%p) th=%p", ctx, g_vfl_egl_master_ctx,
         g_vfl_egl_cfg, (void *)pthread_self());
    return ctx;
}

static void vfl_egl_destroy_context(void *cookie, void *ctx) {
    (void)cookie;
    void (*destroyContext)(void *, void *) = vfl_angle_sym("EGL_DestroyContext");
    if (!destroyContext) destroyContext = vfl_angle_sym("eglDestroyContext");
    if (destroyContext && ctx) destroyContext(g_vfl_egl_dpy, ctx);
    if (ctx == g_vfl_egl_master_ctx) g_vfl_egl_master_ctx = NULL;
}

static int vfl_egl_make_current(void *cookie, int scanout_idx, void *ctx) {
    (void)cookie; (void)scanout_idx;
    void *dpy = g_vfl_egl_dpy;
    if (!dpy) return -1;
    /* 每个线程一个 pbuffer surface：ANGLE 不允许同一个 surface 在两个线程 current
     * （否则 eglMakeCurrent 报 EGL_BAD_ACCESS）。 */
    void *surf = NULL;
    {
        pthread_t me = pthread_self();
        for (int i = 0; i < g_vfl_surf_count; i++) {
            if (pthread_equal(g_vfl_surfs[i].thread, me)) { surf = g_vfl_surfs[i].surf; break; }
        }
        if (!surf && g_vfl_egl_cfg && g_vfl_surf_count < 32) {
            void *(*createPbuffer)(void *, void *, const int *) = vfl_angle_sym("EGL_CreatePbufferSurface");
            if (!createPbuffer) createPbuffer = vfl_angle_sym("eglCreatePbufferSurface");
            if (createPbuffer) {
                const int attribs[] = { 0x3057, 16, 0x3056, 16, 0x3038 };
                surf = createPbuffer(dpy, g_vfl_egl_cfg, attribs);
                if (surf) {
                    g_vfl_surfs[g_vfl_surf_count].thread = me;
                    g_vfl_surfs[g_vfl_surf_count].surf = surf;
                    g_vfl_surf_count++;
                }
            }
        }
    }
    if (!surf) return -1;
    unsigned int (*makeCurrent)(void *, void *, void *, void *) = vfl_angle_sym("EGL_MakeCurrent");
    if (!makeCurrent) makeCurrent = vfl_angle_sym("eglMakeCurrent");
    if (!makeCurrent) return -1;
    if (!makeCurrent(dpy, surf, surf, ctx)) {
        int (*getError)(void) = vfl_angle_sym("EGL_GetError");
        if (!getError) getError = vfl_angle_sym("eglGetError");
        vlog("EGL: eglMakeCurrent 失败 (dpy=%p surf=%p ctx=%p) err=0x%x th=%p", dpy, surf,
             ctx, getError ? getError() : 0, (void *)pthread_self());
        return -1;
    }
    vlog("EGL: makeCurrent ok (surf=%p ctx=%p) th=%p", surf, ctx, (void *)pthread_self());
    return 0;
}

static int vfl_get_drm_fd(void *cookie) { (void)cookie; return -1; }

struct vfl_vgr_callbacks {
    int version;
    void (*write_fence)(void *cookie, uint32_t fence);
    void *(*create_gl_context)(void *cookie, int scanout_idx, void *param);
    void (*destroy_gl_context)(void *cookie, void *ctx);
    int (*make_current)(void *cookie, int scanout_idx, void *ctx);
    int (*get_drm_fd)(void *cookie);
    void *write_context_fence;
    void *get_server_fd;
    void *(*get_egl_display)(void *cookie);
};

static uint64_t vfl_vgr_slot10(void) {
    static int inited = 0;
    if (!inited) {
        inited = 1;
        vfl_vgr_resolve();
        vlog("virgl bridge: init=%p get_cap=%p fill=%p ctx=%p submit=%p res=%p",
             (void *)p_vgr_init, (void *)p_vgr_get_cap, (void *)p_vgr_fill_caps,
             (void *)p_vgr_ctx_create, (void *)p_vgr_submit, (void *)p_vgr_res_create);
        {
            void (*setlog)(void *, void *) = (void (*)(void *, void *))dlsym(RTLD_DEFAULT, "virgl_set_log_callback");
            if (setlog) setlog((void *)vfl_vgr_log, NULL);
        }
        if (p_vgr_init) {
            /* 必须 static：virglrenderer 只存指针，slot10 返回后栈上的 cb 就失效了。 */
            static struct vfl_vgr_callbacks cb;
            memset(&cb, 0, sizeof(cb));
            cb.version = 4;
            cb.write_fence = vfl_write_fence;
            cb.create_gl_context = vfl_egl_create_context;
            cb.destroy_gl_context = vfl_egl_destroy_context;
            cb.make_current = vfl_egl_make_current;
            cb.get_drm_fd = vfl_get_drm_fd;
            cb.get_egl_display = vfl_egl_get_display;
            /* 不走 USE_EGL（那条路要 ENABLE_GBM）；用 v4 外部 EGL winsys + ANGLE。 */
            static int vfl_vgr_cookie;
            int rc = p_vgr_init(&vfl_vgr_cookie, 2 /*THREAD_SYNC*/ | 16 /*USE_GLES*/, &cb);
            vlog("virgl_renderer_init rc=%d", rc);
        }
    }
    return 2;   /* capsets: virgl + virgl2 */
}

static uint64_t vfl_vgr_slot11(uint32_t id) {
    uint32_t ver = 0, size = 0;
    if (p_vgr_get_cap) p_vgr_get_cap(id, &ver, &size);
    vlog("get_cap_set id=%u -> ver=%u size=%u", id, ver, size);
    return ((uint64_t)size << 32) | ver;
}

/* vrend 的 fill_caps 直接调 GL，需要当前线程有 GL 上下文 */
static void vfl_ensure_gl_current(void) {
    void *(*getCurrent)(void) = vfl_angle_sym("EGL_GetCurrentContext");
    if (!getCurrent) getCurrent = vfl_angle_sym("eglGetCurrentContext");
    if (getCurrent && getCurrent() != NULL) return;
    void *ctx = vfl_egl_create_context(NULL, 0, NULL);
    if (ctx) vfl_egl_make_current(NULL, 0, ctx);
}

static uintptr_t g_vfl_dispatch_sp;
static uint64_t g_vfl_slot_calls;
static uint64_t g_vfl_entry_regs[9];
static uintptr_t g_vfl_entry_x23;
static uintptr_t g_vfl_entry_x22;

/* VZ slot 12（GET_CAPSET）用 x8（sret 指针 = sp_VZ + 1416）传出一个结果结构体：
 *   out+0    u64  caps 字节数（VZ 用 64 位 ldr 读，并用 size+24 校验响应缓冲区）
 *   out+8    u64  caps 数据指针（VZ 会 free 它；CI 里 NOP 掉 free 故不释放也安全）
 *   out+108  u8   ok 标志（= sp+1524，非 0 时 VZ 填 VIRTIO_GPU_RESP_OK_CAPSET=0x1103）
 */
static uint64_t vfl_vgr_slot12(uint32_t id, uint32_t ver, uint8_t *out) {
    uint32_t mv = 0, ms = 0;
    if (p_vgr_get_cap) p_vgr_get_cap(id, &mv, &ms);
    void *buf = ms ? calloc(1, ms) : NULL;
    vfl_ensure_gl_current();
    if (buf && p_vgr_fill_caps) p_vgr_fill_caps(id, ver, buf);
    if (out) {
        *(uint64_t *)(out + 0) = ms;
        *(uint64_t *)(out + 8) = (uint64_t)(uintptr_t)buf;
        out[108] = 1;
        *(uint64_t *)(out + 112) = 0;
    }
    vlog("fill_caps id=%u ver=%u size=%u buf=%p out=%p", id, ver, ms, buf, out);
    return 0;
}

static uint64_t vfl_vgr_slot13(uint32_t ctx, const char *name, uint32_t nlen) {
    int rc = p_vgr_ctx_create ? p_vgr_ctx_create(ctx, nlen, name) : -1;
    vlog("ctx_create id=%u nlen=%u rc=%d", ctx, nlen, rc);
    return (uint64_t)rc;
}

static uint64_t vfl_vgr_slot14(uint32_t ctx) {
    if (p_vgr_ctx_destroy) p_vgr_ctx_destroy(ctx);
    vlog("ctx_destroy id=%u", ctx);
    return 0;
}

static uint64_t vfl_vgr_slot15(uint32_t ctx, uint32_t res) {
    if (p_vgr_ctx_attach) p_vgr_ctx_attach((int)ctx, (int)res);
    vlog("ctx_attach ctx=%u res=%u", ctx, res);
    return 0;
}

static uint64_t vfl_vgr_slot16(uint32_t ctx, uint32_t res) {
    if (p_vgr_ctx_detach) p_vgr_ctx_detach((int)ctx, (int)res);
    vlog("ctx_detach ctx=%u res=%u", ctx, res);
    return 0;
}


static uint64_t vfl_vgr_slot_xfer(int slot, void *arg, void *a3, void *a4) {
    static int printed;
    if (printed < 8) {
        printed++;
        char h[320]; int p = 0;
        const uint32_t *w = (const uint32_t *)arg;
        for (int i = 0; i < 24; i++) p += snprintf(h + p, sizeof(h) - p, " %u", w[i]);
        vlog("xfer slot=%d arg=%p:%s", slot, arg, h);
        for (int k = 0; k < 2; k++) {
            void *ptr = k == 0 ? a3 : a4;
            if (!ptr || (uintptr_t)ptr < 0x100000000ULL) continue;
            uint32_t mem[12] = {0}; vm_size_t out = 0;
            if (vm_read_overwrite(mach_task_self(), (vm_address_t)ptr, sizeof(mem),
                                  (vm_address_t)mem, &out) == KERN_SUCCESS && out == sizeof(mem)) {
                char hh[160]; int q = 0;
                for (int i = 0; i < 12; i++) q += snprintf(hh + q, sizeof(hh) - q, " %08x", mem[i]);
                vlog("   xfer a%d=%p:%s", k + 3, ptr, hh);
            }
        }
    }
    return 0;
}

static uint64_t vfl_vgr_slot17(uint32_t ctx, void *cmd) {
    uint64_t *w = (uint64_t *)cmd;
    if (!w || !w[1] || w[2] <= w[1] || !p_vgr_submit) return 0;
    vfl_ensure_gl_current();
    int n = (int)((w[2] - w[1]) / 16);
    if (n > 16) n = 16;
    for (int i = 0; i < n; i++) {
        uint64_t ent[2] = {0};
        vm_size_t out = 0;
        if (vm_read_overwrite(mach_task_self(), (vm_address_t)(w[1] + i * 16), 16,
                              (vm_address_t)ent, &out) != KERN_SUCCESS || out != 16) break;
        uint64_t addr = ent[0];
        uint32_t len = (uint32_t)ent[1];
        if (addr < 0x100000000ULL || addr > 0x800000000000ULL || len < 4 || len > 1 << 24) continue;
        uint32_t *buf = malloc(len);
        if (!buf) continue;
        if (vm_read_overwrite(mach_task_self(), (vm_address_t)addr, len,
                              (vm_address_t)buf, &out) == KERN_SUCCESS && out == len) {
            p_vgr_submit(buf, ctx, len / 4);
            if (i == 0 && n <= 2)
                vlog("submit ctx=%u ndw=%u hdr=%08x", ctx, len / 4, buf[0]);
        }
        free(buf);
    }
    return 0;
}

/* ---- 资源创建（slot 6）：3D 走 virglrenderer，2D 调回原 SoftwareVirtioGpuRenderer ---- */
typedef int (*vfl_orig_slot6_fn)(void *self, const uint32_t *args);

static vfl_orig_slot6_fn vfl_orig_slot6(void) {
    static vfl_orig_slot6_fn fn;
    if (fn) return fn;
    uintptr_t base = vfl_vmm_base();
    uint64_t *vt = (uint64_t *)(base + 0x1B9358);
    uint64_t raw = vt[6];
    /* 运行时槽里是已签名的指针：低 48 位是地址，高 16 位是签名。
     * diversity 来自二进制里的 chained fixup 条目（slot 6 = 0xE20A）。 */
    uintptr_t addr = (uintptr_t)(raw & 0x0000FFFFFFFFFFFFULL);
    uintptr_t modifier = (uintptr_t)&vt[6] | ((uintptr_t)0xE20A << 48);
    vlog("orig slot6: vt=%p raw=%llx addr=%p mod=%p", (void *)vt,
         (unsigned long long)raw, (void *)addr, (void *)modifier);
    /* 先只打日志、不认证（认证失败会 SIGBUS），下个版本再调 */
    return NULL;
}

/* 我们通过 virglrenderer 创建的 3D 资源 */
static uint32_t g_vfl_3d_res[64];
static int g_vfl_3d_res_n;
static int vfl_is_3d_res(uint32_t h) {
    for (int i = 0; i < g_vfl_3d_res_n; i++) if (g_vfl_3d_res[i] == h) return 1;
    return 0;
}
static void vfl_mark_3d_res(uint32_t h) {
    if (g_vfl_3d_res_n < 64 && !vfl_is_3d_res(h)) g_vfl_3d_res[g_vfl_3d_res_n++] = h;
}

static uint64_t g_vfl_entry_regs[9];
static void vfl_save_regs(uint64_t r[9]) {
    __asm__ volatile("mov x16, %0\n\t"
                     "stp x0, x1, [x16, #0]\n\t"
                     "stp x2, x3, [x16, #16]\n\t"
                     "stp x4, x5, [x16, #32]\n\t"
                     "stp x6, x7, [x16, #48]\n\t"
                     "str x8, [x16, #64]\n\t"
                     :: "r"(r) : "x16", "memory");
}

/* ---- attach_backing / unref（slot 5 / slot 9）----
 * 精确调用点（由反汇编的 supportsVirgl 分支追踪确认）：
 *   attach_backing: slot 5 @ 0x1652ec（ret 0x1652f0），w1=res_id，x2=&{iovec* begin, end, cap}
 *   unref:          slot 9 @ 0x1629cc（ret 0x1629d0），w1=res_id
 * 非 3D 资源直接调回 VZ 原 vtable 方法（blraa + 原 diversity），返回值原样交还。 */

static uint64_t vfl_call_vz_orig_slot(uint32_t idx, uint32_t div16, uint64_t a0, uint64_t a1, uint64_t a2) {
    uintptr_t base = vfl_vmm_base();
    uint64_t *vt = (uint64_t *)(base + 0x1B9358);
    uint64_t fn = vt[idx];
    uintptr_t diversity = (uintptr_t)&vt[idx] | ((uintptr_t)div16 << 48);
    register uint64_t x0 __asm__("x0") = a0;
    register uint64_t x1 __asm__("x1") = a1;
    register uint64_t x2 __asm__("x2") = a2;
    __asm__ volatile(
        "mov x8, %[fn]\n\t"
        "mov x17, %[div]\n\t"
        "blraa x8, x17\n\t"
        : [x0] "+r"(x0), [x1] "+r"(x1), [x2] "+r"(x2)
        : [fn] "r"(fn), [div] "r"(diversity)
        : "x8", "x17", "x30", "memory");
    return x0;
}

static uint64_t vfl_vgr_attach_backing(void *self, uint32_t res, void *vec_ptr) {
    if (!vfl_is_3d_res(res)) {
        return vfl_call_vz_orig_slot(5, 0x8796, (uint64_t)(uintptr_t)self, res, (uint64_t)(uintptr_t)vec_ptr);
    }
    struct iovec *begin = vec_ptr ? *(struct iovec **)vec_ptr : NULL;
    struct iovec *end = (vec_ptr && (uintptr_t)vec_ptr < 0x800000000000ULL) ?
                        *(struct iovec **)((uint8_t *)vec_ptr + 8) : NULL;
    int cnt = (begin && end && end > begin) ? (int)((uintptr_t)end - (uintptr_t)begin) / (int)sizeof(struct iovec) : 0;
    vlog("attach_backing res=%u 3d=%d cnt=%d begin=%p", res, vfl_is_3d_res(res), cnt, begin);
    if (!p_vgr_res_attach_iov || !begin || cnt <= 0) return 0x1203u;
    /* virglrenderer 保存 iov 指针并在后续 free()，必须单独堆拷贝 */
    struct iovec *copy = calloc(cnt, sizeof(struct iovec));
    if (!copy) return 0x1203u;
    memcpy(copy, begin, (size_t)cnt * sizeof(struct iovec));
    typedef void (*detach_fn)(int, struct iovec **, int *);
    detach_fn det = (detach_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_resource_detach_iov");
    if (det) det((int)res, NULL, NULL);
    int rc = p_vgr_res_attach_iov((int)res, copy, cnt);
    vlog("   virgl attach_iov res=%u n=%d rc=%d first=[%p,%zu]",
         res, cnt, rc, copy[0].iov_base, copy[0].iov_len);
    if (rc != 0) { free(copy); return 0x1203u; }
    return 0x1100u;   /* VIRTIO_GPU_RESP_OK_NODATA */
}

static uint64_t vfl_vgr_unref(void *self, uint32_t res) {
    if (!vfl_is_3d_res(res)) {
        return vfl_call_vz_orig_slot(9, 0xC362, (uint64_t)(uintptr_t)self, res, 0);
    }
    if (p_vgr_res_unref) {
        p_vgr_res_unref((int)res);
        vlog("unref 3D res=%u", res);
        return 0x1100u;
    }
    return 0x1203u;
}

static uint64_t vfl_vgr_slot6(void *self, const uint32_t *a) {
    /* VZ 的 struct：handle, target, format, bind, width, height, depth, array_size,
     * last_level, nr_samples, flags（= virgl_renderer_resource_create_args） */
    (void)self;
    char hex[160]; int p = 0;
    for (int i = 0; i < 18; i++) p += snprintf(hex + p, sizeof(hex) - p, " %u", a[i]);
    vlog("res_create3d raw:%s", hex);
    vfl_ensure_gl_current();
    uint32_t args[11] = { a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10] };
    int rc = p_vgr_res_create ? p_vgr_res_create(args, NULL, 0) : -1;
    vlog("res_create3d h=%u target=%u fmt=%u bind=%u %ux%ux%u arr=%u lvl=%u ns=%u flags=%u rc=%d",
         args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8], args[9],
         args[10], rc);
    if (rc == 0) vfl_mark_3d_res(args[0]);
    return (uint64_t)(int64_t)rc;
}

/* ---- 通用全寄存器保留探针（用 VZ 原 SP 的 C 调用让出返回地址） ----
 * 用在 VZ 的 blraa 调用点上：原 blraa 被改成 bl trampoline → br 进这里，
 * 原始 VZ 返回地址保存在 x30。我们保存所有寄存器、记录日志、恢复后 br x30 回 VZ。
 */
__attribute__((naked)) void vfl_vmm_probe_asm(void) {
    __asm__ volatile(
        "sub sp, sp, #256\n\t"
        "stp x0, x1, [sp, #0]\n\t"
        "stp x2, x3, [sp, #16]\n\t"
        "stp x4, x5, [sp, #32]\n\t"
        "stp x6, x7, [sp, #48]\n\t"
        "stp x8, x9, [sp, #64]\n\t"
        "stp x10, x11, [sp, #80]\n\t"
        "stp x12, x13, [sp, #96]\n\t"
        "stp x14, x15, [sp, #112]\n\t"
        "stp x16, x17, [sp, #128]\n\t"
        "stp x19, x20, [sp, #144]\n\t"
        "stp x21, x22, [sp, #160]\n\t"
        "stp x23, x24, [sp, #176]\n\t"
        "str x30, [sp, #192]\n\t"
        "stp x25, x26, [sp, #224]\n\t"
        "mrs x14, nzcv\n\t"
        "str x14, [sp, #208]\n\t"
        "mov x0, sp\n\t"
        "bl _vfl_vmm_probe_c\n\t"
        "ldp x0, x1, [sp, #0]\n\t"
        "ldp x2, x3, [sp, #16]\n\t"
        "ldp x4, x5, [sp, #32]\n\t"
        "ldp x6, x7, [sp, #48]\n\t"
        "ldp x8, x9, [sp, #64]\n\t"
        "ldp x10, x11, [sp, #80]\n\t"
        "ldp x12, x13, [sp, #96]\n\t"
        "ldp x14, x15, [sp, #112]\n\t"
        "ldp x16, x17, [sp, #128]\n\t"
        "ldp x19, x20, [sp, #144]\n\t"
        "ldp x21, x22, [sp, #160]\n\t"
        "ldp x23, x24, [sp, #176]\n\t"
        "ldp x25, x26, [sp, #224]\n\t"
        "ldp x25, x26, [sp, #224]\n\t"
        "ldr x14, [sp, #208]\n\t"
        "msr nzcv, x14\n\t"
        "ldr x30, [sp, #192]\n\t"
        "add sp, sp, #256\n\t"
        "br x30\n\t");
}

__attribute__((used)) void vfl_vmm_probe_c(uint64_t *regs) {
    uintptr_t base = vfl_vmm_base();
    uintptr_t orig_sp = (uintptr_t)regs + 256;
    uintptr_t lr_off = regs[24] - base;
    switch (lr_off) {
        case 0x1614BC: {   // 0x1614b8: sub w16, w8, #256
            uint32_t ct = (uint32_t)regs[8];
            regs[16] = (uint32_t)(ct - 0x100);
            if (ct == 0x104 || ct == 0x105 || (ct >= 0x300 && ct < 0x400)) return;
            vlog("trace cmd type=0x%x", ct);
            return;
        }
        case 0x161A60: {   // 0x161a5c: ldr x8, [x24]（x24=regs[23]）
            uint64_t v = 0; vm_size_t out = 0;
            if (regs[23] > 0x100000000ULL)
                vm_read_overwrite(mach_task_self(), (vm_address_t)regs[23], 8, (vm_address_t)&v, &out);
            regs[8] = v;
            vlog("trace 109-enter x26=%llu", (unsigned long long)regs[29]);
            return;
        }
        case 0x163C80: {   // 0x163c7c: ldr x8, [sp, #688]
            uint64_t v = 0; vm_size_t out = 0;
            vm_read_overwrite(mach_task_self(), orig_sp + 688, 8, (vm_address_t)&v, &out);
            regs[8] = v;
            uint64_t sz = *(uint64_t *)(orig_sp + 1416);
            uint64_t dp = *(uint64_t *)(orig_sp + 1424);
            vlog("trace after-slot12 sz=%llu dp=%llx ok=%u sp688=%llu",
                 (unsigned long long)sz, (unsigned long long)dp,
                 *(uint8_t *)(orig_sp + 1524), (unsigned long long)v);
            return;
        }
        case 0x161410: {   // 0x16140c: strb wzr, [x19, #24]（x19=regs[18]）
            if (regs[18] > 0x100000000ULL) *(uint8_t *)(uintptr_t)(regs[18] + 24) = 0;
            vlog("trace handler-done ok=%u", *(uint8_t *)(orig_sp + 1444));
            return;
        }
        case 0x1611A0: {   // 0x16119c: ldr x0, [sp, #96]
            uint64_t v = 0; vm_size_t out = 0;
            vm_read_overwrite(mach_task_self(), orig_sp + 96, 8, (vm_address_t)&v, &out);
            regs[0] = v;
            vlog("trace loop-next");
            return;
        }
        default:
            return;
    }
}

/* ---- 3D 渲染器 vtable 分发（由 VMM 里的 trampoline 跳进来） ----
 * 调用点的返回地址（VMM 相对基址的偏移）用于区分是哪个 slot：
 *   10: 0x160c28  11: 0x163f78  12: 0x163c7c
 *   13: 0x163bd4  14: 0x164004  15: 0x163d6c
 */
__attribute__((noinline)) static uint64_t vfl_vgpu3d_dispatch(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3,
                                    uint64_t a4, uint64_t a5) {
    g_vfl_slot_calls++;
    g_vfl_dispatch_sp = (uintptr_t)__builtin_frame_address(0) + 16;
    vfl_save_regs(g_vfl_entry_regs);
    __asm__ volatile("mov %0, x23" : "=r"(g_vfl_entry_x23));
    __asm__ volatile("mov %0, x22" : "=r"(g_vfl_entry_x22));
    uint64_t a8;
    __asm__ volatile("mov %0, x8" : "=r"(a8));
    uintptr_t base = vfl_vmm_base();
    uintptr_t off = (uintptr_t)__builtin_return_address(0) - base;
    int slot = -1;
    switch (off) {
        case 0x160c28: slot = 10; break;
        case 0x163f78: slot = 11; break;
        case 0x163c7c: slot = 12; break;
        case 0x163bd4: slot = 13; break;
        case 0x164004: slot = 14; break;
        case 0x163d6c: slot = 15; break;
        case 0x163e10: slot = 16; break;
        case 0x1642ac: slot = 17; break;
        case 0x163ed0: slot = 6; break;
        case 0x1640dc: slot = 19; break;
        case 0x1641d8: slot = 20; break;
        case 0x1652f0: slot = 105; break;
        case 0x1629d0: slot = 109; break;
    }
    vlog("3D slot=%d off=%llx args=%llx %llx %llx %llx %llx %llx", slot,
         (unsigned long long)off, (unsigned long long)a0, (unsigned long long)a1,
         (unsigned long long)a2, (unsigned long long)a3, (unsigned long long)a4,
         (unsigned long long)a5);
    /* dump 可能是指针的参数，看清结构体布局 */
    {
        uint64_t ptrs[3] = { a1, a2, a3 };
        for (int pi = 0; pi < 3; pi++) {
            uint64_t pv = ptrs[pi];
            if (pv < 0x100000000ULL || pv > 0x800000000000ULL || (pv & 7)) continue;
            uint64_t mem[8] = {0};
            vm_size_t out = 0;
            if (vm_read_overwrite(mach_task_self(), (vm_address_t)pv, sizeof(mem),
                                  (vm_address_t)mem, &out) == KERN_SUCCESS && out == sizeof(mem)) {
                vlog("   arg%d@%llx: %016llx %016llx %016llx %016llx %016llx %016llx %016llx %016llx",
                     pi + 1, (unsigned long long)pv,
                     (unsigned long long)mem[0], (unsigned long long)mem[1],
                     (unsigned long long)mem[2], (unsigned long long)mem[3],
                     (unsigned long long)mem[4], (unsigned long long)mem[5],
                     (unsigned long long)mem[6], (unsigned long long)mem[7]);
            }
        }
    }
    switch (slot) {
        case 6: return vfl_vgr_slot6((void *)a0, (const uint32_t *)(uintptr_t)a1);
        case 10: return vfl_vgr_slot10();
        case 11: return vfl_vgr_slot11((uint32_t)a1);
        case 12: return vfl_vgr_slot12((uint32_t)a1, (uint32_t)a2, (uint8_t *)(uintptr_t)a8);
        case 13: return vfl_vgr_slot13((uint32_t)a1, (const char *)(uintptr_t)a2, (uint32_t)a3);
        case 14: return vfl_vgr_slot14((uint32_t)a1);
        case 15: return vfl_vgr_slot15((uint32_t)a1, (uint32_t)a2);
        case 16: return vfl_vgr_slot16((uint32_t)a1, (uint32_t)a2);
        case 17: return vfl_vgr_slot17((uint32_t)a1, (void *)(uintptr_t)a2);
        case 19: return vfl_vgr_slot_xfer(19, (void *)(uintptr_t)a1, (void *)(uintptr_t)a3, (void *)(uintptr_t)a4);
        case 20: return vfl_vgr_slot_xfer(20, (void *)(uintptr_t)a1, (void *)(uintptr_t)a3, (void *)(uintptr_t)a4);
        case 105: return vfl_vgr_attach_backing((void *)(uintptr_t)a0, (uint32_t)a1, (void *)(uintptr_t)a2);
        case 109: return vfl_vgr_unref((void *)(uintptr_t)a0, (uint32_t)a1);
        default: return 0;
    }
}


/* ---- 看门狗：定位 virtio 控制队列线程是否卡死 ---- */
static const char *sym_short(uintptr_t addr, char *buf, size_t n) {
    if (!addr) return "-";
    Dl_info di = {0};
    if (dladdr((void *)addr, &di) && di.dli_sname) {
        snprintf(buf, n, "%s", di.dli_sname);
        return buf;
    }
    return "?";
}

static const char *img_off(uintptr_t addr, char *buf, size_t n) {
    if (!addr) { snprintf(buf, n, "-"); return buf; }
    Dl_info di = {0};
    if (dladdr((void *)addr, &di) && di.dli_fbase) {
        const char *b = di.dli_fname ? strrchr(di.dli_fname, '/') : NULL;
        b = b ? b + 1 : (di.dli_fname ? di.dli_fname : "?");
        snprintf(buf, n, "%s+%llx", b, (unsigned long long)(addr - (uintptr_t)di.dli_fbase));
        return buf;
    }
    snprintf(buf, n, "%llx", (unsigned long long)addr);
    return buf;
}

static void vfl_dump_threads_once(int sample) {
    uintptr_t vmm_base = vfl_vmm_base();
    thread_act_array_t threads = NULL;
    mach_msg_type_number_t cnt = 0;
    if (task_threads(mach_task_self(), &threads, &cnt) != KERN_SUCCESS) return;
    for (mach_msg_type_number_t i = 0; i < cnt; i++) {
        arm_thread_state64_t st;
        mach_msg_type_number_t sc = ARM_THREAD_STATE64_COUNT;
        if (thread_get_state(threads[i], ARM_THREAD_STATE64,
                             (thread_state_t)&st, &sc) != KERN_SUCCESS) {
            mach_port_deallocate(mach_task_self(), threads[i]);
            continue;
        }
        uintptr_t sp = (uintptr_t)arm_thread_state64_get_sp(st) & 0xFFFFFFFFFFFFULL;
        uintptr_t pc = (uintptr_t)arm_thread_state64_get_pc(st) & 0xFFFFFFFFFFFFULL;
        thread_basic_info_data_t bi;
        mach_msg_type_number_t bc = THREAD_BASIC_INFO_COUNT;
        int tflags = -1;
        if (thread_info(threads[i], THREAD_BASIC_INFO, (thread_info_t)&bi, &bc) == KERN_SUCCESS)
            tflags = bi.flags;
        uintptr_t offs[10]; int noff = 0;
        uint64_t *buf = malloc(4096);
        if (buf) {
            for (int chunk = 0; chunk < 16 && noff < 10; chunk++) {
                vm_size_t out = 0;
                uintptr_t cur = sp + chunk * 4096;
                if (cur < 0x100000 || vm_read_overwrite(mach_task_self(), cur, 4096, (vm_address_t)buf, &out) != KERN_SUCCESS || out != 4096)
                    break;
                for (int j = 0; j < 512 && noff < 10; j++) {
                    uintptr_t v = buf[j] & 0xFFFFFFFFFFFFULL;
                    if (v >= vmm_base + 0x100000 && v < vmm_base + 0x1B0000)
                        offs[noff++] = v - vmm_base;
                }
            }
            free(buf);
        }
        char offstr[256]; int q = 0;
        for (int k = 0; k < noff; k++) q += snprintf(offstr + q, sizeof(offstr) - q, " %llx", (unsigned long long)offs[k]);
        char pcbuf[96];
        vlog("ts%d t%u flags=%x sp=%llx pc=%s vmm:%s", sample, i, tflags,
             (unsigned long long)sp, img_off(pc, pcbuf, 96), offstr);
        mach_port_deallocate(mach_task_self(), threads[i]);
    }
    if (threads) vm_deallocate(mach_task_self(), (vm_address_t)threads, cnt * sizeof(thread_t));
}

static void *vfl_watchdog_thread(void *unused) {
    (void)unused;
    int tick = 0;
    for (;;) {
        sleep(5);
        if (++tick % 1 == 0) {
            if (access("/var/mobile/Media/VFL/run/thread-dump", F_OK) == 0) {
                unlink("/var/mobile/Media/VFL/run/thread-dump");
                for (int s = 0; s < 3; s++) {
                    vlog("=== THREAD DUMP %d BEGIN ===", s);
                    vfl_dump_threads_once(s);
                    vlog("=== THREAD DUMP %d END ===", s);
                    usleep(500 * 1000);
                }
            }
        }
        uintptr_t base = vfl_vmm_base();
        thread_act_array_t threads = NULL;
        mach_msg_type_number_t cnt = 0;
        if (task_threads(mach_task_self(), &threads, &cnt) != KERN_SUCCESS) continue;
        char pcs[16][32]; int n = 0;
        for (mach_msg_type_number_t i = 0; i < cnt && n < 16; i++) {
            arm_thread_state64_t st;
            mach_msg_type_number_t sc = ARM_THREAD_STATE64_COUNT;
            if (thread_get_state(threads[i], ARM_THREAD_STATE64,
                                 (thread_state_t)&st, &sc) == KERN_SUCCESS) {
                uintptr_t pc = (uintptr_t)arm_thread_state64_get_pc(st);
                if (pc >= base && pc < base + 0x1B0000) {
                    /* 排除 hv_vcpus_exit / 主运行循环常见 PC，只记录疑似卡点 */
                    uintptr_t off = pc - base;
                    snprintf(pcs[n], sizeof(pcs[n]), "%llx(sp=%llx)",
                             (unsigned long long)off,
                             (unsigned long long)(uintptr_t)arm_thread_state64_get_sp(st));
                    n++;
                }
            }
            mach_port_deallocate(mach_task_self(), threads[i]);
        }
        if (threads) vm_deallocate(mach_task_self(), (vm_address_t)threads, cnt * sizeof(thread_t));
        char line[1024]; int q = 0;
        for (int i = 0; i < n; i++) q += snprintf(line + q, sizeof(line) - q, " %s", pcs[i]);
        vlog("watchdog calls=%llu vmm-pcs:%s", (unsigned long long)g_vfl_slot_calls, line);
    }
    return NULL;
}

void VFLVirtioGpu3DBind(void) {
    uintptr_t base = vfl_vmm_base();
    volatile uint64_t *slot = (volatile uint64_t *)(base + 0x1C6000);
    vlog("3D bind: base=%p slot=%p fn=%p", (void *)base, (void *)slot,
         (void *)&vfl_vgpu3d_dispatch);
    /* arm64e 上函数指针带签名（高 16 位是签名），trampoline 是裸 br，必须存去签名地址 */
    *slot = (uint64_t)(uintptr_t)ptrauth_strip((void *)&vfl_vgpu3d_dispatch, ptrauth_key_asia);
    volatile uint64_t *slot2 = (volatile uint64_t *)(base + 0x1C6008);
    *slot2 = (uint64_t)(uintptr_t)ptrauth_strip((void *)&vfl_vmm_probe_asm, ptrauth_key_asia);
    vlog("3D dispatcher bound");
    { pthread_t wt; pthread_create(&wt, NULL, vfl_watchdog_thread, NULL); pthread_detach(wt); }
}

void VFLVirtioGpu3DStart(void) {
    pthread_t tid;
    if (pthread_create(&tid, NULL, vfl_vgpu3d_thread, NULL) == 0) {
        pthread_detach(tid);
    }
}
