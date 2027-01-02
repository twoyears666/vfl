/* SPDX-License-Identifier: Apache-2.0
 * VFL virtio-gpu virgl 桥（guest Mesa virgl → virglrenderer → ANGLE EGL → Metal）。
 *
 * 工作方式（CI 对 VMM 二进制打补丁 + 本文件在 VMM 进程内运行）：
 *  1. tools/patch-vmm-virgl.py 把 SoftwareVirtioGpuRenderer::supportsVirgl 改为返回 1，
 *     使 VIRTIO_GPU_F_VIRGL 与 guest 协商成功；
 *  2. vtable slots 10..17 与 3D 专用调用点（create_3d / xfer_3d / submit_3d）改跳 0xc5c08
 *     的 trampoline（从 __DATA 空隙 0x1C6000 读取本文件的 dispatcher 地址）；
 *  3. dispatcher 按返回地址（slot）转给 virglrenderer API，EGL 上下文/显示连接由
 *     ANGLE 的 libGLESv2（EGL_* 前缀符号，强制 Metal 后端）提供；
 *  4. attach_backing(slot 5)/unref(slot 9) 仅在调用点被改为跳 dispatcher：3D 资源走
 *     virglrenderer，2D 资源调回未打补丁的 VZ 原 vtable 方法（软件 renderer 继续负责 2D 显示）。
 */
#include "VFLVirtioGpu3D.h"
#include "VFLDisplaySurface.h"
#include "VFLGpuTrace.h" // [VFL_GPU_TRACE]

#include <dlfcn.h>
#include <errno.h>
#include <sys/uio.h>
#include <mach/mach.h>
#include <mach-o/dyld.h>
#include <pthread.h>
#include <ptrauth.h>
#include <stdarg.h>
#include <stdint.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

extern void (*vfl_hook_logf)(const char *fmt, ...);
void VFLRendererImportProbe(const char *log_path);

#define VFL_VGPU_RENDERER_OFF        0x1BE0u
#define VFL_VGPU_RENDERER_VTABLE_OFF 0x1B9358u
#define VFL_VGPU_DEVICE_VTABLE_OFF   0x1BE9A0u
#define VFL_VGPU_VPTR_DIVERSITY      0x0FA1u

static uint64_t g_vtable[16] __attribute__((aligned(16)));
static uint64_t g_object[2] __attribute__((aligned(16)));
static int g_done = 0;

