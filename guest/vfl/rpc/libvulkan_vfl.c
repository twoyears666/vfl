/* SPDX-License-Identifier: Apache-2.0
 * guest Vulkan ICD 入口与 P0 stub（新增文件）。
 *
 * 编译（guest 内）：
 *   gcc -shared -fPIC -O2 -o /opt/vfl/lib/libvulkan_vfl.so \
 *       libvulkan_vfl.c vk_handle_map.c vfl_vk_rpc_client.c -ldl -lpthread
 *
 * 注入：vfl-run --vulkan <app>（VK_ICD_FILENAMES → vfl_icd.json → 本 .so）
 *
 * 本文件只做「函数指针分发 + 打包 + RPC」，没有任何渲染逻辑。
 */
#define _GNU_SOURCE
#include "vk_types_min.h"
#include "vk_opcodes.h"
#include "vk_wire.h"
#include "vk_handle_map.h"
#include "vk_gen_entries.h"
#include "vk_gen_aliases.h"
#include "vfl_vk_rpc_client.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define VKAPI /* Linux default cdecl */

/* 前向声明：分发表里互相引用 */
void *vkGetInstanceProcAddr(VkInstance instance, const char *pName);
void *vkGetDeviceProcAddr(VkDevice device, const char *pName);

/* ---- 小工具：把 RPC status 映射回 VkResult ---- */
static VkResult vk_from_status(int st) {
    if (st == 0) return VK_SUCCESS;
    switch (st) {
        case VFL_VK_STATUS_ERROR_OUT_OF_HOST_MEM: return VK_ERROR_OUT_OF_HOST_MEMORY;
        case VFL_VK_STATUS_ERROR_OUT_OF_DEVICE:   return VK_ERROR_OUT_OF_DEVICE_MEMORY;
        case VFL_VK_STATUS_ERROR_INCOMPAT_DRIVER: return VK_ERROR_INCOMPATIBLE_DRIVER;
        case VFL_VK_STATUS_ERROR_EXT_NOT_PRESENT: return VK_ERROR_EXTENSION_NOT_PRESENT;
        case VFL_VK_STATUS_ERROR_FEATURE_ABSENT:  return VK_ERROR_FEATURE_NOT_PRESENT;
        case VFL_VK_STATUS_ERROR_DEVICE_LOST:     return VK_ERROR_DEVICE_LOST;
        case VFL_VK_STATUS_ERROR_INVALID_HANDLE:  return VK_ERROR_INITIALIZATION_FAILED;
        default: return VK_ERROR_INITIALIZATION_FAILED;
    }
}

static void put_u64(uint8_t *p, uint64_t v) { memcpy(p, &v, sizeof(v)); }
static void put_u32(uint8_t *p, uint32_t v) { memcpy(p, &v, sizeof(v)); }
static uint64_t get_u64(const uint8_t *p) { uint64_t v; memcpy(&v, p, sizeof(v)); return v; }
static uint32_t get_u32(const uint8_t *p) { uint32_t v; memcpy(&v, p, sizeof(v)); return v; }

/* ---- 命令流缓存：P0 每 CB 一个静态 buffer，P2 改动态表 ---- */
typedef struct VFLVkCmdStream {
    VkCommandBuffer cb;
    uint8_t buf[64 * 1024];
    uint32_t off;
    uint32_t cmd_count;
} VFLVkCmdStream;
#define VFL_VK_STREAM_CAP 16
static VFLVkCmdStream g_streams[VFL_VK_STREAM_CAP];

static VFLVkCmdStream *stream_get(VkCommandBuffer cb, int create) {
    for (uint32_t i = 0; i < VFL_VK_STREAM_CAP; ++i)
        if (g_streams[i].cb == cb && g_streams[i].cb != VK_NULL_HANDLE)
            return &g_streams[i];
    if (!create) return NULL;
    for (uint32_t i = 0; i < VFL_VK_STREAM_CAP; ++i) {
        if (g_streams[i].cb == VK_NULL_HANDLE) {
            g_streams[i].cb = cb;
            g_streams[i].off = 0;
            g_streams[i].cmd_count = 0;
            return &g_streams[i];
        }
    }
    return NULL;
}

static int stream_append(VFLVkCmdStream *s, VFLVkCmdOp op,
                         const void *payload, uint32_t len) {
    if (!s || s->off + sizeof(VFLVkCmdHeader) + len > sizeof(s->buf)) return -1;
    VFLVkCmdHeader h = { (uint16_t)op, 0, len };
    memcpy(s->buf + s->off, &h, sizeof(h));
    s->off += sizeof(h);
    if (len) memcpy(s->buf + s->off, payload, len);
    s->off += len;
    s->cmd_count++;
    return 0;
}

/* ==================== P0 Vulkan 函数实现 ==================== */

VkResult VKAPI vkCreateInstance(const VkInstanceCreateInfo *pCreateInfo,
                                const void *pAllocator, VkInstance *pInstance) {
    (void)pAllocator;
    if (!pInstance) return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint32_t api = pCreateInfo && pCreateInfo->pApplicationInfo
                 ? pCreateInfo->pApplicationInfo->apiVersion : VK_API_VERSION_1_0;
    uint32_t ext_count = pCreateInfo ? pCreateInfo->enabledExtensionCount : 0;

    uint64_t id = 0;
    if (vfl_vk_handle_alloc(VFL_VK_HANDLE_INSTANCE, 0, &id) != 0)
        return VK_ERROR_TOO_MANY_OBJECTS;

    uint8_t payload[16];
    put_u64(payload, id);
    put_u32(payload + 8, api);
    put_u32(payload + 12, ext_count);
    /* TODO(P1): 把 ppEnabledExtensionNames / ppEnabledLayerNames 深拷贝进 payload */
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_CREATE_INSTANCE),
                             payload, sizeof(payload), NULL, NULL);
    if (st != 0) { vfl_vk_handle_release(id); return vk_from_status(st); }
    vfl_vk_handle_mark_valid(id);
    *pInstance = id;
    return VK_SUCCESS;
}

