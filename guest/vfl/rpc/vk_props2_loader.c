/* SPDX-License-Identifier: Apache-2.0 */
#include <stdio.h>
#include <string.h>
#include <dlfcn.h>
#include "vulkan_core.h"
int main(void) {
    void *lib = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_GLOBAL);
    if (!lib) { printf("no loader\n"); return 1; }
    VkResult (*pCI)(const VkInstanceCreateInfo*, const void*, VkInstance*) = dlsym(lib, "vkCreateInstance");
    VkResult (*pEnum)(VkInstance, uint32_t*, VkPhysicalDevice*) = dlsym(lib, "vkEnumeratePhysicalDevices");
    void (*pP2)(VkPhysicalDevice, VkPhysicalDeviceProperties2*) = dlsym(lib, "vkGetPhysicalDeviceProperties2");
    printf("syms %p %p %p\n", pCI, pEnum, pP2); fflush(stdout);
    VkApplicationInfo app; memset(&app, 0, sizeof(app)); app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.apiVersion = 0x00403000u; /* 1.3 */
    VkInstanceCreateInfo ci; memset(&ci, 0, sizeof(ci)); ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ci.pApplicationInfo = &app;
    VkInstance inst; VkResult ir = pCI(&ci, NULL, &inst);
    printf("inst r=%d\n", (int)ir); fflush(stdout);
    uint32_t n=1; VkPhysicalDevice pd; pEnum(inst, &n, &pd);
    printf("pd=%llu\n", (unsigned long long)pd); fflush(stdout);
    VkPhysicalDeviceDrmPropertiesEXT drm; memset(&drm,0,sizeof(drm)); drm.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRM_PROPERTIES_EXT;
    VkPhysicalDeviceProperties2 p2; memset(&p2,0,sizeof(p2)); p2.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2; p2.pNext=&drm;
    pP2(pd, &p2);
    printf("name=%s renderMajor=%lld renderMinor=%lld\n", p2.properties.deviceName, (long long)drm.renderMajor, (long long)drm.renderMinor); fflush(stdout);
    return 0;
}
