/* virtio-gpu DRM 兼容层：内核不 advertise DRM_CAP_ADDFB2_MODIFIERS（cap=0），
 * libdrm 的 drmModeAddFB2WithModifiers 因此恒返回 EINVAL，Xorg + zink glamor
 * 创建 scanout FB 时全部失败（failed to add fb -22），桌面模式设不上。
 *
 * 这里只拦截这一个函数：内核不支持 modifiers 时转调 drmModeAddFB2（同一
 * DRM_IOCTL_MODE_ADDFB2，不带 modifier）；内核支持时原样转发。
 * 保留 Xorg 的 zink GPU 加速，不降级到 llvmpipe。
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>

#define VFL_DRM_CAP_ADDFB2_MODIFIERS 0x10ULL
#define VFL_DRM_MODE_FB_MODIFIERS   (1u << 1)

extern int drmGetCap(int fd, uint64_t capability, uint64_t *value);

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