VkResult VKAPI vkDestroyInstance(VkInstance instance, const void *pAllocator) {
    (void)pAllocator;
    uint8_t payload[8]; put_u64(payload, instance);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_DESTROY_INSTANCE), payload, 8, NULL, NULL);
    vfl_vk_handle_release_tree(instance);
    return st == 0 ? VK_SUCCESS : vk_from_status(st);
}

VkResult VKAPI vkEnumerateInstanceExtensionProperties(
        const char *pLayerName, uint32_t *pPropertyCount,
        VkExtensionProperties *pProperties) {
    (void)pLayerName;
    /* P0 只声明 VK_KHR_surface；WSI 平台扩展留到 P1。 */
    static const char kSurface[] = "VK_KHR_surface";
    if (!pPropertyCount) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (!pProperties) { *pPropertyCount = 1; return VK_SUCCESS; }
    if (*pPropertyCount < 1) { *pPropertyCount = 1; return VK_INCOMPLETE; }
    memset(&pProperties[0], 0, sizeof(pProperties[0]));
    memcpy(pProperties[0].extensionName, kSurface, sizeof(kSurface));
    pProperties[0].specVersion = 1;
    *pPropertyCount = 1;
    return VK_SUCCESS;
}

VkResult VKAPI vkEnumerateInstanceLayerProperties(uint32_t *pPropertyCount,
                                                   VkLayerProperties *pProperties) {
    (void)pProperties;
    if (!pPropertyCount) return VK_ERROR_OUT_OF_HOST_MEMORY;
    *pPropertyCount = 0;   /* P0 不支持 layer（validation 属 P1/P2） */
    return VK_SUCCESS;
}

VkResult VKAPI vkEnumeratePhysicalDevices(VkInstance instance,
                                          uint32_t *pPhysicalDeviceCount,
                                          VkPhysicalDevice *pPhysicalDevices) {
    if (!pPhysicalDeviceCount) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (!pPhysicalDevices) { *pPhysicalDeviceCount = 1; return VK_SUCCESS; }
    if (*pPhysicalDeviceCount < 1) { *pPhysicalDeviceCount = 1; return VK_INCOMPLETE; }

    uint64_t pd = 0;
    if (vfl_vk_handle_alloc(VFL_VK_HANDLE_PHYSICAL_DEV, instance, &pd) != 0)
        return VK_ERROR_TOO_MANY_OBJECTS;
    uint8_t payload[24];
    put_u64(payload, instance);
    put_u32(payload + 8, 1);          /* device count */
    put_u64(payload + 16, pd);        /* 我们预先分配的 ID，host 直接使用 */
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_ENUM_PHYSICAL_DEVICES),
                             payload, sizeof(payload), NULL, NULL);
    if (st != 0) { vfl_vk_handle_release(pd); return vk_from_status(st); }
    vfl_vk_handle_mark_valid(pd);
    pPhysicalDevices[0] = pd;
    *pPhysicalDeviceCount = 1;
    return VK_SUCCESS;
}

void VKAPI vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice,
                                         VkPhysicalDeviceProperties *pProperties) {
    (void)physicalDevice;
    if (!pProperties) return;
    memset(pProperties, 0, sizeof(*pProperties));
    pProperties->apiVersion = VK_API_VERSION_1_0;
    pProperties->vendorID = 0x5646;         /* "VF" */
    pProperties->deviceID = 0x0001;
    pProperties->deviceType = VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU;
    strcpy(pProperties->deviceName, "VFL Virtual GPU (MoltenVK)");
    /* TODO(P1): 用 VFL_VK_GET_PHYSICAL_DEVICE_PROPERTIES 的 packed 结果替换静态值 */
}

void VKAPI vkGetPhysicalDeviceQueueFamilyProperties(
        VkPhysicalDevice physicalDevice, uint32_t *pQueueFamilyPropertyCount,
        VkQueueFamilyProperties *pQueueFamilyProperties) {
    (void)physicalDevice;
    if (!pQueueFamilyPropertyCount) return;
    if (!pQueueFamilyProperties) { *pQueueFamilyPropertyCount = 1; return; }
    if (*pQueueFamilyPropertyCount < 1) { *pQueueFamilyPropertyCount = 1; return; }
    memset(&pQueueFamilyProperties[0], 0, sizeof(pQueueFamilyProperties[0]));
    pQueueFamilyProperties[0].queueFlags = 0x7;   /* GRAPHICS | COMPUTE | TRANSFER */
    pQueueFamilyProperties[0].queueCount = 1;
    pQueueFamilyProperties[0].timestampValidBits = 64;
    *pQueueFamilyPropertyCount = 1;
}

void VKAPI vkGetPhysicalDeviceMemoryProperties(
        VkPhysicalDevice physicalDevice,
        VkPhysicalDeviceMemoryProperties *pMemoryProperties) {
    (void)physicalDevice;
    if (!pMemoryProperties) return;
    memset(pMemoryProperties, 0, sizeof(*pMemoryProperties));
    pMemoryProperties->memoryTypeCount = 1;
    pMemoryProperties->memoryTypes[0].propertyFlags =
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT |
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    pMemoryProperties->memoryTypes[0].heapIndex = 0;
    pMemoryProperties->memoryHeapCount = 1;
    pMemoryProperties->memoryHeaps[0].size = 256ULL * 1024 * 1024;
}

void VKAPI vkGetPhysicalDeviceFeatures(VkPhysicalDevice physicalDevice,
                                       VkPhysicalDeviceFeatures *pFeatures) {
    (void)physicalDevice;
    if (pFeatures) memset(pFeatures, 0, sizeof(*pFeatures));
}

void VKAPI vkGetPhysicalDeviceFormatProperties(VkPhysicalDevice physicalDevice,
                                               VkFormat format,
                                               VkFormatProperties *pFormatProperties) {
    (void)physicalDevice; (void)format;
    if (pFormatProperties) memset(pFormatProperties, 0, sizeof(*pFormatProperties));
}

