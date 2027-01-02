/* SPDX-License-Identifier: Apache-2.0
 * host 渲染器 → App 直显：mmap 双缓冲共享帧，零临时文件写入。
 * App 通过 seq/slot 原子读取当前缓冲，避免撕裂；分辨率变化时重建映射。
 */
#include "VFLDisplaySurface.h"

#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

static int g_fd = -1;
static uint8_t *g_map = NULL;
static size_t g_map_size = 0;
static uint32_t g_w = 0, g_h = 0, g_seq = 0;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

static void vfl_close_map(void) {
    if (g_map != NULL) { munmap(g_map, g_map_size); g_map = NULL; }
    if (g_fd >= 0) { close(g_fd); g_fd = -1; }
    g_map_size = 0;
}

/* RGBA 输入 → 目标 BGRA 像素（自上而下），行序由 bottom_up 决定 */
static void vfl_convert_rows(uint8_t *dst, const uint8_t *src,
                             uint32_t w, uint32_t h, int bottom_up) {
    size_t row_bytes = (size_t)w * 4;
    for (uint32_t y = 0; y < h; y++) {
        const uint8_t *srow = src + (size_t)(bottom_up ? (h - 1 - y) : y) * row_bytes;
        uint8_t *drow = dst + (size_t)y * row_bytes;
        for (uint32_t x = 0; x < w; x++) {
            drow[x * 4 + 0] = srow[x * 4 + 2];   /* B */
            drow[x * 4 + 1] = srow[x * 4 + 1];   /* G */
            drow[x * 4 + 2] = srow[x * 4 + 0];   /* R */
            drow[x * 4 + 3] = srow[x * 4 + 3];   /* A */
        }
    }
}

static void vfl_display_publish_impl(const void *pixels, uint32_t w, uint32_t h,
                                     int bottom_up) {
    if (pixels == NULL || w == 0 || h == 0 || w > 8192 || h > 8192) return;
    size_t frame_bytes = (size_t)w * h * 4;
    size_t need = sizeof(struct VFLDisplayHeader) + frame_bytes * VFL_DISPLAY_SLOTS;

    pthread_mutex_lock(&g_lock);
    if (g_map == NULL || g_w != w || g_h != h || g_map_size != need) {
        vfl_close_map();
        unlink(VFL_DISPLAY_SHM);
        g_fd = open(VFL_DISPLAY_SHM, O_RDWR | O_CREAT | O_TRUNC, 0666);
        if (g_fd < 0) { pthread_mutex_unlock(&g_lock); return; }
        if (ftruncate(g_fd, (off_t)need) != 0) { vfl_close_map(); pthread_mutex_unlock(&g_lock); return; }
        g_map = mmap(NULL, need, PROT_READ | PROT_WRITE, MAP_SHARED, g_fd, 0);
        if (g_map == MAP_FAILED) { g_map = NULL; vfl_close_map(); pthread_mutex_unlock(&g_lock); return; }
        g_map_size = need;
        g_w = w; g_h = h;
        struct VFLDisplayHeader *hdr = (struct VFLDisplayHeader *)g_map;
        hdr->magic = VFL_DISPLAY_MAGIC;
        hdr->w = w; hdr->h = h;
        __atomic_store_n(&hdr->seq, 0, __ATOMIC_RELEASE);
        __atomic_store_n(&hdr->slot, 0, __ATOMIC_RELEASE);
    }

    struct VFLDisplayHeader *hdr = (struct VFLDisplayHeader *)g_map;
    uint32_t cur = __atomic_load_n(&hdr->slot, __ATOMIC_ACQUIRE);
    uint32_t next = (cur + 1u) % VFL_DISPLAY_SLOTS;
    uint8_t *dst = g_map + sizeof(struct VFLDisplayHeader) + (size_t)next * frame_bytes;
    vfl_convert_rows(dst, (const uint8_t *)pixels, w, h, bottom_up);
    g_seq++;
    /* 先写完像素，再原子发布序号和槽位（release 保证 App acquire 看到完整帧） */
    __atomic_store_n(&hdr->seq, g_seq, __ATOMIC_RELEASE);
    __atomic_store_n(&hdr->slot, next, __ATOMIC_RELEASE);
    pthread_mutex_unlock(&g_lock);
}

void VFLDisplayPublish(const void *pixels, uint32_t w, uint32_t h) {
    vfl_display_publish_impl(pixels, w, h, 1);
}
void VFLDisplayPublishBGRA(const void *pixels, uint32_t w, uint32_t h) {
    vfl_display_publish_impl(pixels, w, h, 1);
}
void VFLDisplayPublishRGBA(const void *pixels, uint32_t w, uint32_t h, int bottom_up) {
    vfl_display_publish_impl(pixels, w, h, bottom_up);
}
