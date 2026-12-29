/* virtio-gpu DRM / GBM 兼容层（跨发行版，仅依赖 libdrm / libgbm 公开 ABI）。
 *
 * 背景：guest 的 virtio-gpu DRM 不支持 DRM_CAP_ADDFB2_MODIFIERS（cap=0），
 * 且 Mesa zink DRI 路径不提供 KMS GEM handle（drm_fd=-1，gbm_bo_get_handle
 * 返回 -1）。Xorg + zink glamor 创建 scanout FB 时全部失败（failed to add fb -22），
 * 桌面模式设不上。
 *
 * 本兼容层用 LD_PRELOAD 补齐三处，不改任何系统 Mesa / libdrm / libgbm 二进制，
 * 因此跨发行版、跨 Mesa 版本通用，也兼容后续 MobileGL 切换：
 *   1. drmModeAddFB2WithModifiers → cap=0 时转调 drmModeAddFB2；
 *   2. drmPrimeFDToHandle：fd<0（zink 的 drm_fd=-1）时替成 /dev/dri/card0；
 *   3. gbm_bo_get_handle[_for_plane]：返回 -1 时用 gbm_bo_get_fd 取
 *      guest ICD 导出的 dumb prime fd，再 drmPrimeFDToHandle 转成合法 GEM handle。
 * 全程保留 Xorg 的 zink GPU 加速，不降级到 llvmpipe。
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>

#define VFL_DRM_CAP_ADDFB2_MODIFIERS 0x10ULL
#define VFL_DRM_MODE_FB_MODIFIERS   (1u << 1)

extern int drmGetCap(int fd, uint64_t capability, uint64_t *value);

struct gbm_bo;
typedef union { void *ptr; int32_t s32; uint64_t u64; } vfl_gbm_bo_handle;

/* 缓存 /dev/dri/card0，供 zink drm_fd=-1 时替换 */
static int vfl_card0_fd(void) {
    static int fd = -1;
    if (fd < 0) fd = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
    return fd;
}

int drmModeAddFB2WithModifiers(int fd, uint32_t w, uint32_t h, uint32_t fmt,
                               const uint32_t handles[4],
                               const uint32_t pitches[4],
                               const uint32_t offsets[4],
                               const uint64_t modifiers[4],
                               uint32_t *fb, uint32_t flags) {
    typedef int (*fn_wm)(int, uint32_t, uint32_t, uint32_t,
                         const uint32_t[4], const uint32_t[4],
                         const uint32_t[4], const uint64_t[4],
                         uint32_t *, uint32_t);
    typedef int (*fn_fb2)(int, uint32_t, uint32_t, uint32_t,
                          const uint32_t[4], const uint32_t[4],
                          const uint32_t[4], uint32_t *, uint32_t);
    static fn_wm real_wm = NULL;
    static fn_fb2 real_fb2 = NULL;
    static int cap_checked = 0;
    static int cap_supported = 0;

    if (!real_wm) real_wm = (fn_wm)dlsym(RTLD_NEXT, "drmModeAddFB2WithModifiers");
    if (!real_fb2) real_fb2 = (fn_fb2)dlsym(RTLD_NEXT, "drmModeAddFB2");
    if (!cap_checked) {
        uint64_t cap = 0;
        cap_supported = (drmGetCap(fd, VFL_DRM_CAP_ADDFB2_MODIFIERS, &cap) == 0 && cap != 0);
        cap_checked = 1;
    }
    if (!cap_supported && real_fb2) {
        return real_fb2(fd, w, h, fmt, handles, pitches, offsets,
                        fb, flags & ~VFL_DRM_MODE_FB_MODIFIERS);
    }
    if (real_wm) {
        return real_wm(fd, w, h, fmt, handles, pitches, offsets, modifiers, fb, flags);
    }
    return -1;
}

int drmPrimeFDToHandle(int fd, int prime_fd, uint32_t *handle) {
    typedef int (*fn_prime)(int, int, uint32_t *);
    static fn_prime real = NULL;
    if (!real) real = (fn_prime)dlsym(RTLD_NEXT, "drmPrimeFDToHandle");
    if (!real) return -1;
    if (fd < 0) fd = vfl_card0_fd();
    return real(fd, prime_fd, handle);
}

/* 公共实现：GBM handle 无效时，从 prime fd 转出 GEM handle */
static vfl_gbm_bo_handle vfl_gbm_handle_fixup(struct gbm_bo *bo,
                                              vfl_gbm_bo_handle h,
                                              int plane) {
    if (h.s32 >= 0 || !bo) return h;
    typedef int (*fn_get_fd)(struct gbm_bo *);
    static fn_get_fd real_get_fd = NULL;
    if (!real_get_fd) real_get_fd = (fn_get_fd)dlsym(RTLD_NEXT, "gbm_bo_get_fd");
    int fd = real_get_fd ? real_get_fd(bo) : -1;
    if (fd < 0) return h;
    uint32_t gem = 0;
    int card = vfl_card0_fd();
    if (card >= 0 && drmPrimeFDToHandle(card, fd, &gem) == 0) {
        close(fd);
        vfl_gbm_bo_handle out;
        out.u64 = 0;
        out.s32 = (int32_t)gem;
        (void)plane;
        return out;
    }
    close(fd);
    return h;
}

vfl_gbm_bo_handle gbm_bo_get_handle(struct gbm_bo *bo) {
    typedef vfl_gbm_bo_handle (*fn_handle)(struct gbm_bo *);
    static fn_handle real = NULL;
    if (!real) real = (fn_handle)dlsym(RTLD_NEXT, "gbm_bo_get_handle");
    if (!real) { vfl_gbm_bo_handle z = {0}; z.s32 = -1; return z; }
    return vfl_gbm_handle_fixup(bo, real(bo), 0);
}

vfl_gbm_bo_handle gbm_bo_get_handle_for_plane(struct gbm_bo *bo, int plane) {
    typedef vfl_gbm_bo_handle (*fn_hp)(struct gbm_bo *, int);
    static fn_hp real = NULL;
    if (!real) real = (fn_hp)dlsym(RTLD_NEXT, "gbm_bo_get_handle_for_plane");
    if (!real) { vfl_gbm_bo_handle z = {0}; z.s32 = -1; return z; }
    return vfl_gbm_handle_fixup(bo, real(bo, plane), plane);
}