VkResult VKAPI vkGetPhysicalDeviceImageFormatProperties(
        VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type,
        VkImageTiling tiling, VkFlags usage, VkFlags flags,
        VkImageFormatProperties *pImageFormatProperties) {
    (void)physicalDevice; (void)format; (void)type; (void)tiling; (void)usage; (void)flags;
    if (pImageFormatProperties) memset(pImageFormatProperties, 0, sizeof(*pImageFormatProperties));
    return VK_SUCCESS;
}

void VKAPI vkGetPhysicalDeviceSparseImageFormatProperties(
        VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type,
        uint32_t samples, VkFlags usage, VkImageTiling tiling,
        uint32_t *pPropertyCount, VkSparseImageFormatProperties *pProperties) {
    (void)physicalDevice; (void)format; (void)type; (void)samples; (void)usage; (void)tiling;
    (void)pProperties;
    if (pPropertyCount) *pPropertyCount = 0;
}

VkResult VKAPI vkEnumerateInstanceVersion(uint32_t *pApiVersion) {
    if (!pApiVersion) return VK_ERROR_OUT_OF_HOST_MEMORY;
    *pApiVersion = 0x00403000u;  /* VK_API_VERSION_1_3 */
    return VK_SUCCESS;
}

VkResult VKAPI vkEnumerateDeviceExtensionProperties(
        VkPhysicalDevice physicalDevice, const char *pLayerName,
        uint32_t *pPropertyCount, VkExtensionProperties *pProperties) {
    (void)pLayerName;
    if (!pPropertyCount) return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint8_t payload[8];
    put_u64(payload, physicalDevice);
    static uint8_t buf[65536];
    uint32_t rlen = sizeof(buf);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_ENUM_DEVICE_EXTENSIONS),
                             payload, sizeof(payload), buf, &rlen);
    if (st != 0 || rlen < 4) { *pPropertyCount = 0; return st != 0 ? vk_from_status(st) : VK_SUCCESS; }
    uint32_t count = 0;
    memcpy(&count, buf, 4);
    uint32_t cap = *pPropertyCount;
    if (pProperties == NULL) { *pPropertyCount = count; return VK_SUCCESS; }
    uint32_t n = count < cap ? count : cap;
    for (uint32_t i = 0; i < n; ++i) {
        memset(&pProperties[i], 0, sizeof(pProperties[i]));
        memcpy(pProperties[i].extensionName, buf + 4 + i * 260, 256);
        memcpy(&pProperties[i].specVersion, buf + 4 + i * 260 + 256, 4);
    }
    *pPropertyCount = n;
    return n < count ? VK_INCOMPLETE : VK_SUCCESS;
}

VkResult VKAPI vkCreateDevice(VkPhysicalDevice physicalDevice,
                              const VkDeviceCreateInfo *pCreateInfo,
                              const void *pAllocator, VkDevice *pDevice) {
    (void)pAllocator;
    if (!pDevice) return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint64_t dev = 0;
    if (vfl_vk_handle_alloc(VFL_VK_HANDLE_DEVICE, physicalDevice, &dev) != 0)
        return VK_ERROR_TOO_MANY_OBJECTS;
    uint32_t fam = 0, nqueue = 1;
    if (pCreateInfo && pCreateInfo->queueCreateInfoCount > 0 &&
        pCreateInfo->pQueueCreateInfos) {
        fam = pCreateInfo->pQueueCreateInfos[0].queueFamilyIndex;
        nqueue = pCreateInfo->pQueueCreateInfos[0].queueCount;
    }
    uint8_t payload[4096];
    memset(payload, 0, sizeof(payload));
    put_u64(payload, physicalDevice);
    put_u64(payload + 8, dev);
    put_u32(payload + 16, fam);
    put_u32(payload + 20, nqueue);
    uint32_t extCount = pCreateInfo ? pCreateInfo->enabledExtensionCount : 0;
    put_u32(payload + 24, extCount);
    put_u32(payload + 28, 0);
    uint32_t off = 32;
    /* features：220 字节（VkPhysicalDeviceFeatures） */
    if (pCreateInfo && pCreateInfo->pEnabledFeatures && off + 4 + 220 <= sizeof(payload)) {
        put_u32(payload + off, 1); off += 4;
        memcpy(payload + off, pCreateInfo->pEnabledFeatures, 220);
        off += 220;
    } else {
        put_u32(payload + off, 0); off += 4;
    }
    /* 扩展名字：len + bytes */
    for (uint32_t i = 0; i < extCount && i < 64; ++i) {
        const char *nm = pCreateInfo->ppEnabledExtensionNames ? pCreateInfo->ppEnabledExtensionNames[i] : NULL;
        uint32_t l = nm ? (uint32_t)strlen(nm) : 0;
        if (off + 4 + l > sizeof(payload)) break;
        put_u32(payload + off, l); off += 4;
        if (l) memcpy(payload + off, nm, l);
        off += l;
    }
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_CREATE_DEVICE),
                             payload, off, NULL, NULL);
    if (st != 0) { vfl_vk_handle_release(dev); return vk_from_status(st); }
    vfl_vk_handle_mark_valid(dev);
    *pDevice = dev;
    return VK_SUCCESS;
}

void VKAPI vkDestroyDevice(VkDevice device, const void *pAllocator) {
    (void)pAllocator;
    uint8_t payload[8]; put_u64(payload, device);
    vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_DESTROY_DEVICE), payload, 8, NULL, NULL);
    vfl_vk_handle_release_tree(device);
}

void VKAPI vkGetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex,
                            uint32_t queueIndex, VkQueue *pQueue) {
    if (!pQueue) return;
    uint64_t q = 0;
    if (vfl_vk_handle_alloc(VFL_VK_HANDLE_QUEUE, device, &q) != 0) {
        *pQueue = VK_NULL_HANDLE;
        return;
    }
    uint8_t payload[28];
    put_u64(payload, device);
    put_u64(payload + 8, q);
    put_u32(payload + 16, queueFamilyIndex);
    put_u32(payload + 20, queueIndex);
    put_u32(payload + 24, 0);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_GET_DEVICE_QUEUE),
                             payload, sizeof(payload), NULL, NULL);
    if (st != 0) { vfl_vk_handle_release(q); *pQueue = VK_NULL_HANDLE; return; }
    vfl_vk_handle_mark_valid(q);
    *pQueue = q;
}

