/* SPDX-License-Identifier: Apache-2.0
 * 用系统 Vulkan loader（libvulkan）走我们 ICD 的测试。 */
#include <stdio.h>
#include <string.h>
#include <dlfcn.h>
#include "vulkan_core.h"

int main(void) {
    void *lib = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_GLOBAL);
    if (!lib) { printf("no loader\n"); return 1; }
    VkResult (*pCreateInstance)(const VkInstanceCreateInfo *, const void *, VkInstance *) = dlsym(lib, "vkCreateInstance");
    VkResult (*pEnumPd)(VkInstance, uint32_t *, VkPhysicalDevice *) = dlsym(lib, "vkEnumeratePhysicalDevices");
    VkResult (*pCreateDevice)(VkPhysicalDevice, const VkDeviceCreateInfo *, const void *, VkDevice *) = dlsym(lib, "vkCreateDevice");
    void (*pGetQueue)(VkDevice, uint32_t, uint32_t, VkQueue *) = dlsym(lib, "vkGetDeviceQueue");
    void (*pDestroyDevice)(VkDevice, const void *) = dlsym(lib, "vkDestroyDevice");
    void (*pDestroyInstance)(VkInstance, const void *) = dlsym(lib, "vkDestroyInstance");
    printf("syms %p %p %p %p %p %p\n", pCreateInstance, pEnumPd, pCreateDevice, pGetQueue, pDestroyDevice, pDestroyInstance); fflush(stdout);

    VkInstanceCreateInfo ci;
    memset(&ci, 0, sizeof(ci));
    ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    VkInstance inst = VK_NULL_HANDLE;
    VkResult r = pCreateInstance(&ci, NULL, &inst);
    printf("1 inst r=%d\n", (int)r); fflush(stdout);
    uint32_t n = 1;
    VkPhysicalDevice pd = VK_NULL_HANDLE;
    r = pEnumPd(inst, &n, &pd);
    printf("2 pd r=%d\n", (int)r); fflush(stdout);
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci;
    memset(&qci, 0, sizeof(qci));
    qci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qci.queueFamilyIndex = 0;
    qci.queueCount = 1;
    qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci;
    memset(&dci, 0, sizeof(dci));
    dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    VkDevice dev = VK_NULL_HANDLE;
    r = pCreateDevice(pd, &dci, NULL, &dev);
    printf("3 dev r=%d\n", (int)r); fflush(stdout);
    if (r != VK_SUCCESS) return 1;
    VkQueue q = VK_NULL_HANDLE;
    pGetQueue(dev, 0, 0, &q);
    printf("4 queue=%llu\n", (unsigned long long)q); fflush(stdout);
    pDestroyDevice(dev, NULL);
    pDestroyInstance(inst, NULL);
    printf("5 done\n"); fflush(stdout);
    return 0;
}
