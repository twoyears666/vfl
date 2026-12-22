/* SPDX-License-Identifier: Apache-2.0 */
#include <stdio.h>
#include <string.h>
#include "vulkan_core.h"

int main(void) {
    VkInstanceCreateInfo ci;
    memset(&ci, 0, sizeof(ci));
    ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    VkInstance inst = VK_NULL_HANDLE;
    if (vkCreateInstance(&ci, NULL, &inst) != VK_SUCCESS) return 1;
    uint32_t n = 1;
    VkPhysicalDevice pd = VK_NULL_HANDLE;
    vkEnumeratePhysicalDevices(inst, &n, &pd);
    uint32_t count = 0;
    VkResult r = vkEnumerateDeviceExtensionProperties(pd, NULL, &count, NULL);
    printf("device ext count=%u r=%d\n", count, (int)r); fflush(stdout);
    VkExtensionProperties props[256];
    uint32_t cap = count < 256 ? count : 256;
    r = vkEnumerateDeviceExtensionProperties(pd, NULL, &cap, props);
    for (uint32_t i = 0; i < cap && i < 20; ++i)
        printf("  %s (%u)\n", props[i].extensionName, props[i].specVersion);
    fflush(stdout);
    return 0;
}