VkResult VKAPI vkDeviceWaitIdle(VkDevice device) {
    uint8_t payload[8]; put_u64(payload, device);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_DEVICE_WAIT_IDLE), payload, 8, NULL, NULL);
    return st == 0 ? VK_SUCCESS : vk_from_status(st);
}

VkResult VKAPI vkQueueWaitIdle(VkQueue queue) {
    uint8_t payload[8]; put_u64(payload, queue);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_QUEUE_WAIT_IDLE), payload, 8, NULL, NULL);
    return st == 0 ? VK_SUCCESS : vk_from_status(st);
}

VkResult VKAPI vkCreateImage(VkDevice device, const VkImageCreateInfo *pCreateInfo,
                             const void *pAllocator, VkImage *pImage) {
    (void)pAllocator;
    if (!pImage || !pCreateInfo) return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint64_t img = 0;
    if (vfl_vk_handle_alloc(VFL_VK_HANDLE_IMAGE, device, &img) != 0)
        return VK_ERROR_TOO_MANY_OBJECTS;
    uint8_t payload[56];
    memset(payload, 0, sizeof(payload));
    put_u64(payload, img);
    put_u64(payload + 8, device);
    put_u32(payload + 16, (uint32_t)pCreateInfo->format);
    put_u32(payload + 20, pCreateInfo->extent.width);
    put_u32(payload + 24, pCreateInfo->extent.height);
    put_u32(payload + 28, pCreateInfo->extent.depth);
    put_u32(payload + 32, pCreateInfo->usage);
    put_u32(payload + 36, (uint32_t)pCreateInfo->tiling);
    put_u32(payload + 40, (uint32_t)pCreateInfo->initialLayout);
    put_u32(payload + 44, (uint32_t)pCreateInfo->imageType);
    put_u32(payload + 48, pCreateInfo->mipLevels);
    put_u32(payload + 52, pCreateInfo->arrayLayers);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_CREATE_IMAGE),
                             payload, sizeof(payload), NULL, NULL);
    if (st != 0) { vfl_vk_handle_release(img); return vk_from_status(st); }
    vfl_vk_handle_mark_valid(img);
    *pImage = img;
    return VK_SUCCESS;
}

void VKAPI vkDestroyImage(VkDevice device, VkImage image, const void *pAllocator) {
    (void)device; (void)pAllocator;
    uint8_t payload[8]; put_u64(payload, image);
    vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_DESTROY_IMAGE), payload, 8, NULL, NULL);
    vfl_vk_handle_release(image);
}

void VKAPI vkGetImageMemoryRequirements(VkDevice device, VkImage image,
                                        VkMemoryRequirements *pMemoryRequirements) {
    (void)device;
    if (!pMemoryRequirements) return;
    uint8_t payload[8]; put_u64(payload, image);
    uint8_t result[20]; uint32_t rlen = sizeof(result);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_GET_IMAGE_MEMORY_REQUIREMENTS),
                             payload, 8, result, &rlen);
    if (st != 0 || rlen < 20) {
        /* fallback：host 未实现时给一个保守值 */
        memset(pMemoryRequirements, 0, sizeof(*pMemoryRequirements));
        pMemoryRequirements->size = 1024 * 1024;
        pMemoryRequirements->alignment = 256;
        pMemoryRequirements->memoryTypeBits = 1;
        return;
    }
    pMemoryRequirements->size = get_u64(result);
    pMemoryRequirements->alignment = get_u64(result + 8);
    pMemoryRequirements->memoryTypeBits = get_u32(result + 16);
}

VkResult VKAPI vkAllocateMemory(VkDevice device,
                                const VkMemoryAllocateInfo *pAllocateInfo,
                                const void *pAllocator, VkDeviceMemory *pMemory) {
    (void)pAllocator;
    if (!pAllocateInfo || !pMemory) return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint64_t mem = 0;
    if (vfl_vk_handle_alloc(VFL_VK_HANDLE_DEVICE_MEMORY, device, &mem) != 0)
        return VK_ERROR_TOO_MANY_OBJECTS;
    fprintf(stderr, "[VFL_ALLOC] pInfo=%p st=%u size=%llu idx=%u\n",
            (const void *)pAllocateInfo, (unsigned)pAllocateInfo->sType,
            (unsigned long long)pAllocateInfo->allocationSize,
            pAllocateInfo->memoryTypeIndex);
    uint8_t payload[32];
    put_u64(payload, mem);
    put_u64(payload + 8, device);
    put_u64(payload + 16, pAllocateInfo->allocationSize);
    put_u32(payload + 24, pAllocateInfo->memoryTypeIndex);
    put_u32(payload + 28, 0);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_ALLOCATE_MEMORY),
                             payload, sizeof(payload), NULL, NULL);
    if (st != 0) { vfl_vk_handle_release(mem); return vk_from_status(st); }
    vfl_vk_handle_mark_valid(mem);
    *pMemory = mem;
    return VK_SUCCESS;
}

VkResult VKAPI vkBindImageMemory(VkDevice device, VkImage image,
                                 VkDeviceMemory memory, VkDeviceSize memoryOffset) {
    uint8_t payload[32];
    put_u64(payload, device);
    put_u64(payload + 8, image);
    put_u64(payload + 16, memory);
    put_u64(payload + 24, memoryOffset);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_BIND_IMAGE_MEMORY),
                             payload, sizeof(payload), NULL, NULL);
    return st == 0 ? VK_SUCCESS : vk_from_status(st);
}

void VKAPI vkFreeMemory(VkDevice device, VkDeviceMemory memory, const void *pAllocator) {
    (void)device; (void)pAllocator;
    uint8_t payload[8]; put_u64(payload, memory);
    vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_FREE_MEMORY), payload, 8, NULL, NULL);
    vfl_vk_handle_release(memory);
}


