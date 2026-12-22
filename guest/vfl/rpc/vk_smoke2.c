/* SPDX-License-Identifier: Apache-2.0
 * Vulkan 生成函数冒烟测试：逐个调用生成的核心函数，打印进度。 */
#include <stdio.h>
#include <string.h>
#include "vulkan_core.h"

int main(void) {
    VkInstanceCreateInfo ci;
    memset(&ci, 0, sizeof(ci));
    ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    VkInstance inst = VK_NULL_HANDLE;
    VkResult r = vkCreateInstance(&ci, NULL, &inst);
    printf("1 createInstance r=%d\n", (int)r); fflush(stdout);
    if (r != VK_SUCCESS) return 1;

    uint32_t n = 1;
    VkPhysicalDevice pd = VK_NULL_HANDLE;
    r = vkEnumeratePhysicalDevices(inst, &n, &pd);
    printf("2 enum r=%d n=%u pd=%llu\n", (int)r, n, (unsigned long long)pd); fflush(stdout);

    VkPhysicalDeviceProperties2 p2;
    memset(&p2, 0, sizeof(p2));
    p2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
    vkGetPhysicalDeviceProperties2(pd, &p2);
    printf("3 props2 api=%u vendor=%x name=%s\n", p2.properties.apiVersion,
           p2.properties.vendorID, p2.properties.deviceName); fflush(stdout);

    VkPhysicalDeviceFeatures2 f2;
    memset(&f2, 0, sizeof(f2));
    f2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    vkGetPhysicalDeviceFeatures2(pd, &f2);
    printf("4 features2 ok\n"); fflush(stdout);

    uint32_t qn = 1;
    VkQueueFamilyProperties2 qp;
    memset(&qp, 0, sizeof(qp));
    qp.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
    vkGetPhysicalDeviceQueueFamilyProperties2(pd, &qn, &qp);
    printf("5 qfam2 count=%u flags=%x\n", qn, qp.queueFamilyProperties.queueFlags); fflush(stdout);

    VkPhysicalDeviceMemoryProperties2 mp;
    memset(&mp, 0, sizeof(mp));
    mp.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2;
    vkGetPhysicalDeviceMemoryProperties2(pd, &mp);
    printf("6 memprops2 types=%u\n", mp.memoryProperties.memoryTypeCount); fflush(stdout);

    printf("7 done\n"); fflush(stdout);
    return 0;
}
