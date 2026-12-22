/* SPDX-License-Identifier: Apache-2.0
 * Vulkan 冒烟测试：逐步调用 ICD，打印每一步结果。 */
#include <stdio.h>
#include <string.h>
#include "vk_types_min.h"

VkResult vkCreateInstance(const VkInstanceCreateInfo *, const void *, VkInstance *);
VkResult vkEnumeratePhysicalDevices(VkInstance, uint32_t *, VkPhysicalDevice *);
void vkGetPhysicalDeviceProperties(VkPhysicalDevice, VkPhysicalDeviceProperties *);
void vkGetPhysicalDeviceFeatures(VkPhysicalDevice, VkPhysicalDeviceFeatures *);
void vkGetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice, uint32_t *, VkQueueFamilyProperties *);
void vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice, VkPhysicalDeviceMemoryProperties *);
VkResult vkCreateDevice(VkPhysicalDevice, const VkDeviceCreateInfo *, const void *, VkDevice *);
void vkDestroyDevice(VkDevice, const void *);
void vkDestroyInstance(VkInstance, const void *);

int main(void) {
    VkApplicationInfo app;
    memset(&app, 0, sizeof(app));
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.apiVersion = VK_API_VERSION_1_0;
    VkInstanceCreateInfo ci;
    memset(&ci, 0, sizeof(ci));
    ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ci.pApplicationInfo = &app;
    VkInstance inst = 0;
    VkResult r = vkCreateInstance(&ci, NULL, &inst);
    printf("1 createInstance r=%d inst=%llu\n", (int)r, (unsigned long long)inst); fflush(stdout);
    if (r != VK_SUCCESS) return 1;

    uint32_t n = 0;
    r = vkEnumeratePhysicalDevices(inst, &n, NULL);
    printf("2 enum count r=%d n=%u\n", (int)r, n); fflush(stdout);
    VkPhysicalDevice pd = 0;
    r = vkEnumeratePhysicalDevices(inst, &n, &pd);
    printf("3 enum dev r=%d pd=%llu\n", (int)r, (unsigned long long)pd); fflush(stdout);

    VkPhysicalDeviceProperties props;
    memset(&props, 0, sizeof(props));
    vkGetPhysicalDeviceProperties(pd, &props);
    printf("4 props api=%u vendor=%x name=%s\n", props.apiVersion, props.vendorID, props.deviceName); fflush(stdout);

    VkPhysicalDeviceFeatures feats;
    vkGetPhysicalDeviceFeatures(pd, &feats);
    printf("5 features ok\n"); fflush(stdout);

    uint32_t qn = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(pd, &qn, NULL);
    printf("6 qfam count=%u\n", qn); fflush(stdout);
    VkQueueFamilyProperties qf;
    memset(&qf, 0, sizeof(qf));
    vkGetPhysicalDeviceQueueFamilyProperties(pd, &qn, &qf);
    printf("7 qfam flags=%x count=%u\n", qf.queueFlags, qf.queueCount); fflush(stdout);

    VkPhysicalDeviceMemoryProperties mp;
    vkGetPhysicalDeviceMemoryProperties(pd, &mp);
    printf("8 memprops types=%u heaps=%u\n", mp.memoryTypeCount, mp.memoryHeapCount); fflush(stdout);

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
    VkDevice dev = 0;
    r = vkCreateDevice(pd, &dci, NULL, &dev);
    printf("9 createDevice r=%d dev=%llu\n", (int)r, (unsigned long long)dev); fflush(stdout);
    if (r == VK_SUCCESS) vkDestroyDevice(dev, NULL);
    vkDestroyInstance(inst, NULL);
    printf("10 done\n"); fflush(stdout);
    return 0;
}