void VKAPI vkDestroyCommandPool(VkDevice device, VkCommandPool commandPool,
                                const void *pAllocator) {
    (void)device; (void)pAllocator;
    uint8_t payload[8]; put_u64(payload, commandPool);
    vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_DESTROY_COMMAND_POOL), payload, 8, NULL, NULL);
    vfl_vk_handle_release_tree(commandPool);
}

VkResult VKAPI vkAllocateCommandBuffers(
        VkDevice device, const VkCommandBufferAllocateInfo *pAllocateInfo,
        VkCommandBuffer *pCommandBuffers) {
    (void)device;
    if (!pAllocateInfo || !pCommandBuffers) return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint32_t n = pAllocateInfo->commandBufferCount;
    uint8_t payload[16 + 8 * 64];
    memset(payload, 0, sizeof(payload));
    put_u64(payload, pAllocateInfo->commandPool);
    put_u32(payload + 8, n);
    put_u32(payload + 12, (uint32_t)pAllocateInfo->level);
    if (n > 64) return VK_ERROR_TOO_MANY_OBJECTS;
    for (uint32_t i = 0; i < n; ++i) {
        uint64_t cb = 0;
        if (vfl_vk_handle_alloc(VFL_VK_HANDLE_COMMAND_BUFFER,
                                pAllocateInfo->commandPool, &cb) != 0)
            return VK_ERROR_TOO_MANY_OBJECTS;
        put_u64(payload + 16 + 8 * i, cb);
        pCommandBuffers[i] = cb;
    }
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_ALLOCATE_COMMAND_BUFFERS),
                             payload, 16 + 8 * n, NULL, NULL);
    if (st != 0) {
        for (uint32_t i = 0; i < n; ++i) vfl_vk_handle_release(pCommandBuffers[i]);
        return vk_from_status(st);
    }
    for (uint32_t i = 0; i < n; ++i) vfl_vk_handle_mark_valid(pCommandBuffers[i]);
    return VK_SUCCESS;
}

void VKAPI vkFreeCommandBuffers(VkDevice device, VkCommandPool commandPool,
                                uint32_t commandBufferCount,
                                const VkCommandBuffer *pCommandBuffers) {
    (void)device; (void)commandPool;
    if (!pCommandBuffers) return;
    for (uint32_t i = 0; i < commandBufferCount; ++i) {
        uint8_t payload[8]; put_u64(payload, pCommandBuffers[i]);
        vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_FREE_COMMAND_BUFFERS), payload, 8, NULL, NULL);
        vfl_vk_handle_release(pCommandBuffers[i]);
    }
}

VkResult VKAPI vkBeginCommandBuffer(VkCommandBuffer commandBuffer,
                                    const VkCommandBufferBeginInfo *pBeginInfo) {
    (void)pBeginInfo;
    VFLVkCmdStream *s = stream_get(commandBuffer, 1);
    if (!s) return VK_ERROR_OUT_OF_HOST_MEMORY;
    s->off = 0;
    s->cmd_count = 0;
    return vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_BEGIN_COMMAND_BUFFER),
                           &commandBuffer, 8, NULL, NULL) == 0
           ? VK_SUCCESS : VK_ERROR_INITIALIZATION_FAILED;
}

VkResult VKAPI vkEndCommandBuffer(VkCommandBuffer commandBuffer) {
    VFLVkCmdStream *s = stream_get(commandBuffer, 0);
    if (!s || s->off == 0) return VK_SUCCESS;
    uint32_t blob = 0;
    if (vfl_vk_rpc_blob_send(s->buf, s->off, &blob) != 0)
        return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint8_t payload[20];
    put_u64(payload, commandBuffer);
    put_u32(payload + 8, s->cmd_count);
    put_u32(payload + 12, blob);
    put_u32(payload + 16, s->off);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_END_COMMAND_BUFFER),
                             payload, sizeof(payload), NULL, NULL);
    s->off = 0;
    s->cmd_count = 0;
    return st == 0 ? VK_SUCCESS : vk_from_status(st);
}

void VKAPI vkCmdPipelineBarrier(
        VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask,
        VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags,
        uint32_t memoryBarrierCount, const void *pMemoryBarriers,
        uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier *pImageMemoryBarriers) {
    (void)dependencyFlags; (void)memoryBarrierCount; (void)pMemoryBarriers;
    VFLVkCmdStream *s = stream_get(commandBuffer, 1);
    if (!s) return;
    for (uint32_t i = 0; i < imageMemoryBarrierCount && pImageMemoryBarriers; ++i) {
        const VkImageMemoryBarrier *b = &pImageMemoryBarriers[i];
        VFLVkCmdBarrierPacked p;
        memset(&p, 0, sizeof(p));
        p.srcStageMask = srcStageMask;
        p.dstStageMask = dstStageMask;
        p.srcAccessMask = b->srcAccessMask;
        p.dstAccessMask = b->dstAccessMask;
        p.oldLayout = (uint32_t)b->oldLayout;
        p.newLayout = (uint32_t)b->newLayout;
        p.imageHandleLo = (uint32_t)b->image;
        p.imageHandleHi = (uint32_t)(b->image >> 32);
        p.aspectMask = b->subresourceRange.aspectMask;
        p.baseMipLevel = b->subresourceRange.baseMipLevel;
        p.levelCount = b->subresourceRange.levelCount;
        p.baseArrayLayer = b->subresourceRange.baseArrayLayer;
        p.layerCount = b->subresourceRange.layerCount;
        stream_append(s, VFL_VK_CMD_PIPELINE_BARRIER, &p, sizeof(p));
    }
}

