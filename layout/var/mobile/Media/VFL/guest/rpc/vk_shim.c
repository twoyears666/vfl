/* SPDX-License-Identifier: Apache-2.0
 * 轻量 Vulkan 入口 shim：绕过系统 loader 的 VkDeviceMemory 包装，
 * 直接把 vkGetInstanceProcAddr 接到 VFL ICD（Pojav VULKAN_PTR 同类思路）。
 */
#include <dlfcn.h>
#include <stdio.h>

#ifndef VFL_ICD_PATH
#define VFL_ICD_PATH "/opt/vfl/lib/libvulkan_vfl.so"
#endif

static void *g_icd;
static void *(*g_gipa)(void *, const char *);

void *vkGetInstanceProcAddr(void *instance, const char *name) {
    if (!g_icd) {
        g_icd = dlopen(VFL_ICD_PATH, RTLD_NOW | RTLD_GLOBAL);
        if (!g_icd) {
            fprintf(stderr, "[VFL shim] dlopen %s failed: %s\n", VFL_ICD_PATH, dlerror());
            return NULL;
        }
        g_gipa = dlsym(g_icd, "vk_icdGetInstanceProcAddr");
        if (!g_gipa) {
            fprintf(stderr, "[VFL shim] no vk_icdGetInstanceProcAddr\n");
            return NULL;
        }
    }
    return g_gipa(instance, name);
}

void *vkGetDeviceProcAddr(void *device, const char *name) {
    void *(*f)(void *, const char *) = vkGetInstanceProcAddr(NULL, "vkGetDeviceProcAddr");
    return f ? f(device, name) : NULL;
}
