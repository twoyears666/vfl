/* SPDX-License-Identifier: Apache-2.0
 * host 渲染器 → App 直显：IOSurface 发布。
 *
 * 渲染器在 VMM 进程里画完一帧后调用 VFLDisplayPublish；App 读
 * /var/mobile/Media/VFL/run/display.json 拿到 IOSurface ID，IOSurfaceLookup
 * 后直接用 Metal 显示（零拷贝，不经 guest，不依赖 X11/Wayland）。
 */
#include "VFLDisplaySurface.h"

#include <CoreFoundation/CoreFoundation.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

/* iOS SDK 不带 IOSurface 头文件，这里手写需要的 C 接口（IOSurface.framework 导出）。 */
typedef struct __IOSurface *IOSurfaceRef;
extern IOSurfaceRef IOSurfaceCreate(CFDictionaryRef properties);
extern int IOSurfaceLock(IOSurfaceRef buffer, uint32_t options, uint32_t *seed);
extern int IOSurfaceUnlock(IOSurfaceRef buffer, uint32_t options, uint32_t *seed);
extern void *IOSurfaceGetBaseAddress(IOSurfaceRef buffer);
extern size_t IOSurfaceGetBytesPerRow(IOSurfaceRef buffer);
extern uint32_t IOSurfaceGetID(IOSurfaceRef buffer);
extern const CFStringRef kIOSurfaceWidth;
extern const CFStringRef kIOSurfaceHeight;
extern const CFStringRef kIOSurfaceBytesPerElement;
extern const CFStringRef kIOSurfacePixelFormat;

#define VFL_DISPLAY_JSON "/var/mobile/Media/VFL/run/display.json"
#define VFL_FRAME_PATH "/var/mobile/Media/VFL/run/frame.rgba"

/* 跨进程文件帧通道：12 字节头 [w u32][h u32][seq u32] + BGRA 像素（自上而下）。
 * App 的 VFLFrameImageView 读它显示（IOSurface 的 ID 在 iOS 上是每进程命名空间，跨进程查不到）。 */
static void vfl_write_frame_file(const void *pixels, uint32_t w, uint32_t h, int swap_rb, int bottom_up, uint32_t seq) {
    const char *tmp = VFL_FRAME_PATH ".tmp";
    FILE *f = fopen(tmp, "wb");
    if (f == NULL) return;
    uint8_t hdr[12];
    hdr[0] = (uint8_t)w; hdr[1] = (uint8_t)(w >> 8); hdr[2] = (uint8_t)(w >> 16); hdr[3] = (uint8_t)(w >> 24);
    hdr[4] = (uint8_t)h; hdr[5] = (uint8_t)(h >> 8); hdr[6] = (uint8_t)(h >> 16); hdr[7] = (uint8_t)(h >> 24);
    hdr[8] = (uint8_t)seq; hdr[9] = (uint8_t)(seq >> 8); hdr[10] = (uint8_t)(seq >> 16); hdr[11] = (uint8_t)(seq >> 24);
    uint8_t *out = malloc((size_t)w * h * 4);
    if (out != NULL) {
        for (uint32_t y = 0; y < h; y++) {
            const uint8_t *srow = (const uint8_t *)pixels + (size_t)(bottom_up ? (h - 1 - y) : y) * w * 4;
            uint8_t *drow = out + (size_t)y * w * 4;
            for (uint32_t x = 0; x < w; x++) {
                drow[x * 4 + 0] = srow[x * 4 + (swap_rb ? 2 : 0)];
                drow[x * 4 + 1] = srow[x * 4 + 1];
                drow[x * 4 + 2] = srow[x * 4 + (swap_rb ? 0 : 2)];
                drow[x * 4 + 3] = srow[x * 4 + 3];
            }
        }
        fwrite(hdr, 1, sizeof(hdr), f);
        fwrite(out, 1, (size_t)w * h * 4, f);
        free(out);
    }
    fclose(f);
    rename(tmp, VFL_FRAME_PATH);
}

static IOSurfaceRef g_surface = NULL;
static uint32_t g_w = 0, g_h = 0, g_seq = 0;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

static CFNumberRef vfl_num(int value) {
    return CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &value);
}

static void vfl_display_publish_impl(const void *pixels, uint32_t w, uint32_t h, int swap_rb, int bottom_up) {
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
            const uint8_t *srow = src + (size_t)(bottom_up ? (h - 1 - y) : y) * w * 4;
            uint8_t *drow = dst + (size_t)y * stride;
            for (uint32_t x = 0; x < w; x++) {
                drow[x * 4 + 0] = srow[x * 4 + (swap_rb ? 2 : 0)];
                drow[x * 4 + 1] = srow[x * 4 + 1];
                drow[x * 4 + 2] = srow[x * 4 + (swap_rb ? 0 : 2)];
                drow[x * 4 + 3] = srow[x * 4 + 3];
            }
        }
        IOSurfaceUnlock(g_surface, 0, NULL);
        g_seq++;
        vfl_write_frame_file(pixels, w, h, swap_rb, bottom_up, g_seq);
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

void VFLDisplayPublish(const void *pixels, uint32_t w, uint32_t h) {
    vfl_display_publish_impl(pixels, w, h, 1, 1);   /* RGBA8888 自下而上 → BGRA 自上而下 */
}

void VFLDisplayPublishBGRA(const void *pixels, uint32_t w, uint32_t h) {
    vfl_display_publish_impl(pixels, w, h, 0, 1);   /* 已是 BGRA，自下而上 */
}

void VFLDisplayPublishRGBA(const void *pixels, uint32_t w, uint32_t h, int bottom_up) {
    vfl_display_publish_impl(pixels, w, h, 1, bottom_up);
}