void VKAPI vkCmdClearColorImage(VkCommandBuffer commandBuffer, VkImage image,
                                VkImageLayout imageLayout,
                                const VkClearColorValue *pColor,
                                uint32_t rangeCount,
                                const VkImageSubresourceRange *pRanges) {
    (void)imageLayout;
    VFLVkCmdStream *s = stream_get(commandBuffer, 1);
    if (!s) return;
    for (uint32_t i = 0; i < rangeCount && pRanges; ++i) {
        VFLVkCmdClearPacked p;
        memset(&p, 0, sizeof(p));
        p.imageHandleLo = (uint32_t)image;
        p.imageHandleHi = (uint32_t)(image >> 32);
        if (pColor) memcpy(p.color, pColor->float32, sizeof(p.color));
        p.aspectMask = pRanges[i].aspectMask;
        p.baseMipLevel = pRanges[i].baseMipLevel;
        p.levelCount = pRanges[i].levelCount;
        p.baseArrayLayer = pRanges[i].baseArrayLayer;
        p.layerCount = pRanges[i].layerCount;
        stream_append(s, VFL_VK_CMD_CLEAR_COLOR_IMAGE, &p, sizeof(p));
    }
}

VkResult VKAPI vkQueueSubmit(VkQueue queue, uint32_t submitCount,
                             const VkSubmitInfo *pSubmits, VkFence fence) {
    if (submitCount == 0 || !pSubmits) return VK_SUCCESS;
    /* P0：只取第一个 submit 的 command buffers；wait/signal semaphore 属 P1。 */
    uint8_t payload[32 + 8 * 16];
    memset(payload, 0, sizeof(payload));
    put_u64(payload, queue);
    put_u64(payload + 8, fence);
    uint32_t n = pSubmits[0].commandBufferCount;
    put_u32(payload + 16, n > 16 ? 16 : n);
    for (uint32_t i = 0; i < n && i < 16; ++i)
        put_u64(payload + 24 + 8 * i, pSubmits[0].pCommandBuffers[i]);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_QUEUE_SUBMIT),
                             payload, 24 + 8 * n, NULL, NULL);
    return st == 0 ? VK_SUCCESS : vk_from_status(st);
}

VkResult VKAPI vkCreateFence(VkDevice device, const VkFenceCreateInfo *pCreateInfo,
                             const void *pAllocator, VkFence *pFence) {
    (void)pAllocator;
    if (!pFence) return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint64_t f = 0;
    if (vfl_vk_handle_alloc(VFL_VK_HANDLE_FENCE, device, &f) != 0)
        return VK_ERROR_TOO_MANY_OBJECTS;
    uint8_t payload[24];
    put_u64(payload, f);
    put_u64(payload + 8, device);
    put_u32(payload + 16, pCreateInfo ? pCreateInfo->flags : 0);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_CREATE_FENCE),
                             payload, 20, NULL, NULL);
    if (st != 0) { vfl_vk_handle_release(f); return vk_from_status(st); }
    vfl_vk_handle_mark_valid(f);
    *pFence = f;
    return VK_SUCCESS;
}

void VKAPI vkDestroyFence(VkDevice device, VkFence fence, const void *pAllocator) {
    (void)device; (void)pAllocator;
    uint8_t payload[8]; put_u64(payload, fence);
    vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_DESTROY_FENCE), payload, 8, NULL, NULL);
    vfl_vk_handle_release(fence);
}

VkResult VKAPI vkResetFences(VkDevice device, uint32_t fenceCount,
                             const VkFence *pFences) {
    (void)device; (void)fenceCount; (void)pFences;
    return VK_SUCCESS;   /* TODO(P1): 转发 */
}

VkResult VKAPI vkWaitForFences(VkDevice device, uint32_t fenceCount,
                               const VkFence *pFences, VkBool32 waitAll,
                               uint64_t timeout) {
    (void)device; (void)pFences; (void)waitAll; (void)timeout;
    if (fenceCount == 0) return VK_SUCCESS;
    /* TODO(P1): 转 VFL_VK_WAIT_FOR_FENCES，避免忙等 */
    return VK_SUCCESS;
}

/* ---- vkMapMemory / vkUnmapMemory 影子缓冲 ----
 * host 映射指针不能直接给 guest 用；guest 维护一块影子缓冲，
 * vkUnmapMemory 时把内容一次性 RPC 回传给 host 写入真实映射内存。 */
typedef struct { uint64_t mem; void *buf; size_t size; } VflShadowMap;
static VflShadowMap g_shadows[64];

/* Vulkan loader 可能把 VkDeviceMemory 包进 wrapper（首字为 ICD 真实 handle），
 * 此时直接传给 ICD 的 vkMapMemory 的是 wrapper 地址而非我们分配的 handle。 */
static uint64_t vfl_vk_unwrap_memory(uint64_t h) {
    uint32_t ty = 0;
    if (vfl_vk_handle_lookup(h, &ty, NULL) == 0 && ty == VFL_VK_HANDLE_DEVICE_MEMORY)
        return h;
    if (h) {
        uint64_t real = *(const uint64_t *)(uintptr_t)h;
        uint32_t rty = 0;
        if (vfl_vk_handle_lookup(real, &rty, NULL) == 0 && rty == VFL_VK_HANDLE_DEVICE_MEMORY)
            return real;
        /* 上游可能把 VkDeviceMemory 放进紧邻的 32 字节 wrapper：
         * 仅当 h 未登记、且 h-32 是已登记的 DEVICE_MEMORY 时才兼容解包。 */
        if (h > 32 && vfl_vk_handle_lookup(h - 32, &rty, NULL) == 0 &&
            rty == VFL_VK_HANDLE_DEVICE_MEMORY)
            return h - 32;
    }
    return h;
}

VkResult VKAPI vkMapMemory(VkDevice device, VkDeviceMemory memory,
                           VkDeviceSize offset, VkDeviceSize size,
                           VkMemoryMapFlags flags, void **ppData) {
    (void)device; (void)flags;
    if (!ppData) return VK_ERROR_OUT_OF_HOST_MEMORY;
    memory = (VkDeviceMemory)vfl_vk_unwrap_memory((uint64_t)memory);
    uint8_t payload[24];
    put_u64(payload, memory);
    put_u64(payload + 8, offset);
    put_u64(payload + 16, size);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_MAP_MEMORY),
                             payload, sizeof(payload), NULL, NULL);
    if (st != 0) return vk_from_status(st);
    void *buf = calloc(1, (size_t)size ? (size_t)size : 1);
    if (!buf) return VK_ERROR_OUT_OF_HOST_MEMORY;
    for (uint32_t i = 0; i < 64; ++i)
        if (g_shadows[i].buf == NULL) {
            g_shadows[i].mem = memory; g_shadows[i].buf = buf; g_shadows[i].size = (size_t)size;
            break;
        }
    *ppData = buf;
    return VK_SUCCESS;
}

