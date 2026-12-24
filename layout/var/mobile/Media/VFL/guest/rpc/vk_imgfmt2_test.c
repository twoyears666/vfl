/* 测 loader 对 vkGetPhysicalDeviceImageFormatProperties2 的 physicalDevice 校验 */
#include <vulkan/vulkan.h>
#include <stdio.h>

int main(void) {
    VkApplicationInfo ai = { .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
                             .pApplicationName = "t", .apiVersion = VK_API_VERSION_1_1 };
    VkInstanceCreateInfo ici = { .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = &ai };
    VkInstance inst = VK_NULL_HANDLE;
    VkResult r = vkCreateInstance(&ici, NULL, &inst);
    printf("createInstance rc=%d\n", (int)r);
    uint32_t n = 1;
    VkPhysicalDevice pd = VK_NULL_HANDLE;
    r = vkEnumeratePhysicalDevices(inst, &n, &pd);
    printf("enum rc=%d n=%u pd=%p\n", (int)r, n, (void *)pd);
    VkPhysicalDeviceImageFormatInfo2 info = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_FORMAT_INFO_2,
        .format = VK_FORMAT_R8G8B8A8_UNORM, .type = VK_IMAGE_TYPE_2D,
        .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT };
    VkImageFormatProperties2 props = { .sType = VK_STRUCTURE_TYPE_IMAGE_FORMAT_PROPERTIES_2 };
    r = vkGetPhysicalDeviceImageFormatProperties2(pd, &info, &props);
    printf("imgfmt2 rc=%d maxW=%u\n", (int)r, props.imageFormatProperties.maxExtent.width);
    return 0;
}
