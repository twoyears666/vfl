/* SPDX-License-Identifier: Apache-2.0
 * host 渲染器 → App 直显：把渲染结果发布成 IOSurface，App 用 Metal 直接显示。
 */
#ifndef VFLDisplaySurface_h
#define VFLDisplaySurface_h

#include <stdint.h>

/// 发布一帧。pixels 为 GL 读回的 RGBA8888（自下而上，行距 w*4）。
/// 内部翻转成自上而下、换成 BGRA 写入 IOSurface，并原子更新 display.json。
void VFLDisplayPublish(const void *pixels, uint32_t w, uint32_t h);
/// 同上，但输入已是 BGRA8888（virgl B8G8R8A8/X8 资源格式，不再交换 R/B）。
void VFLDisplayPublishBGRA(const void *pixels, uint32_t w, uint32_t h);
/// RGBA8888 输入；bottom_up 非 0 表示输入行序自下而上（GL 惯例），否则视为已自上而下。
void VFLDisplayPublishRGBA(const void *pixels, uint32_t w, uint32_t h, int bottom_up);

#endif