void VKAPI vkUnmapMemory(VkDevice device, VkDeviceMemory memory) {
    (void)device;
    memory = (VkDeviceMemory)vfl_vk_unwrap_memory((uint64_t)memory);
    void *buf = NULL; size_t size = 0;
    for (uint32_t i = 0; i < 64; ++i)
        if (g_shadows[i].mem == memory && g_shadows[i].buf) {
            buf = g_shadows[i].buf; size = g_shadows[i].size;
            g_shadows[i].buf = NULL; g_shadows[i].mem = 0;
            break;
        }
    uint8_t *payload = malloc(16 + size);
    if (!payload) return;
    put_u64(payload, memory);
    put_u64(payload + 8, size);
    if (size) memcpy(payload + 16, buf, size);
    vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_UNMAP_MEMORY),
                    payload, (uint32_t)(16 + size), NULL, NULL);
    free(payload);
    free(buf);
}

/* ==================== 分发表 ==================== */

typedef struct VFLVkEntry {
    const char *name;
    void *fn;
    uint32_t opcode;
} VFLVkEntry;

#define VFL_VK_FN(f) ((void *)(f))

/* loader 用 instance=NULL 查询 global 函数 */
static const VFLVkEntry g_global_entries[] = {
    { "vkCreateInstance",                 VFL_VK_FN(vkCreateInstance),                 VFL_VK_CREATE_INSTANCE },
    { "vkDestroyInstance",                VFL_VK_FN(vkDestroyInstance),                VFL_VK_DESTROY_INSTANCE },
    { "vkEnumerateInstanceExtensionProperties", VFL_VK_FN(vkEnumerateInstanceExtensionProperties), VFL_VK_ENUM_INSTANCE_EXTENSIONS },
    { "vkEnumerateInstanceLayerProperties", VFL_VK_FN(vkEnumerateInstanceLayerProperties), VFL_VK_ENUM_INSTANCE_LAYERS },
    { "vkEnumerateInstanceVersion",        VFL_VK_FN(vkEnumerateInstanceVersion),        0 },
    { "vkGetInstanceProcAddr",            VFL_VK_FN(NULL), 0 },  /* 下面特殊处理 */
};

static const VFLVkEntry g_instance_entries[] = {
    { "vkGetDeviceProcAddr",               VFL_VK_FN(vkGetDeviceProcAddr),               0 },
    { "vkGetInstanceProcAddr",             VFL_VK_FN(vkGetInstanceProcAddr),             0 },
    { "vkEnumeratePhysicalDevices",        VFL_VK_FN(vkEnumeratePhysicalDevices),        VFL_VK_ENUM_PHYSICAL_DEVICES },
    { "vkGetPhysicalDeviceProperties",     VFL_VK_FN(vkGetPhysicalDeviceProperties),     VFL_VK_GET_PHYSICAL_DEVICE_PROPERTIES },
    { "vkGetPhysicalDeviceQueueFamilyProperties", VFL_VK_FN(vkGetPhysicalDeviceQueueFamilyProperties), VFL_VK_GET_QUEUE_FAMILY_PROPERTIES },
    { "vkGetPhysicalDeviceMemoryProperties", VFL_VK_FN(vkGetPhysicalDeviceMemoryProperties), VFL_VK_GET_MEMORY_PROPERTIES },
    { "vkGetPhysicalDeviceFeatures",       VFL_VK_FN(vkGetPhysicalDeviceFeatures),       VFL_VK_GET_PHYSICAL_DEVICE_FEATURES },
    { "vkGetPhysicalDeviceFormatProperties", VFL_VK_FN(vkGetPhysicalDeviceFormatProperties), 0 },
    { "vkGetPhysicalDeviceImageFormatProperties", VFL_VK_FN(vkGetPhysicalDeviceImageFormatProperties), 0 },
    { "vkGetPhysicalDeviceSparseImageFormatProperties", VFL_VK_FN(vkGetPhysicalDeviceSparseImageFormatProperties), 0 },
    { "vkEnumerateDeviceExtensionProperties", VFL_VK_FN(vkEnumerateDeviceExtensionProperties), VFL_VK_ENUM_DEVICE_EXTENSIONS },
    { "vkCreateDevice",                    VFL_VK_FN(vkCreateDevice),                    VFL_VK_CREATE_DEVICE },
    { "vkMapMemory",                       VFL_VK_FN(vkMapMemory),                       0 },
    { "vkUnmapMemory",                     VFL_VK_FN(vkUnmapMemory),                     0 },
    { "vkMapMemory",                       VFL_VK_FN(vkMapMemory),                       0 },
    { "vkUnmapMemory",                     VFL_VK_FN(vkUnmapMemory),                     0 },
    { "vkDestroyDevice",                   VFL_VK_FN(vkDestroyDevice),                   VFL_VK_DESTROY_DEVICE },
    { "vkGetDeviceQueue",                  VFL_VK_FN(vkGetDeviceQueue),                  VFL_VK_GET_DEVICE_QUEUE },
    { "vkDeviceWaitIdle",                  VFL_VK_FN(vkDeviceWaitIdle),                  VFL_VK_DEVICE_WAIT_IDLE },
    { "vkQueueWaitIdle",                   VFL_VK_FN(vkQueueWaitIdle),                   VFL_VK_QUEUE_WAIT_IDLE },
    { "vkCreateImage",                     VFL_VK_FN(vkCreateImage),                     VFL_VK_CREATE_IMAGE },
    { "vkDestroyImage",                    VFL_VK_FN(vkDestroyImage),                    VFL_VK_DESTROY_IMAGE },
    { "vkGetImageMemoryRequirements",      VFL_VK_FN(vkGetImageMemoryRequirements),      VFL_VK_GET_IMAGE_MEMORY_REQUIREMENTS },
    { "vkAllocateMemory",                  VFL_VK_FN(vkAllocateMemory),                  VFL_VK_ALLOCATE_MEMORY },
    { "vkBindImageMemory",                 VFL_VK_FN(vkBindImageMemory),                 VFL_VK_BIND_IMAGE_MEMORY },
    { "vkFreeMemory",                      VFL_VK_FN(vkFreeMemory),                      VFL_VK_FREE_MEMORY },
    { "vkDestroyCommandPool",              VFL_VK_FN(vkDestroyCommandPool),              VFL_VK_DESTROY_COMMAND_POOL },
    { "vkAllocateCommandBuffers",          VFL_VK_FN(vkAllocateCommandBuffers),          VFL_VK_ALLOCATE_COMMAND_BUFFERS },
    { "vkFreeCommandBuffers",              VFL_VK_FN(vkFreeCommandBuffers),              0 },
    { "vkBeginCommandBuffer",              VFL_VK_FN(vkBeginCommandBuffer),              VFL_VK_BEGIN_COMMAND_BUFFER },
    { "vkEndCommandBuffer",                VFL_VK_FN(vkEndCommandBuffer),                VFL_VK_END_COMMAND_BUFFER },
    { "vkCmdPipelineBarrier",              VFL_VK_FN(vkCmdPipelineBarrier),              0 },
    { "vkCmdClearColorImage",              VFL_VK_FN(vkCmdClearColorImage),              0 },
    { "vkQueueSubmit",                     VFL_VK_FN(vkQueueSubmit),                     VFL_VK_QUEUE_SUBMIT },
    { "vkCreateFence",                     VFL_VK_FN(vkCreateFence),                     VFL_VK_CREATE_FENCE },
    { "vkDestroyFence",                    VFL_VK_FN(vkDestroyFence),                    VFL_VK_DESTROY_FENCE },
    { "vkResetFences",                     VFL_VK_FN(vkResetFences),                     VFL_VK_RESET_FENCES },
    { "vkWaitForFences",                   VFL_VK_FN(vkWaitForFences),                   VFL_VK_WAIT_FOR_FENCES },
};

