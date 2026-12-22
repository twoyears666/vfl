// SPDX-License-Identifier: Apache-2.0
// VFL host Vulkan 后端骨架（新增文件，不修改 VFLANGLEBackend.*）。
//
// 职责：
//  1. dlopen host 侧 Vulkan 实现（MoltenVK 或 ANGLE 内置 Vulkan loader）；
//  2. 镜像 guest 发来的类型化 handle ID → 真实 host Vk 对象；
//  3. 把 VFL_VK_* opcode 翻译成真正的 vkXXX 调用（MoltenVK → Metal）；
//  4. 提供像素回读（VFL_VK_READ_PIXELS）与 blob 暂存。
#ifndef VFL_VULKAN_BACKEND_H
#define VFL_VULKAN_BACKEND_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int  VFLVulkanInit(void);
int  VFLVulkanIsReady(void);
// 处理 opcode >= VFL_OP_VK_BASE 的请求；返回 0 成功，负数见 vk_opcodes.h。
int  VFLVulkanCall(uint32_t opcode, const void *params, uint32_t plen,
                   void *result, uint32_t *rlen);
void VFLVulkanShutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* VFL_VULKAN_BACKEND_H */
