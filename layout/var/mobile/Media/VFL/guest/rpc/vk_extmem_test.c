/* dma-buf/fd 外部内存模拟自测：导入 → 读 → 写 → 导出 */
#include <vulkan/vulkan.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/syscall.h>

#ifndef SYS_memfd_create
#define SYS_memfd_create 279
#endif

int main(void) {
    VkApplicationInfo ai = { .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
                             .pApplicationName = "extmem", .apiVersion = VK_API_VERSION_1_0 };
    VkInstanceCreateInfo ici = { .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = &ai };
    VkInstance inst = VK_NULL_HANDLE;
    if (vkCreateInstance(&ici, NULL, &inst) != VK_SUCCESS) { printf("FAIL createInstance\n"); return 1; }
    uint32_t n = 1; VkPhysicalDevice pd = VK_NULL_HANDLE;
    vkEnumeratePhysicalDevices(inst, &n, &pd);
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci = { .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                                    .queueFamilyIndex = 0, .queueCount = 1, .pQueuePriorities = &prio };
    VkDeviceCreateInfo dci = { .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
                               .queueCreateInfoCount = 1, .pQueueCreateInfos = &qci };
    VkDevice dev = VK_NULL_HANDLE;
    if (vkCreateDevice(pd, &dci, NULL, &dev) != VK_SUCCESS) { printf("FAIL createDevice\n"); return 1; }

    int fd = (int)syscall(SYS_memfd_create, "extmem", 0);
    if (fd < 0) { printf("FAIL memfd\n"); return 1; }
    ftruncate(fd, 4096);
    unsigned char *m = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (m == MAP_FAILED) { printf("FAIL mmap\n"); return 1; }
    memset(m, 0xAB, 4096);

    VkImportMemoryFdInfoKHR imp = { .sType = VK_STRUCTURE_TYPE_IMPORT_MEMORY_FD_INFO_KHR,
                                    .handleType = VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT,
                                    .fd = fd };
    VkMemoryAllocateInfo mai = { .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .pNext = &imp,
                                 .allocationSize = 4096, .memoryTypeIndex = 1 };
    VkDeviceMemory mem = VK_NULL_HANDLE;
    VkResult r = vkAllocateMemory(dev, &mai, NULL, &mem);
    printf("import rc=%d\n", (int)r);
    if (r != VK_SUCCESS) return 1;

    void *ptr = NULL;
    r = vkMapMemory(dev, mem, 0, 4096, 0, &ptr);
    printf("map rc=%d first=%02x\n", (int)r, ptr ? ((unsigned char *)ptr)[0] : 0);
    if (r == VK_SUCCESS && ptr) {
        memset(ptr, 0xCD, 4096);
        vkUnmapMemory(dev, mem);
    }
    printf("fd after write: %02x (expect cd)\n", m[0]);

    VkMemoryGetFdInfoKHR gfi = { .sType = VK_STRUCTURE_TYPE_MEMORY_GET_FD_INFO_KHR,
                                 .memory = mem,
                                 .handleType = VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT };
    int outfd = -1;
    PFN_vkGetMemoryFdKHR pGetMemoryFdKHR =
        (PFN_vkGetMemoryFdKHR)vkGetDeviceProcAddr(dev, "vkGetMemoryFdKHR");
    printf("pGetMemoryFdKHR=%p\n", (void *)pGetMemoryFdKHR);
    r = pGetMemoryFdKHR ? pGetMemoryFdKHR(dev, &gfi, &outfd) : VK_ERROR_FEATURE_NOT_PRESENT;
    printf("export rc=%d fd=%d\n", (int)r, outfd);
    if (r == VK_SUCCESS && outfd >= 0) {
        unsigned char *om = mmap(NULL, 4096, PROT_READ, MAP_SHARED, outfd, 0);
        printf("exported first=%02x (expect cd)\n", om == MAP_FAILED ? 0 : om[0]);
    }
    return 0;
}