static void *lookup(const VFLVkEntry *table, size_t count, const char *name) {
    if (!name) return NULL;
    for (size_t i = 0; i < count; ++i)
        if (strcmp(table[i].name, name) == 0)
            return table[i].fn;
    /* 生成的函数（core + Zink 需要的扩展） */
    for (uint32_t i = 0; i < g_vk_gen_entry_count; ++i)
        if (strcmp(g_vk_gen_entries[i].name, name) == 0)
            return g_vk_gen_entries[i].fn;
    /* 扩展别名（vkCmdBeginRenderingKHR → vkCmdBeginRendering） */
    for (uint32_t i = 0; i < g_vk_alias_count; ++i) {
        if (strcmp(g_vk_aliases[i].alias, name) == 0) {
            for (uint32_t j = 0; j < g_vk_gen_entry_count; ++j)
                if (strcmp(g_vk_gen_entries[j].name, g_vk_aliases[i].target) == 0)
                    return g_vk_gen_entries[j].fn;
            return NULL;
        }
    }
    return NULL;
}

/* ICD 必须导出的 loader 入口 */
__attribute__((visibility("default")))
void *vk_icdGetInstanceProcAddr(VkInstance instance, const char *pName) {
    if (!pName) return NULL;
    if (instance == VK_NULL_HANDLE) {
        void *f = lookup(g_global_entries,
                         sizeof(g_global_entries)/sizeof(g_global_entries[0]), pName);
        if (f) return f;
        /* loader 也会用 NULL instance 查 vkGetInstanceProcAddr */
        if (strcmp(pName, "vkGetInstanceProcAddr") == 0)
            return VFL_VK_FN(vkGetInstanceProcAddr);
    }
    /* instance 非空时：先查 instance 表，再回退 global 表
     * （loader 会用刚创建的 instance 查 vkDestroyInstance 等）。 */
    {
        void *f = lookup(g_instance_entries,
                         sizeof(g_instance_entries)/sizeof(g_instance_entries[0]), pName);
        if (f) return f;
        return lookup(g_global_entries,
                      sizeof(g_global_entries)/sizeof(g_global_entries[0]), pName);
    }
}

/* 接口版本 >=4：loader 用它查物理设备级扩展函数（如
 * vkGetPhysicalDeviceCalibrateableTimeDomainsEXT）。不导出的话 loader
 * 会把扩展函数当不支持，Zink 的 check_have_device_time 就会崩溃。 */
__attribute__((visibility("default")))
void *vk_icdGetPhysicalDeviceProcAddr(VkInstance instance, const char *pName) {
    (void)instance;
    if (!pName) return NULL;
    return lookup(NULL, 0, pName);
}

__attribute__((visibility("default")))
VkResult vk_icdNegotiateLoaderICDInterfaceVersion(uint32_t *pSupportedVersion) {
    if (!pSupportedVersion) return VK_ERROR_INITIALIZATION_FAILED;
    /* 完整兼容：协商最高接口版本 6，让 loader 直接转发 core 1.1+ 函数
     * （如 vkGetPhysicalDeviceProperties2），而不是降级成 1.0 版本。 */
    if (*pSupportedVersion > 5) *pSupportedVersion = 5;
    return VK_SUCCESS;
}

__attribute__((visibility("default")))
void *vkGetInstanceProcAddr(VkInstance instance, const char *pName) {
    return vk_icdGetInstanceProcAddr(instance, pName);
}

__attribute__((visibility("default")))
void *vkGetDeviceProcAddr(VkDevice device, const char *pName) {
    (void)device;
    void *f = lookup(g_instance_entries,
                     sizeof(g_instance_entries)/sizeof(g_instance_entries[0]), pName);
    if (f) return f;
    if (pName && strcmp(pName, "vkGetDeviceProcAddr") == 0)
        return VFL_VK_FN(vkGetDeviceProcAddr);
    return NULL;   /* TODO(P2): P1/P2 函数填入分发表 */
}