static void vlog(const char *fmt, ...) {
    char body[440], line[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(body, sizeof(body), fmt, ap);
    va_end(ap);
    int n = snprintf(line, sizeof(line), "[VFL vgpu3d] %s\n", body);
    if (n <= 0) return;
    if (n > (int)sizeof(line)) n = (int)sizeof(line);
    int fd = open("/var/mobile/Media/VFL/vmmhook.log", O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        ssize_t w = write(fd, line, (size_t)n);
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
struct vfl_virgl_box { uint32_t x, y, z, w, h, d; };
typedef int (*vgr_xfer_read_fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                struct vfl_virgl_box *, uint64_t, struct iovec *, int);
typedef int (*vgr_xfer_write_fn)(uint32_t, uint32_t, int, uint32_t, uint32_t,
                                 struct vfl_virgl_box *, uint64_t, struct iovec *, unsigned int);
static vgr_xfer_read_fn p_vgr_read_iov;
static vgr_xfer_write_fn p_vgr_write_iov;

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
    p_vgr_read_iov = (vgr_xfer_read_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_transfer_read_iov");
    p_vgr_write_iov = (vgr_xfer_write_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_transfer_write_iov");
}

static void vfl_vgr_log(int level, const char *msg, void *ud) {
    (void)ud;
    vlog("virgl[%d] %s", level, msg ? msg : "(null)");
}

static void vfl_write_fence(void *cookie, uint32_t fence) { (void)cookie; (void)fence; }

/* ---- 宿主侧 zink 后端（OSMesa+zink -> MoltenVK -> Metal）----
 * 开关文件 /var/mobile/Media/VFL/run/host-zink 存在时启用：
 * virglrenderer 的 GL 回调直接走宿主 OSMesa(zink)，guest 无需任何自定义库。
 */
static int g_host_zink;
static void *g_osmesa_h;
static void *(*p_osm_create)(int, int, int, int, void *);
static void *(*p_osm_create_attr)(const int *, void *);
static int (*p_osm_make)(void *, void *, unsigned int, int, int);
static void (*p_osm_destroy)(void *);
static void *g_osm_master_ctx;
static pthread_key_t g_osm_buf_key, g_osm_cur_key;
static pthread_once_t g_osm_key_once = PTHREAD_ONCE_INIT;
static void vfl_osm_init_key(void) { pthread_key_create(&g_osm_buf_key, free); pthread_key_create(&g_osm_cur_key, NULL); }

static void *vfl_osm_create_ctx(void *share);
static void vfl_host_zink_init(void) {
    /* epoxy 的 OPENGL_LIB 指向此符号链接；必须在首次 GL 调用前切到对应后端 */
    const char *link = "/var/mobile/Media/VFL/run/current-gl.dylib";
    const char *target = "/var/jb/var/mobile/Media/VFL/gpu/angle/libGLESv2.dylib";
    g_host_zink = (access("/var/mobile/Media/VFL/run/host-zink", F_OK) == 0);
    if (g_host_zink)
        target = "/var/jb/var/mobile/Media/VFL/gpu/zink/libOSMesa.dylib";
    unlink(link);
    if (symlink(target, link) != 0)
        vlog("host-zink: symlink %s 失败: %s", link, strerror(errno));
    if (!g_host_zink) return;
    setenv("VFL_HOST_ZINK", "1", 1);
    setenv("GALLIUM_DRIVER", "zink", 1);
    setenv("MESA_GL_VERSION_OVERRIDE", "4.5", 1);
    setenv("MESA_GLSL_VERSION_OVERRIDE", "450", 1);
    /* 参考 Air ZinkConfig：MoltenVK 接口链接 + shader cache + 裁剪不稳扩展 */
    setenv("MVK_CONFIG_SHADER_INTERFACE_LINKING", "1", 1);
    setenv("MESA_SHADER_CACHE_DIR", "/var/mobile/Media/VFL/run/.mesa_shader_cache", 1);
    setenv("MESA_GLSL_CACHE_DIR", "/var/mobile/Media/VFL/run/.mesa_shader_cache", 1);
    setenv("MESA_GLSL_CACHE_MAX_SIZE", "32", 1);
    /* 注意：不能在这里禁用 GL 4.5 的 core 扩展（transform_feedback/compute/tessellation/
     * draw_indirect/multi_draw_indirect/DSA 等）。virglrenderer 的 init_features() 是按 GL
     * 版本判定 feature 的，禁掉扩展只会让 vrend 以为可用、Mesa 校验又拒绝（GL_INVALID_ENUM），
     * 例如每次 draw 都 glBindBuffer(GL_DRAW_INDIRECT_BUFFER) 报错。要么全给、要么让版本降级。 */
    setenv("MESA_EXTENSION_OVERRIDE", "+GL_ARB_shader_draw_parameters", 1);
    g_osmesa_h = dlopen("/var/jb/var/mobile/Media/VFL/gpu/zink/libOSMesa.dylib", RTLD_NOW | RTLD_GLOBAL);
    if (!g_osmesa_h) { vlog("host-zink: dlopen libOSMesa 失败: %s", dlerror()); g_host_zink = 0; return; }
    p_osm_create = (void *(*)(int,int,int,int,void *))dlsym(g_osmesa_h, "OSMesaCreateContextExt");
    p_osm_create_attr = (void *(*)(const int *, void *))dlsym(g_osmesa_h, "OSMesaCreateContextAttribs");
    p_osm_make = (int (*)(void *,void *,unsigned int,int,int))dlsym(g_osmesa_h, "OSMesaMakeCurrent");
    p_osm_destroy = (void (*)(void *))dlsym(g_osmesa_h, "OSMesaDestroyContext");
    pthread_once(&g_osm_key_once, vfl_osm_init_key);
    if (!p_osm_create_attr || !p_osm_make || !p_osm_destroy) { vlog("host-zink: 缺 OSMesa 符号"); g_host_zink = 0; return; }
    g_osm_master_ctx = vfl_osm_create_ctx(NULL);
    vlog("host-zink enabled: master=%p", g_osm_master_ctx);
}
/* OSMesa 上下文登记：销毁后其它线程的 Mesa TLS 可能仍以它为当前上下文，
 * 因此销毁延迟到没有线程以它为当前上下文时才真正执行（避免 _mesa_make_current 访问已释放上下文）。 */
#define VFL_OSM_MAX_CTX 64
static struct { void *ctx; int cur_refs; int zombie; } g_osm_ctxs[VFL_OSM_MAX_CTX];
static int g_osm_ctx_n;
static pthread_mutex_t g_osm_mu = PTHREAD_MUTEX_INITIALIZER;
static int vfl_osm_ctx_find_locked(void *c) {
    for (int i = 0; i < g_osm_ctx_n; i++) if (g_osm_ctxs[i].ctx == c) return i;
    return -1;
}
static void vfl_osm_ctx_add(void *c) {
    pthread_mutex_lock(&g_osm_mu);
    if (c && vfl_osm_ctx_find_locked(c) < 0 && g_osm_ctx_n < VFL_OSM_MAX_CTX) {
        g_osm_ctxs[g_osm_ctx_n].ctx = c;
        g_osm_ctxs[g_osm_ctx_n].cur_refs = 0;
        g_osm_ctxs[g_osm_ctx_n].zombie = 0;
        g_osm_ctx_n++;
    }
    pthread_mutex_unlock(&g_osm_mu);
}
static int vfl_osm_ctx_live(void *c) {
    pthread_mutex_lock(&g_osm_mu);
    int i = vfl_osm_ctx_find_locked(c);
    int live = i >= 0 && !g_osm_ctxs[i].zombie;
    pthread_mutex_unlock(&g_osm_mu);
    return live;
}
static void vfl_osm_ctx_ref(void *c) {
    pthread_mutex_lock(&g_osm_mu);
    int i = vfl_osm_ctx_find_locked(c);
    if (i >= 0) g_osm_ctxs[i].cur_refs++;
    pthread_mutex_unlock(&g_osm_mu);
}
/* 返回需要真正销毁的上下文（无则 NULL），由调用者在锁外 OSMesaDestroyContext */
static void *vfl_osm_ctx_unref_locked_destroy(void *c) {
    pthread_mutex_lock(&g_osm_mu);
    int i = vfl_osm_ctx_find_locked(c);
    void *dead = NULL;
    if (i >= 0) {
        if (g_osm_ctxs[i].cur_refs > 0) g_osm_ctxs[i].cur_refs--;
        if (g_osm_ctxs[i].cur_refs <= 0 && g_osm_ctxs[i].zombie) {
            dead = g_osm_ctxs[i].ctx;
            g_osm_ctxs[i] = g_osm_ctxs[g_osm_ctx_n - 1];
            g_osm_ctx_n--;
        }
    }
    pthread_mutex_unlock(&g_osm_mu);
    return dead;
}
static void vfl_osm_ctx_unref(void *c) {
    void *dead = vfl_osm_ctx_unref_locked_destroy(c);
    if (dead && p_osm_destroy) p_osm_destroy(dead);
}

static void *vfl_osm_create_ctx(void *share) {
    if (!p_osm_create_attr) return NULL;
    const int a[] = {
        0x22 /*OSMESA_FORMAT*/, 0x1908 /*OSMESA_RGBA*/,
        0x30 /*OSMESA_DEPTH_BITS*/, 32,
        0x31 /*OSMESA_STENCIL_BITS*/, 8,
        0x33 /*OSMESA_PROFILE*/, 0x35 /*OSMESA_COMPAT_PROFILE*/,
        0x36 /*OSMESA_CONTEXT_MAJOR_VERSION*/, 4,
        0x37 /*OSMESA_CONTEXT_MINOR_VERSION*/, 5,
        0
    };
    void *ctx = p_osm_create_attr(a, share ? share : g_osm_master_ctx);
    if (ctx && ctx != g_osm_master_ctx) vfl_osm_ctx_add(ctx);
    return ctx;
}
static int vfl_osm_make_current(void *ctx) {
    if (!p_osm_make) return -1;
    void *buf = pthread_getspecific(g_osm_buf_key);
    if (!buf) { buf = calloc(1, 64 * 64 * 4); if (!buf) return -1; pthread_setspecific(g_osm_buf_key, buf); }
    void *c = ctx ? ctx : g_osm_master_ctx;
    if (c && !vfl_osm_ctx_live(c)) c = g_osm_master_ctx;   /* 已销毁/待销毁的上下文回退 master */
    if (!c) return -1;
    void *prev = pthread_getspecific(g_osm_cur_key);
    int r = p_osm_make(c, buf, 0x1401 /*GL_UNSIGNED_BYTE*/, 64, 64) ? 0 : -1;
    if (r == 0 && prev != c) {
        vfl_osm_ctx_ref(c);
        pthread_setspecific(g_osm_cur_key, c);
        if (prev) vfl_osm_ctx_unref(prev);   /* 切走旧上下文，若其待销毁则此刻释放 */
    }
    return r;
}
static void vfl_osm_destroy_ctx(void *ctx) {
    if (!p_osm_destroy || !ctx || ctx == g_osm_master_ctx) return;
    pthread_mutex_lock(&g_osm_mu);
    int i = vfl_osm_ctx_find_locked(ctx);
    if (i < 0) { pthread_mutex_unlock(&g_osm_mu); return; }
    g_osm_ctxs[i].zombie = 1;
    void *dead = NULL;
    if (g_osm_ctxs[i].cur_refs <= 0) {
        dead = g_osm_ctxs[i].ctx;
        g_osm_ctxs[i] = g_osm_ctxs[g_osm_ctx_n - 1];
        g_osm_ctx_n--;
    }
    pthread_mutex_unlock(&g_osm_mu);
    if (dead) { p_osm_destroy(dead); return; }
    /* 仍有线程以它为当前上下文：本线程若正是，切走以尽快释放 */
    if (pthread_getspecific(g_osm_cur_key) == ctx) vfl_osm_make_current(NULL);
}

/* ---- 外部 EGL winsys（darwin/iOS 上 virglrenderer 的 EGL 路径需要 ENABLE_GBM，
 *      用不了；它提供 v4 回调：调用方给 EGLDisplay + GL 上下文，这里用 ANGLE。---- */
typedef void *vfl_EGLDisplay, *vfl_EGLConfig, *vfl_EGLContext, *vfl_EGLSurface;
typedef unsigned int vfl_EGLBoolean, vfl_EGLenum, vfl_EGLint;

static void *g_angle_h;
static void *vfl_angle_sym(const char *name) {
    if (g_host_zink && g_osmesa_h) return dlsym(g_osmesa_h, name);
    if (!g_angle_h) {
        g_angle_h = dlopen("/var/jb/var/mobile/Media/VFL/gpu/angle/libGLESv2.dylib", RTLD_NOW | RTLD_GLOBAL);
    }
    return g_angle_h ? dlsym(g_angle_h, name) : NULL;
}

static void *g_vfl_egl_dpy;
static void *g_vfl_egl_cfg;
static void *g_vfl_egl_master_ctx;   /* 所有 ANGLE 上下文共享同一个 share group */

static void *vfl_egl_get_display(void *cookie) {
    if (g_host_zink) { return NULL; }
    (void)cookie;
    if (g_vfl_egl_dpy) return g_vfl_egl_dpy;
    /* 和 App 里一样：强制 ANGLE 的 Metal 后端（默认走 Vulkan/MoltenVK 会崩）。 */
    setenv("ANGLE_DEFAULT_PLATFORM", "metal", 1);
    mkdir("/var/mobile/Media/VFL/shader-dump", 0755);
    setenv("ANGLE_SHADER_DUMP_PATH", "/var/mobile/Media/VFL/shader-dump", 1);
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

/* 每线程 TLS 保存一个 pbuffer surface（fallback）和 helper context，避免数量上限与上下文泄漏 */
static pthread_once_t g_surf_key_once = PTHREAD_ONCE_INIT;
static pthread_key_t g_surf_key;
static void vfl_init_surf_key(void) { pthread_key_create(&g_surf_key, NULL); }

static void *vfl_egl_pbuffer_for_thread(void *dpy) {
    pthread_once(&g_surf_key_once, vfl_init_surf_key);
    void *surf = (void *)pthread_getspecific(g_surf_key);
    if (surf) return surf;
    void *(*createPbuffer)(void *, void *, const int *) = vfl_angle_sym("EGL_CreatePbufferSurface");
    if (createPbuffer && g_vfl_egl_cfg) {
        const int attribs[] = { 0x3057, 16, 0x3056, 16, 0x3038 };
        surf = createPbuffer(dpy, g_vfl_egl_cfg, attribs);
        if (surf) pthread_setspecific(g_surf_key, surf);
    }
    return surf;
}

static void *g_last_created_egl_ctx;
static void *vfl_egl_create_context(void *cookie, int scanout_idx, void *param) {
    if (g_host_zink) {
        void *ctx = vfl_osm_create_ctx(NULL);
        g_last_created_egl_ctx = ctx;
        return ctx;
    }
    (void)cookie; (void)scanout_idx;
    struct vfl_gl_ctx_param { int version; unsigned char shared; int major_ver, minor_ver, compat_ctx; } *pp =
        (struct vfl_gl_ctx_param *)param;
    (void)pp;
    void *dpy = vfl_egl_get_display(NULL);
    if (!dpy) return NULL;
    unsigned int (*bindAPI)(unsigned int) = vfl_angle_sym("EGL_BindAPI");
    if (!bindAPI) bindAPI = vfl_angle_sym("eglBindAPI");
    if (bindAPI) bindAPI(0x30A0 /*EGL_OPENGL_ES_API*/);
    if (!g_vfl_egl_cfg) {
        unsigned int (*chooseConfig)(void *, const int *, void **, int, int *) =
            vfl_angle_sym("EGL_ChooseConfig");
        if (!chooseConfig) chooseConfig = vfl_angle_sym("eglChooseConfig");
        int n = 0;
        if (!chooseConfig) return NULL;
        const int attribs[] = {
            0x3033 /*EGL_SURFACE_TYPE*/, 0x0001 /*EGL_PBUFFER_BIT*/,
            0x3040 /*EGL_RENDERABLE_TYPE*/, 0x0040 /*EGL_OPENGL_ES3_BIT*/,
            0x3024, 8, 0x3023, 8, 0x3022, 8, 0x3021, 8, 0x3038
        };
        if (!chooseConfig(dpy, attribs, &g_vfl_egl_cfg, 1, &n) || n < 1 || !g_vfl_egl_cfg) {
            vlog("EGL: eglChooseConfig failed");
            return NULL;
        }
    }
    void *(*createContext)(void *, void *, void *, const int *) = vfl_angle_sym("EGL_CreateContext");
    if (!createContext) createContext = vfl_angle_sym("eglCreateContext");
    if (!createContext) return NULL;
    const int ctx_attribs[] = { 0x3098 /*EGL_CONTEXT_CLIENT_VERSION*/, 3, 0x3038 };
    void *share = g_vfl_egl_master_ctx ? g_vfl_egl_master_ctx : NULL;
    void *ctx = createContext(dpy, g_vfl_egl_cfg, share, ctx_attribs);
    g_last_created_egl_ctx = ctx;
    if (ctx && !g_vfl_egl_master_ctx) g_vfl_egl_master_ctx = ctx;
    static int created_n = 0;
    if (created_n < 12 || (!ctx && created_n < 40)) {
        created_n++;
        vlog("EGL createContext -> %p (share=%p)", ctx, share);
    }
    return ctx;
}

static void vfl_unbind_egl_ptr(void *eglctx);
static void vfl_unbind_ctx_egl(uint32_t id);

static void vfl_egl_destroy_context(void *cookie, void *ctx) {
    if (g_host_zink) {
        if (!ctx || ctx == g_osm_master_ctx) return;
        vfl_unbind_egl_ptr(ctx);
        vfl_osm_destroy_ctx(ctx);
        return;
    }
    (void)cookie;
    /* master_ctx 常驻不销毁，避免共享组内其它上下文全部失效 */
    if (!ctx || ctx == g_vfl_egl_master_ctx) return;
    vfl_unbind_egl_ptr(ctx);
    void (*destroyContext)(void *, void *) = vfl_angle_sym("EGL_DestroyContext");
    if (!destroyContext) destroyContext = vfl_angle_sym("eglDestroyContext");
    if (destroyContext && g_vfl_egl_dpy) destroyContext(g_vfl_egl_dpy, ctx);
}

static void vfl_gl_debug_cb(unsigned int source, unsigned int type, unsigned int id,
                             unsigned int severity, int length, const char *message,
                             const void *userParam) {
    (void)source; (void)length; (void)userParam;
    static int shown = 0;
    if (shown >= 80) return;
    __sync_add_and_fetch(&shown, 1);
    vlog("GLDBG type=0x%x id=0x%x sev=0x%x: %s", type, id, severity, message ? message : "?");
}

static int vfl_debug_ctx_once(void *ctx) {
    if (!ctx) return 0;
    static void *seen[512];
    static int nseen = 0;
    for (int i = 0; i < nseen; i++) if (seen[i] == ctx) return 0;
    if (nseen < 512) seen[nseen++] = ctx;
    return 1;
}

static void vfl_enable_gl_debug_on_current(void) {
    /* GL_DEBUG_OUTPUT_SYNCHRONOUS 会降低正常帧率，只在存在诊断开关文件时启用 */
    if (access("/var/mobile/Media/VFL/run/gl-debug", F_OK) != 0) return;
    void (*dbgCb)(void *, void *) = (void (*)(void *, void *))vfl_angle_sym("glDebugMessageCallback");
    void (*en)(unsigned int) = (void (*)(unsigned int))vfl_angle_sym("glEnable");
    if (dbgCb && en) {
        dbgCb((void *)&vfl_gl_debug_cb, NULL);
        en(0x92E0 /*GL_DEBUG_OUTPUT*/);
        en(0x8242 /*GL_DEBUG_OUTPUT_SYNCHRONOUS*/);
    }
}

static int vfl_egl_make_current(void *cookie, int scanout_idx, void *ctx) {
    if (g_host_zink) { return vfl_osm_make_current(ctx); }
    (void)cookie; (void)scanout_idx;
    void *dpy = g_vfl_egl_dpy;
    if (!dpy) return -1;
    unsigned int (*makeCurrent)(void *, void *, void *, void *) = vfl_angle_sym("EGL_MakeCurrent");
    if (!makeCurrent) makeCurrent = vfl_angle_sym("eglMakeCurrent");
    if (!makeCurrent) return -1;
    /* 优先 surfaceless（EGL_KHR_surfaceless_context 已确认支持，无 surface 跨线程冲突） */
    if (makeCurrent(dpy, NULL, NULL, ctx)) {
        if (vfl_debug_ctx_once(ctx)) vfl_enable_gl_debug_on_current();
        return 0;
    }
    void *surf = vfl_egl_pbuffer_for_thread(dpy);
    if (surf && makeCurrent(dpy, surf, surf, ctx)) {
        if (vfl_debug_ctx_once(ctx)) vfl_enable_gl_debug_on_current();
        return 0;
    }
    static int mc_fail_logged = 0;
    if (mc_fail_logged < 20) {
        mc_fail_logged++;
        int (*getError)(void) = vfl_angle_sym("EGL_GetError");
        vlog("EGL makeCurrent fail dpy=%p ctx=%p err=0x%x th=%p", dpy, ctx,
             getError ? getError() : 0, (void *)pthread_self());
    }
    return -1;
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
static pthread_once_t g_hctx_key_once = PTHREAD_ONCE_INIT;
static pthread_key_t g_hctx_key;
static void vfl_init_hctx_key(void) { pthread_key_create(&g_hctx_key, NULL); }

/* 当前线程的 GL 上下文（ANGLE 走 EGL，host-zink 走自己的 TLS） */
static void *vfl_gl_current_ctx(void) {
    if (g_host_zink) return pthread_getspecific(g_osm_cur_key);
    void *(*getCurrent)(void) = vfl_angle_sym("EGL_GetCurrentContext");
    if (!getCurrent) getCurrent = vfl_angle_sym("eglGetCurrentContext");
    return getCurrent ? getCurrent() : NULL;
}

/* 给直接调 GL 的钩子（fill_caps 等）准备当前上下文：每线程只建一次并复用，不重复泄漏 */
static void vfl_ensure_gl_current(void) {
    if (vfl_gl_current_ctx() != NULL) return;
    pthread_once(&g_hctx_key_once, vfl_init_hctx_key);
    void *ctx = (void *)pthread_getspecific(g_hctx_key);
    if (!ctx) {
        ctx = vfl_egl_create_context(NULL, 0, NULL);
        if (ctx) pthread_setspecific(g_hctx_key, ctx);
    }
    if (ctx) vfl_egl_make_current(NULL, 0, ctx);
}


/* 在 VZ 线程上调需要 GL 上下文的 vrend 接口时：临时切到 master ctx，完事恢复原上下文 */
static void *vfl_push_gl_context(void) {
    void *prev = vfl_gl_current_ctx();
    void *master = g_host_zink ? g_osm_master_ctx : g_vfl_egl_master_ctx;
    if (master && prev != master) {
        vfl_egl_make_current(NULL, 0, master);
    } else if (!prev) {
        vfl_ensure_gl_current();
    }
    return prev;
}
static void vfl_pop_gl_context(void *prev) {
    if (prev) vfl_egl_make_current(NULL, 0, prev);
}

static uintptr_t g_vfl_dispatch_sp;
static uint64_t g_vfl_slot_calls;

/* VZ slot 12（GET_CAPSET）用 x8 传入 sret 结果结构体（位于 VZ sp+1416）：
 *   out+0    u64  caps 字节数
 *   out+8    u64  caps 数据指针
 *   out+108  u8   成功标志（非 0 → VZ 填 VIRTIO_GPU_RESP_OK_CAPSET=0x1103）
 *   out+112  u64  附加字段（置 0）
 */
static uint64_t vfl_vgr_slot12(uint32_t id, uint32_t ver, uint8_t *out) {
    static void *cap_buf;
    uint32_t mv = 0, ms = 0;
    if (p_vgr_get_cap) p_vgr_get_cap(id, &mv, &ms);
    if (!cap_buf && ms) cap_buf = calloc(1, ms + 64);
    void *prev_ctx = vfl_push_gl_context();
    if (cap_buf && p_vgr_fill_caps) p_vgr_fill_caps(id, ver, cap_buf);
    vfl_pop_gl_context(prev_ctx);
    if (out) {
        *(uint64_t *)(out + 0) = ms;
        *(uint64_t *)(out + 8) = (uint64_t)(uintptr_t)cap_buf;
        out[108] = 1;
        *(uint64_t *)(out + 112) = 0;
    }
    const char *(*glstr)(unsigned int) = (const char *(*)(unsigned int))vfl_angle_sym("glGetString");
    if (glstr) vlog("fill_caps GL: renderer=%s version=%s", glstr(0x1F01), glstr(0x1F02));
    if (cap_buf && ms >= 16) {
        const uint32_t *c = cap_buf;
        vlog("fill_caps cap0=%08x cap1=%08x cap2=%08x cap3=%08x", c[0], c[1], c[2], c[3]);
    }
    vlog("fill_caps id=%u ver=%u size=%u out=%p (sp=%p diff=%ld)", id, ver, ms, out,
         (void *)g_vfl_dispatch_sp, (long)((intptr_t)out - (intptr_t)g_vfl_dispatch_sp));
    return 0;
}

/* virgl ctx_id 到对应 EGLContext 的映射（transfer 时必须切到对应上下文才能读纹理） */
static struct { uint32_t id; void *eglctx; } g_ctx_egl_map[2048];
static int g_ctx_egl_n;
static void vfl_bind_ctx_egl(uint32_t id, void *eglctx) {
    for (int i = 0; i < g_ctx_egl_n; i++) if (g_ctx_egl_map[i].id == id) { g_ctx_egl_map[i].eglctx = eglctx; return; }
    if (g_ctx_egl_n < 2048) { g_ctx_egl_map[g_ctx_egl_n].id = id; g_ctx_egl_map[g_ctx_egl_n].eglctx = eglctx; g_ctx_egl_n++; }
}
static void *vfl_find_ctx_egl(uint32_t id) {
    for (int i = 0; i < g_ctx_egl_n; i++) if (g_ctx_egl_map[i].id == id) return g_ctx_egl_map[i].eglctx;
    return NULL;
}
static void vfl_unbind_ctx_egl(uint32_t id) {
    for (int i = 0; i < g_ctx_egl_n; i++) {
        if (g_ctx_egl_map[i].id == id) {
            g_ctx_egl_map[i] = g_ctx_egl_map[g_ctx_egl_n - 1];
            g_ctx_egl_n--;
            return;
        }
    }
}
static void vfl_unbind_egl_ptr(void *eglctx) {
    for (int i = 0; i < g_ctx_egl_n; ) {
        if (g_ctx_egl_map[i].eglctx == eglctx) {
            g_ctx_egl_map[i] = g_ctx_egl_map[g_ctx_egl_n - 1];
            g_ctx_egl_n--;
        } else i++;
    }
}
static int vfl_egl_make_current(void *cookie, int scanout_idx, void *ctx);
static void *vfl_egl_get_current_ctx_id(void);
static void vfl_egl_restore_ctx_id(void *prev);
static uint32_t g_vfl_last_ctx;
#define VFL_3D_RES_BUCKETS 8192
static uint32_t g_virgl_ctx_ids[64];
static int g_virgl_ctx_n;
static int vfl_is_2d_mirror(uint32_t h);
static uint64_t vfl_vgr_slot13(uint32_t ctx, const char *name, uint32_t nlen) {
    g_last_created_egl_ctx = NULL;
    int rc = p_vgr_ctx_create ? p_vgr_ctx_create(ctx, nlen, name) : -1;
    if (rc == 0 && ctx) {
        g_vfl_last_ctx = ctx;
        vfl_bind_ctx_egl(ctx, g_last_created_egl_ctx);
        if (g_virgl_ctx_n < 64) g_virgl_ctx_ids[g_virgl_ctx_n++] = ctx;
        /* 新建的 virgl context 必须 attach 已镜像的 2D 资源，否则 glamor 引用时报 Illegal resource */
        if (p_vgr_ctx_attach) {
            for (int i = 1; i < 4096; i++)
                if (vfl_is_2d_mirror((uint32_t)i)) p_vgr_ctx_attach((int)ctx, i);
        }
    }
    vlog("ctx_create id=%u nlen=%u rc=%d", ctx, nlen, rc);
    return (uint64_t)rc;
}

static uint64_t vfl_vgr_slot14(uint32_t ctx) {
    void *prev_gl = vfl_push_gl_context();
    if (p_vgr_ctx_destroy) p_vgr_ctx_destroy(ctx);
    vfl_pop_gl_context(prev_gl);
    vfl_unbind_ctx_egl(ctx);
    for (int i = 0; i < g_virgl_ctx_n; i++)
        if (g_virgl_ctx_ids[i] == ctx) { g_virgl_ctx_ids[i] = g_virgl_ctx_ids[--g_virgl_ctx_n]; break; }
    if (g_vfl_last_ctx == ctx) g_vfl_last_ctx = 0;
    vlog("ctx_destroy id=%u", ctx);
    return 0;
}

static void vfl_res_ctx_set(uint32_t res, uint32_t ctx);
static void vfl_res_ctx_clear(uint32_t res, uint32_t ctx);
static uint64_t vfl_vgr_slot15(uint32_t ctx, uint32_t res) {
    if (p_vgr_ctx_attach) p_vgr_ctx_attach((int)ctx, (int)res);
    vfl_res_ctx_set(res, ctx);
    vlog("ctx_attach ctx=%u res=%u", ctx, res);
    return 0;
}

static uint64_t vfl_vgr_slot16(uint32_t ctx, uint32_t res) {
    if (p_vgr_ctx_detach) p_vgr_ctx_detach((int)ctx, (int)res);
    vfl_res_ctx_clear(res, ctx);
    vlog("ctx_detach ctx=%u res=%u", ctx, res);
    return 0;
}


/* 3D 传输（slot 19 = TRANSFER_TO_HOST_3D，slot 20 = TRANSFER_FROM_HOST_3D）。
 * VZ 结构体 T：+0 handle, +4 ctx_id, +8 level, +12 stride, +16 layer_stride,
 *              +20 box{x,y,z,w,h,d}（24B）, +48 offset(u64)。
 * 传 iovec=NULL 让 virglrenderer 使用 attach_iov 时挂在资源上的后备内存。 */
static void *vfl_egl_get_current_ctx_id(void) {
    if (g_host_zink) return pthread_getspecific(g_osm_cur_key);
    void *(*getCurrent)(void) = vfl_angle_sym("EGL_GetCurrentContext");
    if (!getCurrent) getCurrent = vfl_angle_sym("eglGetCurrentContext");
    return getCurrent ? getCurrent() : NULL;
}
static void vfl_egl_restore_ctx_id(void *prev) {
    if (g_host_zink) { vfl_osm_make_current(prev); return; }
    if (prev) vfl_egl_make_current(NULL, 0, prev);
    else {
        void (*mc)(void *, void *, void *, void *) = vfl_angle_sym("EGL_MakeCurrent");
        if (mc && g_vfl_egl_dpy) mc(g_vfl_egl_dpy, NULL, NULL, NULL);
    }
}
/* 切到指定 virgl ctx 的 GL 上下文；返回保存的旧 current（供完成后恢复） */
static void *vfl_push_ctx_gl(uint32_t virgl_ctx) {
    void *prev = vfl_egl_get_current_ctx_id();
    void *eglctx = virgl_ctx ? vfl_find_ctx_egl(virgl_ctx) : NULL;
    if (!eglctx && g_vfl_last_ctx) eglctx = vfl_find_ctx_egl(g_vfl_last_ctx);
    if (!eglctx) eglctx = g_host_zink ? g_osm_master_ctx : g_vfl_egl_master_ctx;
    if (eglctx && prev != eglctx) {
        if (vfl_egl_make_current(NULL, 0, eglctx) != 0) return NULL;
    }
    return prev;
}

static uint64_t vfl_vgr_slot_xfer(int slot, void *arg, void *a3, void *a4) {
    (void)a3; (void)a4;
    const uint32_t *t = (const uint32_t *)arg;
    if (!t) return 0x1203u;
    uint32_t handle = t[0], ctx_id = t[1], level = t[2], stride = t[3], layer_stride = t[4];
    struct vfl_virgl_box box;
    memcpy(&box, (const uint8_t *)t + 20, sizeof(box));
    uint64_t offset = *(const uint64_t *)((const uint8_t *)t + 48);
    void *prev_gl = vfl_push_ctx_gl(ctx_id);
    int rc = -1;
    if (slot == 19 && p_vgr_write_iov) {
        rc = p_vgr_write_iov(handle, ctx_id, level, stride, layer_stride, &box, offset, NULL, 0);
    } else if (slot == 20 && p_vgr_read_iov) {
        rc = p_vgr_read_iov(handle, ctx_id, level, stride, layer_stride, &box, offset, NULL, 0);
    }
    if (rc != 0) {
        /* 资源未 attach 到 ctx_id 时回退 transfer_pipe（ctx_id=0，使用 vrend ctx0） */
        if (g_vfl_egl_master_ctx) vfl_egl_make_current(NULL, 0, g_vfl_egl_master_ctx);
        if (slot == 19 && p_vgr_write_iov) {
            rc = p_vgr_write_iov(handle, 0, level, stride, layer_stride, &box, offset, NULL, 0);
        } else if (slot == 20 && p_vgr_read_iov) {
            rc = p_vgr_read_iov(handle, 0, level, stride, layer_stride, &box, offset, NULL, 0);
        }
    }
    vfl_egl_restore_ctx_id(prev_gl);
    static uint32_t logged, fail_logged;
    if (rc != 0 && fail_logged < 16) {
        fail_logged++;
        vlog("xfer_3d FAIL slot=%d h=%u ctx=%u lvl=%u stride=%u layer=%u box=(%u,%u,%u %ux%ux%u) off=%llu rc=%d",
             slot, handle, ctx_id, level, stride, layer_stride, box.x, box.y, box.z, box.w, box.h, box.d,
             (unsigned long long)offset, rc);
    }
    if (logged < 12) {
        logged++;
        vlog("xfer_3d slot=%d h=%u ctx=%u lvl=%u stride=%u box=%ux%ux%u off=%llu rc=%d",
             slot, handle, ctx_id, level, stride, box.w, box.h, box.d,
             (unsigned long long)offset, rc);
    }
    /* 回 OK_NODATA 避免 guest 对非关键 readback 失败陷入无限重试刷屏 */
    return 0x1100u;
}

static void vfl_publish_scanout_direct(void);

static uint64_t vfl_vgr_slot17(uint32_t ctx, void *cmd) {
    uint64_t *w = (uint64_t *)cmd;
    if (!w || !p_vgr_submit) return 0;
    uint64_t begin = w[1], end = w[2];
    if (begin < 0x100000000ULL || end <= begin || end > 0x800000000000ULL) return 0;
    uint64_t span = end - begin;
    if (span % 16 != 0 || span > 16 * 1024 * 1024) return 0;
    size_t n = (size_t)(span / 16);
    if (n == 0 || n > 65536) return 0;

    /* virtio SUBMIT_3D 的多个 iovec 段是同一个连续命令流的切片，必须拼接后一次 submit */
    size_t total = 0;
    uint64_t *ents = malloc(span);
    if (!ents) return 0;
    vm_size_t out = 0;
    if (vm_read_overwrite(mach_task_self(), (vm_address_t)begin, span,
                          (vm_address_t)ents, &out) != KERN_SUCCESS || out != span) {
        free(ents);
        return 0;
    }
    for (size_t i = 0; i < n; i++) {
        uint64_t addr = ents[2 * i];
        uint64_t len = ents[2 * i + 1];
        if (addr >= 0x100000000ULL && addr < 0x800000000000ULL && len > 0 && len < (64ULL << 20) && total < (64ULL << 20)) {
            total += (size_t)len;
        } else {
            ents[2 * i] = 0;
            ents[2 * i + 1] = 0;
        }
    }
    uint8_t *all = total ? malloc(total) : NULL;
    if (!all) { free(ents); return 0; }
    size_t off = 0;
    for (size_t i = 0; i < n; i++) {
        uint64_t addr = ents[2 * i], len = ents[2 * i + 1];
        if (!addr || !len) continue;
        if (vm_read_overwrite(mach_task_self(), (vm_address_t)addr, (vm_size_t)len,
                              (vm_address_t)(all + off), &out) != KERN_SUCCESS || out != (vm_size_t)len) {
            free(all);
            free(ents);
            return 0;
        }
        off += (size_t)len;
    }
    free(ents);
    static int submit_log_n = 0;
    if (submit_log_n < 10) {
        submit_log_n++;
        uint32_t hdr0 = 0;
        if (off >= 4) memcpy(&hdr0, all, 4);
        vlog("submit ctx=%u segs=%zu bytes=%zu ndw=%zu hdr=%08x", ctx, n, off, off / 4, hdr0);
    }
    VFLGpuTraceSubmit(ctx, all, off); // [VFL_GPU_TRACE]
    void *prev_gl = vfl_push_ctx_gl(ctx);
    if (off >= 4) p_vgr_submit(all, (int)ctx, (int)(off / 4));
    if (VFLT_ALLOW(0x6000u | (ctx & 0xffu), 200, 2000)) { // [VFL_GPU_TRACE]
        typedef unsigned int (*glerr_fn)(void);
        glerr_fn perr = (glerr_fn)vfl_angle_sym("glGetError");
        unsigned int ge = perr ? perr() : 0;
        if (ge) VFLT("SUBMIT_GL_ERROR ctx=%u glErr=0x%x bytes=%zu", ctx, ge, off);
    }
    vfl_egl_restore_ctx_id(prev_gl);
    free(all);
    /* 不依赖 guest FLUSH 的扫描输出发布（节流 ~30fps） */
    static uint64_t last_sub_pub_ms;
    struct timespec ts_sub;
    if (clock_gettime(CLOCK_MONOTONIC, &ts_sub) == 0) {
        uint64_t now = (uint64_t)ts_sub.tv_sec * 1000u + (uint64_t)ts_sub.tv_nsec / 1000000u;
        if (now - last_sub_pub_ms >= 33) {
            last_sub_pub_ms = now;
            vfl_publish_scanout_direct();
        }
    }
    return 0;
}

/* virglrenderer 侧创建的 3D 资源句柄集合（8192 桶开放寻址，原子读写支持跨线程查询） */
static uint32_t g_vfl_3d_res[VFL_3D_RES_BUCKETS];
/* 2D 资源镜像：guest 内核 fbdev 的 dumb buffer（资源 2 等）由 VZ 2D 路径创建，
 * 但 guest Xorg/glamor 会用 virgl CREATE_OBJECT 引用它。不镜像进 virglrenderer
 * 就会出现 "Illegal resource 2" → glamor 整条 submit 失败 → 屏幕冻结。 */
static uint32_t g_vfl_2d_mirror[VFL_3D_RES_BUCKETS];
static int vfl_is_2d_mirror(uint32_t h) {
    if (!h) return 0;
    uint32_t bucket = (h * 2654435761u) & (VFL_3D_RES_BUCKETS - 1);
    return __atomic_load_n(&g_vfl_2d_mirror[bucket], __ATOMIC_ACQUIRE) == h;
}
static void vfl_mark_2d_mirror(uint32_t h) {
    if (!h) return;
    uint32_t bucket = (h * 2654435761u) & (VFL_3D_RES_BUCKETS - 1);
    __atomic_store_n(&g_vfl_2d_mirror[bucket], h, __ATOMIC_RELEASE);
}
static void vfl_del_2d_mirror(uint32_t h) {
    if (!h) return;
    uint32_t bucket = (h * 2654435761u) & (VFL_3D_RES_BUCKETS - 1);
    __atomic_store_n(&g_vfl_2d_mirror[bucket], 0, __ATOMIC_RELEASE);
}
static int vfl_is_3d_res(uint32_t h) {
    if (!h) return 0;
    uint32_t idx = h & (VFL_3D_RES_BUCKETS - 1);
    for (uint32_t step = 0; step < VFL_3D_RES_BUCKETS; step++, idx = (idx + 1) & (VFL_3D_RES_BUCKETS - 1)) {
        uint32_t v = __atomic_load_n(&g_vfl_3d_res[idx], __ATOMIC_RELAXED);
        if (v == h) return 1;
        if (v == 0) return 0;
    }
    return 0;
}

#define VFL_3D_TOMBSTONE 0xffffffffu
static void vfl_mark_3d_res(uint32_t h) {
    if (!h || h == VFL_3D_TOMBSTONE) return;
    uint32_t idx = h & (VFL_3D_RES_BUCKETS - 1), first_tomb = VFL_3D_RES_BUCKETS;
    for (uint32_t step = 0; step < VFL_3D_RES_BUCKETS; step++, idx = (idx + 1) & (VFL_3D_RES_BUCKETS - 1)) {
        uint32_t v = __atomic_load_n(&g_vfl_3d_res[idx], __ATOMIC_RELAXED);
        if (v == h) return;
        if (v == VFL_3D_TOMBSTONE && first_tomb == VFL_3D_RES_BUCKETS) first_tomb = idx;
        if (v == 0) {
            __atomic_store_n(&g_vfl_3d_res[first_tomb != VFL_3D_RES_BUCKETS ? first_tomb : idx], h, __ATOMIC_RELAXED);
            return;
        }
    }
}
static void vfl_del_3d_res(uint32_t h) {
    if (!h) return;
    uint32_t idx = h & (VFL_3D_RES_BUCKETS - 1);
    for (uint32_t step = 0; step < VFL_3D_RES_BUCKETS; step++, idx = (idx + 1) & (VFL_3D_RES_BUCKETS - 1)) {
        uint32_t v = __atomic_load_n(&g_vfl_3d_res[idx], __ATOMIC_RELAXED);
        if (v == h) { __atomic_store_n(&g_vfl_3d_res[idx], VFL_3D_TOMBSTONE, __ATOMIC_RELAXED); return; }
        if (v == 0) return;
    }
}

static uint64_t vfl_call_vz_orig_slot(uint32_t idx, uint32_t div16, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4) {
    uintptr_t base = vfl_vmm_base();
    uint64_t *vt = (uint64_t *)(base + 0x1B9358);
    uint64_t fn = vt[idx];
    uintptr_t diversity = (uintptr_t)&vt[idx] | ((uintptr_t)div16 << 48);
    register uint64_t x0 __asm__("x0") = a0;
    register uint64_t x1 __asm__("x1") = a1;
    register uint64_t x2 __asm__("x2") = a2;
    register uint64_t x3 __asm__("x3") = a3;
    register uint64_t x4 __asm__("x4") = a4;
    __asm__ volatile(
        "mov x8, %[fn]\n\t"
        "mov x17, %[div]\n\t"
        "blraa x8, x17\n\t"
        : [x0] "+r"(x0), [x1] "+r"(x1), [x2] "+r"(x2), [x3] "+r"(x3), [x4] "+r"(x4)
        : [fn] "r"(fn), [div] "r"(diversity)
        : "x8", "x17", "x30", "memory");
    return x0;
}

/* 记录 3D 资源宽高/格式供 FLUSH 全幅 readback 与直显使用 */
static struct { uint32_t id, w, h, fmt; } g_res_dim[4096];
static int g_res_dim_n;
static uint32_t g_scanout_3d_res;
/* 资源 → 最近 attach 它的 virgl context。vrend 的 transfer_read 只认 attach 过该资源的
 * context，用错 context 会报 "Illegal resource"，读回失败（画面就停在旧内容）。 */
#define VFL_RES_CTX_MAX 4096
static struct { uint32_t res, ctx; } g_res_ctx[VFL_RES_CTX_MAX];
static int g_res_ctx_n;
static void vfl_res_ctx_set(uint32_t res, uint32_t ctx) {
    for (int i = 0; i < g_res_ctx_n; i++)
        if (g_res_ctx[i].res == res) { g_res_ctx[i].ctx = ctx; return; }
    if (g_res_ctx_n < VFL_RES_CTX_MAX) {
        g_res_ctx[g_res_ctx_n].res = res;
        g_res_ctx[g_res_ctx_n].ctx = ctx;
        g_res_ctx_n++;
    }
}
static void vfl_res_ctx_clear(uint32_t res, uint32_t ctx) {
    for (int i = 0; i < g_res_ctx_n; i++)
        if (g_res_ctx[i].res == res && (ctx == 0 || g_res_ctx[i].ctx == ctx)) {
            g_res_ctx[i] = g_res_ctx[g_res_ctx_n - 1];
            g_res_ctx_n--;
            return;
        }
}
static uint32_t vfl_res_ctx_get(uint32_t res) {
    for (int i = 0; i < g_res_ctx_n; i++)
        if (g_res_ctx[i].res == res) return g_res_ctx[i].ctx;
    return 0;
}
static void vfl_note_dim(uint32_t id, uint32_t w, uint32_t h, uint32_t fmt) {
    for (int i = 0; i < g_res_dim_n; i++)
        if (g_res_dim[i].id == id) { g_res_dim[i].w = w; g_res_dim[i].h = h; g_res_dim[i].fmt = fmt; return; }
    if (g_res_dim_n < 4096) {
        g_res_dim[g_res_dim_n].id = id;
        g_res_dim[g_res_dim_n].w = w;
        g_res_dim[g_res_dim_n].h = h;
        g_res_dim[g_res_dim_n].fmt = fmt;
        g_res_dim_n++;
    }
}

/* 3D 资源 attach_backing 的 iov 副本：flush 读回后从 guest 内存取像素发布直显 */
#define VFL_IOV_MAX 4096
static struct { uint32_t res; struct iovec *iov; int cnt; } g_iov_map[VFL_IOV_MAX];
static int g_iov_n;
static void vfl_iov_clear(uint32_t res) {
    for (int i = 0; i < g_iov_n; i++) {
        if (g_iov_map[i].res == res) {
            free(g_iov_map[i].iov);
            g_iov_map[i] = g_iov_map[g_iov_n - 1];
            g_iov_n--;
            return;
        }
    }
}
static void vfl_iov_set(uint32_t res, const struct iovec *iov, int cnt) {
    vfl_iov_clear(res);
    if (cnt <= 0 || !iov) return;
    if (g_iov_n >= VFL_IOV_MAX) { vfl_iov_clear(g_iov_map[0].res); }
    struct iovec *copy = calloc((size_t)cnt, sizeof(struct iovec));
    if (!copy) return;
    memcpy(copy, iov, (size_t)cnt * sizeof(struct iovec));
    g_iov_map[g_iov_n].res = res;
    g_iov_map[g_iov_n].iov = copy;
    g_iov_map[g_iov_n].cnt = cnt;
    g_iov_n++;
}
/* 从 guest 内存（iov 副本）按序拼出 need 字节 */
static int vfl_iov_copy_out(uint32_t res, uint8_t *dst, size_t need) {
    for (int i = 0; i < g_iov_n; i++) {
        if (g_iov_map[i].res != res) continue;
        size_t off = 0;
        for (int j = 0; j < g_iov_map[i].cnt && off < need; j++) {
            size_t len = g_iov_map[i].iov[j].iov_len;
            if (len > need - off) len = need - off;
            vm_size_t out = 0;
            if (vm_read_overwrite(mach_task_self(), (vm_address_t)g_iov_map[i].iov[j].iov_base,
                                  (vm_size_t)len, (vm_address_t)(dst + off), &out) != KERN_SUCCESS ||
                out != (vm_size_t)len) return 0;
            off += len;
        }
        return off == need;
    }
    return 0;
}
/* [VFL_GPU_TRACE] 从 virgl 资源的底层 GL 纹理直接读像素（FBO + glReadPixels）。
 * 输出为 RGBA8888 自下而上（GL 原生顺序）。不依赖 read_iov（那个对挂 guest RAM 的资源只拷 guest 内存）。 */
static int vfl_read_gpu_tex_rgba(uint32_t res, uint8_t *out_px, uint32_t max_bytes) { // [VFL_GPU_TRACE]
    if (!g_host_zink || !g_osm_master_ctx || !g_osmesa_h || !out_px) return -100;
    typedef int (*getinfo_fn)(int, void *);
    static getinfo_fn get_info;
    if (!get_info) get_info = (getinfo_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_resource_get_info");
    if (!get_info) return -101;
    uint32_t info[10] = {0};
    if (get_info((int)res, info) != 0) return -102;
    uint32_t tw = info[2], th = info[3], tex_id = info[6];
    if (!tex_id || !tw || !th || tw > 8192 || th > 8192) return -103;
    size_t need = (size_t)tw * th * 4;
    if (need > max_bytes) return -104;

    typedef void *(*osm_proc_fn)(const char *);
    osm_proc_fn osmp = (osm_proc_fn)dlsym(g_osmesa_h, "OSMesaGetProcAddress");
    if (!osmp) return -105;
    void *(*genFBO)(int, unsigned int *) = (void *)osmp("glGenFramebuffers");
    void (*bindFBO)(unsigned int, unsigned int) = (void *)osmp("glBindFramebuffer");
    void (*fbTex2D)(unsigned int, unsigned int, unsigned int, unsigned int, int) = (void *)osmp("glFramebufferTexture2D");
    unsigned int (*checkFB)(unsigned int) = (void *)osmp("glCheckFramebufferStatus");
    void (*readPix)(int, int, int, int, unsigned int, unsigned int, void *) = (void *)osmp("glReadPixels");
    void (*delFBO)(int, const unsigned int *) = (void *)osmp("glDeleteFramebuffers");
    unsigned int (*getErr)(void) = (void *)osmp("glGetError");
    if (!genFBO || !bindFBO || !fbTex2D || !checkFB || !readPix) return -106;

    void *prev = vfl_egl_get_current_ctx_id();
    vfl_osm_make_current(g_osm_master_ctx);
    unsigned int fbo = 0;
    genFBO(1, &fbo);
    bindFBO(0x8D40 /*GL_FRAMEBUFFER*/, fbo);
    fbTex2D(0x8D40, 0x8CE0 /*GL_COLOR_ATTACHMENT0*/, 0x0DE1 /*GL_TEXTURE_2D*/, tex_id, 0);
    unsigned int st = checkFB(0x8D40);
    int rc = -107;
    if (st == 0x8CD5 /*GL_FRAMEBUFFER_COMPLETE*/) {
        if (getErr) getErr();   /* 清旧错误 */
        readPix(0, 0, (int)tw, (int)th, 0x1908 /*GL_RGBA*/, 0x1401 /*GL_UNSIGNED_BYTE*/, out_px);
        unsigned int ge = getErr ? getErr() : 0;
        rc = ge ? -200 : 0;
    }
    bindFBO(0x8D40, 0);
    if (delFBO) delFBO(1, &fbo);
    vfl_egl_restore_ctx_id(prev);
    if (rc != 0) { VFLT("GPU_TEX_READ res=%u tex_id=%u %ux%u rc=%d fbst=0x%x", res, tex_id, tw, th, rc, st); return rc; }
    return (int)tw | ((int)th << 16);
}

static void vfl_trace_sample_candidates(void) { // [VFL_GPU_TRACE]
    if (!g_host_zink || !g_osm_master_ctx) return;
    if (!VFLT_ALLOW(0x5fffu, 40, 2500)) return;
    static uint32_t cand[16], cw[16], ch[16], nc;
    nc = 0;
    for (int i = 0; i < g_res_dim_n && nc < 12; i++) {
        if (g_res_dim[i].w >= 1000 && g_res_dim[i].h >= 700) {
            bool dup = false;
            for (uint32_t k = 0; k < nc; k++) if (cand[k] == g_res_dim[i].id) dup = true;
            if (!dup) { cand[nc] = g_res_dim[i].id; cw[nc] = g_res_dim[i].w; ch[nc] = g_res_dim[i].h; nc++; }
        }
    }
    size_t maxb = (48u << 20);
    uint8_t *tmp = malloc(maxb);
    if (!tmp) return;
    for (uint32_t k = 0; k < nc; k++) {
        uint32_t rr = cand[k];
        int r = vfl_read_gpu_tex_rgba(rr, tmp, maxb);
        if (r < 0) continue;
        uint32_t rw = (uint32_t)r & 0xffffu, rh = ((uint32_t)r >> 16) & 0xffffu;
        VFLGpuTracePixels("gputex", rr, tmp, rw, rh, 0);
        /* 额外存一份裸 RGBA 供离线核对（非扫描资源，不干扰显示） */
        char path[128];
        snprintf(path, sizeof(path), "/var/mobile/Media/VFL/run/gputex-%u.rgba", rr);
        FILE *fp = fopen(path, "wb");
        if (fp) { fwrite(tmp, 1, (size_t)rw * rh * 4, fp); fclose(fp); }
    }
    free(tmp);
}

static uint64_t vfl_vgr_flush(uint64_t self, uint32_t res, uint64_t a2, uint64_t a3) {
    if (!vfl_is_3d_res(res)) {
        uint64_t vz_rc = vfl_call_vz_orig_slot(8, 0x1c8b, self, res, a2, a3, 0);
        if (VFLT_ALLOW(0x4000u | (res & 0xffu), 200, 1000)) { // [VFL_GPU_TRACE]
            VFLT("FLUSH_2D res=%u mirror=%d a2=%llu a3=%llu VZ rc=0x%llx",
                 res, (int)vfl_is_2d_mirror(res), (unsigned long long)a2,
                 (unsigned long long)a3, (unsigned long long)vz_rc);
        }
        vfl_trace_sample_candidates(); // [VFL_GPU_TRACE]
        return vz_rc;
    }
    uint32_t w = 64, h = 64;
    for (int i = 0; i < g_res_dim_n; i++) if (g_res_dim[i].id == res) { w = g_res_dim[i].w; h = g_res_dim[i].h; break; }
    uint32_t rctx = vfl_res_ctx_get(res);
    if (!rctx) rctx = g_vfl_last_ctx;
    int rc = 0;
    if (p_vgr_read_iov && w && h) {
        struct vfl_virgl_box box = { 0, 0, 0, w, h, 1 };
        void *prev_gl = vfl_push_ctx_gl(rctx);
        rc = p_vgr_read_iov(res, rctx, 0, 0, 0, &box, 0, NULL, 0);
        if (rc != 0) {
            if (g_vfl_egl_master_ctx) vfl_egl_make_current(NULL, 0, g_vfl_egl_master_ctx);
            rc = p_vgr_read_iov(res, 0, 0, 0, 0, &box, 0, NULL, 0);
        }
        vfl_egl_restore_ctx_id(prev_gl);
        if (VFLT_ALLOW(0x3000u | (res & 0xffu), 200, 1000)) { // [VFL_GPU_TRACE]
            VFLT("FLUSH_3D res=%u %ux%u rctx=%u scanoutRes=%u read_iov rc=%d",
                 res, w, h, rctx, g_scanout_3d_res, rc);
        }
    }
    static int flog = 0;
    if ((rc != 0 || flog < 6) && flog < 20) {
        flog++;
        vlog("flush_3d res=%u %ux%u rc=%d", res, w, h, rc);
    }
    /* 当前 scanout 资源：从读回后的 guest 内存取像素，发布给 App 直显（virgl 3D 画面） */
    static uint64_t last_pub_ms;
    uint64_t now_ms = 0;
    struct timespec ts_now;
    if (clock_gettime(CLOCK_MONOTONIC, &ts_now) == 0)
        now_ms = (uint64_t)ts_now.tv_sec * 1000u + (uint64_t)ts_now.tv_nsec / 1000000u;
    if (res == g_scanout_3d_res && w && h && (uint64_t)w * h * 4 <= (64ULL << 20) &&
        now_ms - last_pub_ms >= 33) {
        last_pub_ms = now_ms;
        uint32_t fmt = 0;
        for (int i = 0; i < g_res_dim_n; i++) if (g_res_dim[i].id == res) { fmt = g_res_dim[i].fmt; break; }
        uint8_t *px = malloc((size_t)w * h * 4);
        if (px) {
            int have = vfl_iov_copy_out(res, px, (size_t)w * h * 4);
            if (!have && p_vgr_read_iov) {
                /* iov 副本缺失时回退：直接 read_iov 到自己的缓冲 */
                struct vfl_virgl_box b2 = { 0, 0, 0, w, h, 1 };
                struct iovec iv = { px, (size_t)w * h * 4 };
                void *p2 = vfl_push_ctx_gl(rctx);
                int rc2 = p_vgr_read_iov(res, rctx, 0, 0, 0, &b2, 0, &iv, 1);
                if (rc2 != 0) rc2 = p_vgr_read_iov(res, 0, 0, 0, 0, &b2, 0, &iv, 1);
                vfl_egl_restore_ctx_id(p2);
                have = (rc2 == 0);
            }
            if (have) {
                if (fmt == 67 /*R8G8B8A8_UNORM*/) VFLDisplayPublish(px, w, h);
                else VFLDisplayPublishBGRA(px, w, h);
            }
            free(px);
        }
    }
    /* FLUSH 总是回 OK_NODATA，避免 VZ/内核反复报 0x1203 触发 modesetting 锁死 */
    return 0x1100u;
}

/* 读回当前 scanout 3D 资源并发布给 App。不依赖 guest 的 RESOURCE_FLUSH：
 * guest 内核只在原子提交带 damage 时才发 FLUSH，很多情况下（glamor 静态屏/无 damage）
 * 画面明明变了却永远不 flush。这里直接 read_iov 到自己的缓冲再发布。 */
static void vfl_publish_scanout_direct(void) {
    uint32_t res = g_scanout_3d_res;
    if (!res) return;
    uint32_t w = 0, h = 0, fmt = 0;
    for (int i = 0; i < g_res_dim_n; i++)
        if (g_res_dim[i].id == res) { w = g_res_dim[i].w; h = g_res_dim[i].h; fmt = g_res_dim[i].fmt; break; }
    (void)fmt;
    if (!w || !h || (uint64_t)w * h * 4 > (64ULL << 20)) return;
    uint8_t *px = malloc((size_t)w * h * 4);
    if (!px) return;
    /* 直接从 GPU 纹理读（RGBA 自下而上），不走 read_iov（read_iov 对挂 guest RAM 的资源只拷 guest 内存） */
    int r = vfl_read_gpu_tex_rgba(res, px, (uint32_t)(w * h * 4));
    if (r >= 0) {
        uint32_t tw = (uint32_t)r & 0xffffu, th = ((uint32_t)r >> 16) & 0xffffu;
        VFLDisplayPublish(px, tw, th);
        if (VFLT_ALLOW(0x5000u | (res & 0xffu), 200, 1000)) { // [VFL_GPU_TRACE]
            VFLGpuTracePixels("publish_gpu_tex", res, px, tw, th, 0);
        }
    }
    free(px);
}

static uint64_t vfl_vgr_set_scanout(uint64_t self, uint64_t scanout_id, uint64_t res_id, uint64_t a3, uint64_t a4) {
    static int so_log = 0;
    if (vfl_is_3d_res((uint32_t)res_id)) {
        g_scanout_3d_res = (uint32_t)res_id;
        if (so_log < 6) {
            so_log++;
            vlog("set_scanout 3D res=%llu scanout=%llu -> keep VZ 2D scanout, return OK", (unsigned long long)res_id, (unsigned long long)scanout_id);
        }
        VFLT("SET_SCANOUT 3D res=%llu scanout=%llu a3=%llu a4=%llu -> 0x1100 (VZ未切)", // [VFL_GPU_TRACE]
             (unsigned long long)res_id, (unsigned long long)scanout_id,
             (unsigned long long)a3, (unsigned long long)a4);
        return 0x1100u;
    }
    uint64_t vz_rc = vfl_call_vz_orig_slot(18, 0x7303u, self, scanout_id, res_id, a3, a4);
    VFLT("SET_SCANOUT 2D res=%llu scanout=%llu mirror=%d a3=%llu a4=%llu -> VZ rc=0x%llx", // [VFL_GPU_TRACE]
         (unsigned long long)res_id, (unsigned long long)scanout_id,
         (int)vfl_is_2d_mirror((uint32_t)res_id),
         (unsigned long long)a3, (unsigned long long)a4, (unsigned long long)vz_rc);
    return vz_rc;
}

static uint64_t vfl_vgr_attach_backing(void *self, uint32_t res, void *vec_ptr) {
    if (!vfl_is_3d_res(res)) {
        uint64_t rc = vfl_call_vz_orig_slot(5, 0x8796, (uint64_t)(uintptr_t)self, res, (uint64_t)(uintptr_t)vec_ptr, 0, 0);
        if (!vfl_is_2d_mirror(res)) return rc;
        /* 镜像资源：virglrenderer 也需要这份 iov 才能把 2D 缓冲当 GL 纹理用 */
        struct iovec *begin = vec_ptr ? *(struct iovec **)vec_ptr : NULL;
        struct iovec *end = (vec_ptr && (uintptr_t)vec_ptr < 0x800000000000ULL) ?
                            *(struct iovec **)((uint8_t *)vec_ptr + 8) : NULL;
        int cnt = (begin && end && end > begin) ? (int)((uintptr_t)end - (uintptr_t)begin) / (int)sizeof(struct iovec) : 0;
        if (p_vgr_res_attach_iov && begin && cnt > 0) {
            struct iovec *copy = calloc((size_t)cnt, sizeof(struct iovec));
            if (copy) {
                memcpy(copy, begin, (size_t)cnt * sizeof(struct iovec));
                typedef void (*detach_fn)(int, struct iovec **, int *);
                detach_fn det = (detach_fn)dlsym(RTLD_DEFAULT, "virgl_renderer_resource_detach_iov");
                if (det) det((int)res, NULL, NULL);
                if (p_vgr_res_attach_iov((int)res, copy, cnt) == 0) {
                    vfl_iov_set(res, copy, cnt);
                    vlog("2D mirror attach_iov res=%u n=%d", res, cnt);
                } else free(copy);
            }
        }
        return rc;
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
    vfl_iov_set(res, copy, cnt);   /* 自己留一份副本：flush 时从 guest 内存取像素 */
    return 0x1100u;   /* VIRTIO_GPU_RESP_OK_NODATA */
}

static uint64_t vfl_vgr_unref(void *self, uint32_t res) {
    if (!vfl_is_3d_res(res)) {
        uint64_t rc = vfl_call_vz_orig_slot(9, 0xC362, (uint64_t)(uintptr_t)self, res, 0, 0, 0);
        if (vfl_is_2d_mirror(res)) {
            vfl_del_2d_mirror(res);
            vfl_iov_clear(res);
            if (p_vgr_res_unref) {
                void *p = vfl_push_gl_context();
                p_vgr_res_unref((int)res);
                vfl_pop_gl_context(p);
            }
            vlog("2D mirror unref res=%u", res);
        }
        return rc;
    }
    vfl_del_3d_res(res);
    vfl_iov_clear(res);
    if (res == g_scanout_3d_res) g_scanout_3d_res = 0;
    if (p_vgr_res_unref) {
        void *prev_gl = vfl_push_gl_context();
        p_vgr_res_unref((int)res);
        vfl_pop_gl_context(prev_gl);
        vlog("unref 3D res=%u", res);
        return 0x1100u;
    }
    return 0x1203u;
}

static uint64_t vfl_vgr_slot6(void *self, const uint32_t *a) {
    /* VZ 的 struct：handle, target, format, bind, width, height, depth, array_size,
     * last_level, nr_samples, flags（= virgl_renderer_resource_create_args） */
    (void)self;
    uint32_t args[11] = { a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10] };
    void *prev_ctx = vfl_push_gl_context();
    int rc = p_vgr_res_create ? p_vgr_res_create(args, NULL, 0) : -1;
    vfl_pop_gl_context(prev_ctx);
    vlog("res_create3d h=%u target=%u fmt=%u bind=%u %ux%ux%u arr=%u lvl=%u ns=%u flags=%u rc=%d",
         args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8], args[9],
         args[10], rc);
    if (rc == 0) { vfl_mark_3d_res(args[0]); vfl_note_dim(args[0], args[4], args[5], args[2]); }
    return (uint64_t)(int64_t)rc;
}

/* VZ 的 2D RESOURCE_CREATE_2D（调用点 0x162924，返回地址 0x162928）：
 * 参数结构与 virgl_renderer_resource_create_args 相同（handle, target, format, bind,
 * width, height, depth, array_size, last_level, nr_samples, flags）。
 * 先让 VZ 原 slot 6 建自己的 2D 资源（VZ 2D 扫描输出仍需要），再镜像进 virglrenderer，
 * 并把资源 attach 到所有已存在的 virgl context，供 guest glamor 引用。 */
__attribute__((used)) static void vfl_mirror_2d_after(uint64_t self, const uint32_t *a, uint64_t vz_rc) {
    (void)self;
    uint32_t args[11];
    if (a) memcpy(args, a, sizeof(args));
    if (p_vgr_res_create && a && args[0]) {
        void *p = vfl_push_gl_context();
        int rc = p_vgr_res_create(args, NULL, 0);
        vfl_pop_gl_context(p);
        VFLT("2D_CREATE h=%u fmt=%u %ux%u virgl_rc=%d vz_rc=0x%llx", // [VFL_GPU_TRACE]
             args[0], args[2], args[4], args[5], rc, (unsigned long long)vz_rc);
        if (rc == 0) {
            vfl_mark_2d_mirror(args[0]);
            vfl_note_dim(args[0], args[4], args[5], args[2]);
            if (p_vgr_ctx_attach) {
                for (int i = 0; i < g_virgl_ctx_n; i++)
                    p_vgr_ctx_attach((int)g_virgl_ctx_ids[i], (int)args[0]);
            }
            vlog("2D mirror res_create h=%u fmt=%u %ux%u virgl=0 vzrc=%llu",
                 args[0], args[2], args[4], args[5], (unsigned long long)vz_rc);
        } else {
            vlog("2D mirror res_create h=%u FAILED rc=%d", args[0], rc);
        }
    }
}

/* 2D RESOURCE_CREATE_2D 专用裸汇编桩：VZ 原 slot 6 是 pacibsp 函数，
 * 从普通 C 函数（SP 多样性不同）调用会 PAC 失败。这里保持 VZ 的原始 SP
 * 和签名上下文，先 blraa 调 VZ 原 slot 6，再调用 C 镜像函数。 */
__attribute__((naked, used)) static uint64_t vfl_2d_create_stub(uint64_t renderer, uint64_t args) {
    __asm__ volatile(
        "pacibsp\n\t"
        "mov x20, x19\n\t"
        "mov x21, x30\n\t"
        "mov x22, x0\n\t"
        "mov x23, x1\n\t"
        "adrp x17, _g_vfl_vmm_base_addr@PAGE\n\t"
        "ldr x17, [x17, _g_vfl_vmm_base_addr@PAGEOFF]\n\t"
        "movz x9, #0x9358\n\t"
        "movk x9, #0x1b, lsl #16\n\t"
        "add x17, x17, x9\n\t"
        "add x9, x17, #0x30\n\t"
        "ldr x8, [x9]\n\t"
        "mov x0, x22\n\t"
        "mov x1, x23\n\t"
        "mov x17, x9\n\t"
        "movk x17, #57866, lsl #48\n\t"
        "blraa x8, x17\n\t"
        "mov x24, x0\n\t"
        "mov x0, x22\n\t"
        "mov x1, x23\n\t"
        "mov x2, x24\n\t"
        "bl _vfl_mirror_2d_after\n\t"
        "mov x0, x24\n\t"
        "mov x19, x20\n\t"
        "mov x30, x21\n\t"
        "retab\n\t");
}

/* ---- 3D 渲染器 vtable 分发（由 VMM 里的 trampoline 跳进来） ----
 * 调用点的返回地址（VMM 相对基址的偏移）用于区分是哪个 slot：
 *   10: 0x160c28  11: 0x163f78  12: 0x163c7c
 *   13: 0x163bd4  14: 0x164004  15: 0x163d6c
 */
__attribute__((used)) uintptr_t g_vfl_entry_x8;
__attribute__((used)) uintptr_t g_vfl_vmm_base_addr;
/* 裸汇编入口：必须在任何 C 序言之前捕获 sret 的 x8，再尾跳 C dispatcher（b 不改 LR，原样 retab 回 VZ） */
__attribute__((naked)) static void vfl_vgpu3d_entry(void) {
    __asm__ volatile(
        "adrp x16, _g_vfl_entry_x8@PAGE\n\t"
        "str x8, [x16, _g_vfl_entry_x8@PAGEOFF]\n\t"
        "adrp x17, _g_vfl_vmm_base_addr@PAGE\n\t"
        "ldr x17, [x17, _g_vfl_vmm_base_addr@PAGEOFF]\n\t"
        "movz x9, #0x2928\n\t"
        "movk x9, #0x16, lsl #16\n\t"
        "add x17, x17, x9\n\t"
        "ubfx x9, x30, #0, #48\n\t"
        "cmp x9, x17\n\t"
        "b.eq 1f\n\t"
        "b _vfl_vgpu3d_dispatch\n\t"
        "1: b _vfl_2d_create_stub\n\t");
}

__attribute__((noinline, used)) uint64_t vfl_vgpu3d_dispatch(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3,
                                    uint64_t a4, uint64_t a5) {
    g_vfl_slot_calls++;
    g_vfl_dispatch_sp = (uintptr_t)__builtin_frame_address(0) + 16;
    uint64_t a8 = g_vfl_entry_x8;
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
        case 0x162b6c: slot = 8; break;
        case 0x162a84: slot = 108; break;
    }
    int high_freq = (slot == 17 || slot == 19 || slot == 20);
    static int hf_logged[3];
    int hf_idx = (slot == 17) ? 0 : (slot == 19 ? 1 : 2);
    if (!high_freq || hf_logged[hf_idx] < 5) {
        if (high_freq) hf_logged[hf_idx]++;
        vlog("3D slot=%d off=%llx args=%llx %llx %llx %llx %llx %llx", slot,
             (unsigned long long)off, (unsigned long long)a0, (unsigned long long)a1,
             (unsigned long long)a2, (unsigned long long)a3, (unsigned long long)a4,
             (unsigned long long)a5);
    }
    /* dump 可能是指针的参数（跳过高频 3D submit/transfer） */
    if (!high_freq) {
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
        case 19:
        case 20: {
            uint32_t h = 0;
            if (a1 > 0x10000ULL) memcpy(&h, (const void *)(uintptr_t)a1, 4);
            if (!vfl_is_3d_res(h)) {
                /* 非 virgl 3D 资源交给 VZ 软件渲染器原槽 19/20 处理 */
                return vfl_call_vz_orig_slot(slot, slot == 19 ? 0xfa1u : 0x4e3eu, a0, a1, 0, 0, 0);
            }
            return vfl_vgr_slot_xfer(slot, (void *)(uintptr_t)a1, (void *)(uintptr_t)a3, (void *)(uintptr_t)a4);
        }
        case 105: return vfl_vgr_attach_backing((void *)(uintptr_t)a0, (uint32_t)a1, (void *)(uintptr_t)a2);
        case 109: return vfl_vgr_unref((void *)(uintptr_t)a0, (uint32_t)a1);
        case 8: return vfl_vgr_flush(a0, (uint32_t)a1, a2, a3);
        case 108: return vfl_vgr_set_scanout(a0, a1, a2, a3, a4);
        default: return 0;
    }
}


/* ---- 看门狗：定位 virtio 控制队列线程是否卡死 ---- */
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
    uintptr_t dyl_base = 0;
    Dl_info ddi = {0};
    if (dladdr((void *)&vfl_dump_threads_once, &ddi)) dyl_base = (uintptr_t)ddi.dli_fbase;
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
        pthread_t pt = pthread_from_mach_thread_np(threads[i]);
        char tname[64] = "?";
        if (pt) pthread_getname_np(pt, tname, sizeof(tname));
        uintptr_t stacktop = sp;
        if (pt) {
            void *sa = pthread_get_stackaddr_np(pt);
            if ((uintptr_t)sa > sp) stacktop = (uintptr_t)sa;
        }
        uintptr_t offs[16]; int noff = 0;
        uint64_t *buf = malloc(8192);
        if (buf && sp > 0x100000) {
            for (uintptr_t cur = sp; cur < stacktop && noff < 16; cur += 8192) {
                size_t sz = (stacktop - cur > 8192) ? 8192 : (size_t)(stacktop - cur);
                vm_size_t out = 0;
                if (vm_read_overwrite(mach_task_self(), cur, sz, (vm_address_t)buf, &out) != KERN_SUCCESS || out != sz) break;
                for (size_t j = 0; j < sz / 8 && noff < 16; j++) {
                    uintptr_t v = buf[j] & 0xFFFFFFFFFFFFULL;
                    if ((v >= vmm_base && v < vmm_base + 0x1B0000) || (dyl_base && v >= dyl_base && v < dyl_base + 0x200000))
                        offs[noff++] = (v >= vmm_base && v < vmm_base + 0x1B0000) ? (v - vmm_base) : (0x1000000 + (v - dyl_base));
                }
            }
        }
        if (buf) free(buf);
        char offstr[320]; int q = 0;
        for (int k = 0; k < noff; k++) q += snprintf(offstr + q, sizeof(offstr) - q, " %s%llx", offs[k] >= 0x1000000 ? "D+" : "", (unsigned long long)(offs[k] >= 0x1000000 ? offs[k] - 0x1000000 : offs[k]));
        char pcbuf[96];
        vlog("ts%d t%u n=%s pc=%s vmm:%s", sample, i, tname, img_off(pc, pcbuf, 96), offstr);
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
        (void)line; (void)q;
    }
    return NULL;
}

void VFLVirtioGpu3DBind(void) {
    uintptr_t base = vfl_vmm_base();
    g_vfl_vmm_base_addr = base;
    volatile uint64_t *slot = (volatile uint64_t *)(base + 0x1C6000);
    vlog("3D bind: base=%p slot=%p fn=%p", (void *)base, (void *)slot,
         (void *)&vfl_vgpu3d_entry);
    /* arm64e 上函数指针带签名（高 16 位是签名），trampoline 是裸 br，必须存去签名地址 */
    *slot = (uint64_t)(uintptr_t)ptrauth_strip((void *)&vfl_vgpu3d_entry, ptrauth_key_asia);
    vlog("3D dispatcher bound");
    VFLRendererImportProbe("/var/mobile/Media/VFL/vmmhook.log");
    vfl_host_zink_init();
    { pthread_t wt; pthread_create(&wt, NULL, vfl_watchdog_thread, NULL); pthread_detach(wt); }
}

void VFLVirtioGpu3DStart(void) {
    pthread_t tid;
    if (pthread_create(&tid, NULL, vfl_vgpu3d_thread, NULL) == 0) {
        pthread_detach(tid);
    }
}
