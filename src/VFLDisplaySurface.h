/* SPDX-License-Identifier: Apache-2.0
 * host 渲染器 → App 直显：双缓冲 mmap 共享帧（/var/mobile/Media/VFL/run/frame.shm）。
 */
#ifndef VFLDisplaySurface_h
#define VFLDisplaySurface_h

#include <stdint.h>

/// 共享帧头部（32 字节对齐）；像素为 BGRA8888 自上而下。
struct VFLDisplayHeader {
    uint32_t magic;   /* 'VFLF' */
    uint32_t w, h;
    uint32_t seq;     /* 递增序号（原子发布） */
    uint32_t slot;    /* 当前有效缓冲 0..2（三缓冲） */
    uint32_t reserved[3];
};
#define VFL_DISPLAY_SHM "/var/mobile/Media/VFL/run/frame.shm"
#define VFL_DISPLAY_SLOTS 3
#define VFL_DISPLAY_MAGIC 0x464c4656u  /* 'VFLF' */

/// 发布 RGBA8888 帧；bottom_up 非 0 表示输入行序自下而上。
void VFLDisplayPublishRGBA(const void *pixels, uint32_t w, uint32_t h, int bottom_up);

/* 兼容旧调用（都视为 RGBA 自下而上） */
void VFLDisplayPublish(const void *pixels, uint32_t w, uint32_t h);
void VFLDisplayPublishBGRA(const void *pixels, uint32_t w, uint32_t h);

#endif
