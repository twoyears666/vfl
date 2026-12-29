/* SPDX-License-Identifier: Apache-2.0
 * host 渲染器 → App 直显：IOSurface 发布。
 *
 * 渲染器在 VMM 进程里画完一帧后调用 VFLDisplayPublish；App 读
 * /var/mobile/Media/VFL/run/display.json 拿到 IOSurface ID，IOSurfaceLookup
 * 后直接用 Metal 显示（零拷贝，不经 guest，不依赖 X11/Wayland）。
 */
#include "VFLDisplaySurface.h"

#include <CoreFoundation/CoreFoundation.h>
#include <IOSurface/IOSurface.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

#define VFL_DISPLAY_JSON "/var/mobile/Media/VFL/run/display.json"

static IOSurfaceRef g_surface = NULL;
static uint32_t g_w = 0, g_h = 0, g_seq = 0;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

static CFNumberRef vfl_num(int value) {
    return CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &value);
}

void VFLDisplayPublish(const void *pixels, uint32_t w, uint32_t h) {
    if (pixels == NULL || w == 0 || h == 0 || w > 8192 || h > 8192) return;
    pthread_mutex_lock(&g_lock);
    if (g_surface == NULL || g_w != w || g_h != h) {
        if (g_surface != NULL) {
            CFRelease(g_surface);
            g_surface = NULL;
        }
        CFMutableDictionaryRef props = CFDictionaryCreateMutable(
            kCFAllocatorDefault, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
        CFNumberRef nw = vfl_num((int)w), nh = vfl_num((int)h);
        CFNumberRef nbpe = vfl_num(4), nfmt = vfl_num(0x42475241 /* 'BGRA' */);
        CFDictionarySetValue(props, kIOSurfaceWidth, nw);
        CFDictionarySetValue(props, kIOSurfaceHeight, nh);
        CFDictionarySetValue(props, kIOSurfaceBytesPerElement, nbpe);
        CFDictionarySetValue(props, kIOSurfacePixelFormat, nfmt);
        g_surface = IOSurfaceCreate(props);
        CFRelease(nw); CFRelease(nh); CFRelease(nbpe); CFRelease(nfmt);
        CFRelease(props);
        g_w = w; g_h = h;
    }
    if (g_surface != NULL) {
        IOSurfaceLock(g_surface, 0, NULL);
        uint8_t *dst = (uint8_t *)IOSurfaceGetBaseAddress(g_surface);
        size_t stride = IOSurfaceGetBytesPerRow(g_surface);
        const uint8_t *src = (const uint8_t *)pixels;
        for (uint32_t y = 0; y < h; y++) {
            const uint8_t *srow = src + (size_t)(h - 1 - y) * w * 4;  /* GL 自下而上 */
            uint8_t *drow = dst + (size_t)y * stride;
            for (uint32_t x = 0; x < w; x++) {
                drow[x * 4 + 0] = srow[x * 4 + 2];
                drow[x * 4 + 1] = srow[x * 4 + 1];
                drow[x * 4 + 2] = srow[x * 4 + 0];
                drow[x * 4 + 3] = srow[x * 4 + 3];
            }
        }
        IOSurfaceUnlock(g_surface, 0, NULL);
        g_seq++;
        char tmp[512];
        snprintf(tmp, sizeof(tmp), "%s.tmp", VFL_DISPLAY_JSON);
        FILE *f = fopen(tmp, "w");
        if (f != NULL) {
            fprintf(f, "{\"id\":%u,\"w\":%u,\"h\":%u,\"seq\":%u}\n",
                    (unsigned)IOSurfaceGetID(g_surface), w, h, g_seq);
            fclose(f);
            rename(tmp, VFL_DISPLAY_JSON);
        }
    }
    pthread_mutex_unlock(&g_lock);
}
