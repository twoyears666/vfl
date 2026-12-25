/* 诊断：检查 guest ICD 是否把 features2 链正确写回调用方结构体 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <vulkan/vulkan.h>
int main(void) {
    VkApplicationInfo app = { VK_STRUCTURE_TYPE_APPLICATION_INFO };
    app.apiVersion = VK_API_VERSION_1_3;
    const char *exts[] = { "VK_KHR_get_physical_device_properties2" };
    VkInstanceCreateInfo ici = { VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
    ici.pApplicationInfo = &app;
    ici.enabledExtensionCount = 1;
    ici.ppEnabledExtensionNames = exts;
    VkInstance inst = VK_NULL_HANDLE;
    VkResult r = vkCreateInstance(&ici, NULL, &inst);
    printf("createInstance=%d\n", r);
    if (r) return 1;
    uint32_t n = 1; VkPhysicalDevice pd = VK_NULL_HANDLE;
    vkEnumeratePhysicalDevices(inst, &n, &pd);
    VkPhysicalDeviceProperties props;
    vkGetPhysicalDeviceProperties(pd, &props);
    printf("apiVersion=0x%x (%u.%u.%u)\n", props.apiVersion,
           VK_VERSION_MAJOR(props.apiVersion), VK_VERSION_MINOR(props.apiVersion), VK_VERSION_PATCH(props.apiVersion));
    VkPhysicalDeviceVulkan12Features f12 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES };
    VkPhysicalDeviceFeatures2 f2 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    f2.pNext = &f12;
    vkGetPhysicalDeviceFeatures2(pd, &f2);
    printf("features2.pNext=%p &f12=%p scalarBlockLayout=%u bufferDeviceAddress=%u\n",
           (void *)f2.pNext, (void *)&f12, f12.scalarBlockLayout, f12.bufferDeviceAddress);
    printf("logicOp=%u fillModeNonSolid=%u\n", f2.features.logicOp, f2.features.fillModeNonSolid);
    uint32_t ec = 0; vkEnumerateDeviceExtensionProperties(pd, NULL, &ec, NULL);
    VkExtensionProperties *ep = malloc(ec * sizeof(*ep));
    vkEnumerateDeviceExtensionProperties(pd, NULL, &ec, ep);
    printf("devExtCount=%u hasScalarExt=%d hasSemFd=%d\n", ec, 0, 0);
    for (uint32_t i = 0; i < ec; ++i) {
        if (strcmp(ep[i].extensionName, "VK_EXT_scalar_block_layout") == 0) printf("  scalar_block_layout: yes\n");
        if (strcmp(ep[i].extensionName, "VK_KHR_external_semaphore_fd") == 0) printf("  external_semaphore_fd: yes\n");
        if (strcmp(ep[i].extensionName, "VK_KHR_external_memory_fd") == 0) printf("  external_memory_fd: yes\n");
    }
    return 0;
}
