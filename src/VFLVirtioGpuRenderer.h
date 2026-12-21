// SPDX-License-Identifier: Apache-2.0
// VZ VirtioGpuRenderer 的替代实现（arm64e vtable 由编译器生成正确签名）。
//
// VZ 的 VirtioGpuRenderer 抽象基类有 16 个虚函数（vptr+0x0 .. +0x78）。
// 我们用相同布局的类，2D 方法转发给原 SoftwareVirtioGpuRenderer，
// 3D 方法（supportsVirgl 等）接 virglrenderer。
#ifndef VFL_VIRTIO_GPU_RENDERER_H
#define VFL_VIRTIO_GPU_RENDERER_H

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

// 由 VFLVirtioGpuRenderer.mm 导出：替换 device 的 renderer vptr。
// device 是 VirtioGpuDevice 对象指针（VMM 进程内）。
void VFLInstallVirtioGpuRenderer(void *device);
bool VFLVirtioGpuRendererIsInstalled(void);

#ifdef __cplusplus
}
#endif

#endif /* VFL_VIRTIO_GPU_RENDERER_H */
