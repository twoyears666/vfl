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
#include <dlfcn.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/ioctl.h>
#ifndef F_ADD_SEALS
#define F_ADD_SEALS 1033
#endif
#ifndef F_SEAL_SHRINK
#define F_SEAL_SHRINK 0x0002
#endif
#ifndef SYS_memfd_create
#define SYS_memfd_create 279
#endif

#define VKAPI /* Linux default cdecl */

/* 前向声明：分发表里互相引用 */
void *vkGetInstanceProcAddr(VkInstance instance, const char *pName);
void *vkGetDeviceProcAddr(VkDevice device, const char *pName);

/* 外部内存前向声明 */
VkResult VKAPI vkGetPhysicalDeviceExternalBufferProperties(VkPhysicalDevice, const VkPhysicalDeviceExternalBufferInfo *, VkExternalBufferProperties *);
VkResult VKAPI vkGetMemoryFdPropertiesKHR(VkDevice, uint32_t, int, VkMemoryFdPropertiesKHR *);
VkResult VKAPI vkImportMemoryFdKHR(VkDevice, const VkImportMemoryFdInfoKHR *, VkDeviceMemory *);
VkResult VKAPI vkGetMemoryFdKHR(VkDevice, const VkMemoryGetFdInfoKHR *, int *);
static void vfl_extmem_flush(void);
static VkResult vfl_extmem_import(VkDevice, int, VkDeviceMemory *);
static void vfl_img_mod_put(uint64_t, uint64_t);
static void vfl_img_info_put(uint64_t, uint32_t, uint32_t);
static void vfl_bind_put(uint64_t, uint64_t);
static uint64_t vfl_img_mod_get(uint64_t);
VkResult VKAPI vkGetImageDrmFormatModifierPropertiesEXT(VkDevice, VkImage, VkImageDrmFormatModifierPropertiesEXT *);
/* 外部信号量 FD：guest 侧模拟（pipe 当 sync_file），不能用 host 的 fd 号 */
VkResult VKAPI vkGetSemaphoreFdKHR(VkDevice, const VkSemaphoreGetFdInfoKHR *, int *);
VkResult VKAPI vkImportSemaphoreFdKHR(VkDevice, const VkImportSemaphoreFdInfoKHR *);

/* WSI 前向声明 */
VkResult VKAPI vkCreateXlibSurfaceKHR(VkInstance, const VkXlibSurfaceCreateInfoKHR *, const void *, VkSurfaceKHR *);
VkResult VKAPI vkCreateXcbSurfaceKHR(VkInstance, const VkXcbSurfaceCreateInfoKHR *, const void *, VkSurfaceKHR *);
void VKAPI vkDestroySurfaceKHR(VkInstance, VkSurfaceKHR, const void *);
VkResult VKAPI vkGetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice, uint32_t, VkSurfaceKHR, VkBool32 *);
VkResult VKAPI vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice, VkSurfaceKHR, VkSurfaceCapabilitiesKHR *);
VkResult VKAPI vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice, VkSurfaceKHR, uint32_t *, VkSurfaceFormatKHR *);
VkResult VKAPI vkGetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice, VkSurfaceKHR, uint32_t *, VkPresentModeKHR *);
VkResult VKAPI vkCreateSwapchainKHR(VkDevice, const VkSwapchainCreateInfoKHR *, const void *, VkSwapchainKHR *);
void VKAPI vkDestroySwapchainKHR(VkDevice, VkSwapchainKHR, const void *);
VkResult VKAPI vkGetSwapchainImagesKHR(VkDevice, VkSwapchainKHR, uint32_t *, VkImage *);
VkResult VKAPI vkAcquireNextImageKHR(VkDevice, VkSwapchainKHR, uint64_t, VkSemaphore, VkFence, uint32_t *);
VkResult VKAPI vkQueuePresentKHR(VkQueue, const VkPresentInfoKHR *);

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

typedef struct { uint64_t mem; void *buf; size_t size; } VflShadowMap;
static VflShadowMap g_shadows[64];

/* ---- 命令流缓存：按使用动态扩容，vkFreeCommandBuffers 回收槽位 ----
 * 固定 16 槽且不回收时，kwin/plasmashell 这类持续分配 CB 的客户端会把表占满，
 * vkBeginCommandBuffer 返回 VK_ERROR_OUT_OF_HOST_MEMORY → zink 判定设备丢失。 */
typedef struct VFLVkCmdStream {
    VkCommandBuffer cb;
    uint8_t *buf;
    uint32_t off;
    uint32_t cmd_count;
} VFLVkCmdStream;
#define VFL_VK_STREAM_INIT 16
#define VFL_VK_STREAM_MAX 512
#define VFL_VK_STREAM_BUFSZ (64 * 1024)
static VFLVkCmdStream *g_streams = NULL;
static uint32_t g_stream_cap = 0;

static VFLVkCmdStream *stream_get(VkCommandBuffer cb, int create) {
    for (uint32_t i = 0; i < g_stream_cap; ++i)
        if (g_streams[i].cb == cb && g_streams[i].cb != VK_NULL_HANDLE)
            return &g_streams[i];
    if (!create || cb == VK_NULL_HANDLE) return NULL;
    for (uint32_t i = 0; i < g_stream_cap; ++i) {
        if (g_streams[i].cb == VK_NULL_HANDLE) {
            if (!g_streams[i].buf) g_streams[i].buf = malloc(VFL_VK_STREAM_BUFSZ);
            if (!g_streams[i].buf) return NULL;
            g_streams[i].cb = cb;
            g_streams[i].off = 0;
            g_streams[i].cmd_count = 0;
            return &g_streams[i];
        }
    }
    if (g_stream_cap >= VFL_VK_STREAM_MAX) return NULL;
    uint32_t ncap = g_stream_cap ? g_stream_cap * 2 : VFL_VK_STREAM_INIT;
    if (ncap > VFL_VK_STREAM_MAX) ncap = VFL_VK_STREAM_MAX;
    VFLVkCmdStream *ns = realloc(g_streams, ncap * sizeof(*ns));
    if (!ns) return NULL;
    memset(ns + g_stream_cap, 0, (ncap - g_stream_cap) * sizeof(*ns));
    g_streams = ns;
    g_stream_cap = ncap;
    return stream_get(cb, create);
}

static void stream_release(VkCommandBuffer cb) {
    for (uint32_t i = 0; i < g_stream_cap; ++i)
        if (g_streams[i].cb == cb && g_streams[i].cb != VK_NULL_HANDLE) {
            g_streams[i].cb = VK_NULL_HANDLE;
            g_streams[i].off = 0;
            g_streams[i].cmd_count = 0;
            return;
        }
}

static int stream_append(VFLVkCmdStream *s, VFLVkCmdOp op,
                         const void *payload, uint32_t len) {
    if (!s || s->off + sizeof(VFLVkCmdHeader) + len > VFL_VK_STREAM_BUFSZ) return -1;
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

    /* 实例扩展名必须传给 host：host 的实例版本/扩展决定核心 1.1+ 函数能否解析，
     * 漏传会让 MoltenVK 退回 1.0，zink 拿到 NULL 函数指针后直接崩溃。 */
    uint8_t payload[4096];
    memset(payload, 0, sizeof(payload));
    put_u64(payload, id);
    put_u32(payload + 8, api);
    put_u32(payload + 12, ext_count);
    uint32_t off = 16;
    for (uint32_t i = 0; i < ext_count && off + 4 < sizeof(payload); ++i) {
        const char *name = pCreateInfo->ppEnabledExtensionNames
                         ? pCreateInfo->ppEnabledExtensionNames[i] : NULL;
        uint32_t len = name ? (uint32_t)strlen(name) + 1 : 0;
        if (len == 0 || off + 4 + len > sizeof(payload)) break;
        memcpy(payload + off, &len, 4); off += 4;
        memcpy(payload + off, name, len); off += len;
    }
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_CREATE_INSTANCE),
                             payload, off, NULL, NULL);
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
    static const char *kExts[] = {
        "VK_KHR_surface", "VK_KHR_xlib_surface", "VK_KHR_xcb_surface",
        "VK_KHR_external_semaphore_fd",
        "VK_KHR_get_physical_device_properties2", "VK_KHR_external_memory_capabilities"
    };
    const uint32_t kExtCount = 5;
    if (!pPropertyCount) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (!pProperties) { *pPropertyCount = kExtCount; return VK_SUCCESS; }
    if (*pPropertyCount < kExtCount) { *pPropertyCount = kExtCount; return VK_INCOMPLETE; }
    for (uint32_t i = 0; i < kExtCount; ++i) {
        memset(&pProperties[i], 0, sizeof(pProperties[i]));
        memcpy(pProperties[i].extensionName, kExts[i], strlen(kExts[i]));
        pProperties[i].specVersion = 1;
    }
    *pPropertyCount = kExtCount;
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

    /* physical device 句柄必须稳定：loader 按句柄值复用它的包装对象，
     * 每次返回新 ID 会让 loader 重建列表、旧包装失效（zink 手里的 pdev 变
     * 成 invalid → loader 校验直接 abort）。 */
    static uint64_t g_vfl_pd_handle = 0;
    if (g_vfl_pd_handle == 0) {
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
        g_vfl_pd_handle = pd;
    }
    pPhysicalDevices[0] = g_vfl_pd_handle;
    *pPhysicalDeviceCount = 1;
    return VK_SUCCESS;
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

static VkPhysicalDevice g_vfl_pd = 0;

VkResult VKAPI vkCreateDevice(VkPhysicalDevice physicalDevice,
                              const VkDeviceCreateInfo *pCreateInfo,
                              const void *pAllocator, VkDevice *pDevice) {
    (void)pAllocator;
    g_vfl_pd = physicalDevice;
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
    /* pNext 特性链（VkPhysicalDeviceFeatures2 / Vulkan11/12/13Features 等）：
     * 丢掉它会让 MoltenVK 设备缺少 zink 需要的特性（同步、动态渲染等）。 */
    {
        extern uint32_t VFLVkPackPnextToBuf(uint8_t *, uint32_t, const void *);
        uint32_t pnlen = 0;
        uint32_t pnoff = off;
        off += 4;   /* 预留 pnext 长度字段 */
        if (pCreateInfo && pCreateInfo->pNext && off < sizeof(payload)) {
            pnlen = VFLVkPackPnextToBuf(payload + off, (uint32_t)sizeof(payload) - off, pCreateInfo->pNext);
            if (pnlen == 0 || off + pnlen > sizeof(payload)) pnlen = 0;
        }
        put_u32(payload + pnoff, pnlen);
        off += pnlen;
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
    uint32_t tiling = (uint32_t)pCreateInfo->tiling;
    if (tiling == (uint32_t)VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT) {
        /* host/MoltenVK 不认识 DRM modifier tiling：记录 modifier，按 OPTIMAL 创建 */
        uint64_t modifier = 0;
        for (const void *pp = pCreateInfo->pNext; pp; ) {
            uint32_t st;
            memcpy(&st, pp, 4);
            if (st == VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_LIST_CREATE_INFO_EXT) {
                const uint64_t *mods;
                memcpy(&mods, (const uint8_t *)pp + 24, 8);
                if (mods) modifier = mods[0];
                break;
            }
            if (st == VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_EXPLICIT_CREATE_INFO_EXT) {
                memcpy(&modifier, (const uint8_t *)pp + 16, 8);
                break;
            }
            memcpy(&pp, (const uint8_t *)pp + 8, 8);
        }
        vfl_img_mod_put(img, modifier);
        tiling = (uint32_t)VK_IMAGE_TILING_OPTIMAL;
    }
    uint8_t payload[56];
    memset(payload, 0, sizeof(payload));
    put_u64(payload, img);
    put_u64(payload + 8, device);
    put_u32(payload + 16, (uint32_t)pCreateInfo->format);
    put_u32(payload + 20, pCreateInfo->extent.width);
    put_u32(payload + 24, pCreateInfo->extent.height);
    put_u32(payload + 28, pCreateInfo->extent.depth);
    put_u32(payload + 32, pCreateInfo->usage);
    put_u32(payload + 36, tiling);
    put_u32(payload + 40, (uint32_t)pCreateInfo->initialLayout);
    put_u32(payload + 44, (uint32_t)pCreateInfo->imageType);
    put_u32(payload + 48, pCreateInfo->mipLevels);
    put_u32(payload + 52, pCreateInfo->arrayLayers);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_CREATE_IMAGE),
                             payload, sizeof(payload), NULL, NULL);
    if (st != 0) { vfl_vk_handle_release(img); return vk_from_status(st); }
    vfl_vk_handle_mark_valid(img);
    vfl_img_info_put(img, pCreateInfo->extent.width, pCreateInfo->extent.height);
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

/* 记录每个 VkDeviceMemory 的分配大小：vkMapMemory 的 VK_WHOLE_SIZE 需要它 */
typedef struct VflMemSize { uint64_t handle; uint64_t size; } VflMemSize;
static VflMemSize g_vfl_mem_size[128];

static void vfl_mem_size_put(uint64_t h, uint64_t sz) {
    for (int i = 0; i < 128; ++i)
        if (g_vfl_mem_size[i].handle == 0 || g_vfl_mem_size[i].handle == h) {
            g_vfl_mem_size[i].handle = h;
            g_vfl_mem_size[i].size = sz;
            return;
        }
}

static uint64_t vfl_mem_size_get(uint64_t h) {
    for (int i = 0; i < 128; ++i)
        if (g_vfl_mem_size[i].handle == h) return g_vfl_mem_size[i].size;
    return 0;
}

VkResult VKAPI vkAllocateMemory(VkDevice device,
                                const VkMemoryAllocateInfo *pAllocateInfo,
                                const void *pAllocator, VkDeviceMemory *pMemory) {
    (void)pAllocator;
    if (!pAllocateInfo || !pMemory) return VK_ERROR_OUT_OF_HOST_MEMORY;
    {
        /* dma-buf/fd 导入：VkImportMemoryFdInfoKHR 在 pNext 链里 */
        const VkImportMemoryFdInfoKHR *imp = NULL;
        for (const void *pp = pAllocateInfo->pNext; pp; ) {
            uint32_t st;
            memcpy(&st, pp, 4);
            if (st == VK_STRUCTURE_TYPE_IMPORT_MEMORY_FD_INFO_KHR) {
                imp = (const VkImportMemoryFdInfoKHR *)pp;
                break;
            }
            memcpy(&pp, (const uint8_t *)pp + 8, 8);
        }
        if (imp && imp->fd >= 0) {
            return vfl_extmem_import(device, imp->fd, pMemory);
        }
    }
    uint64_t mem = 0;
    if (vfl_vk_handle_alloc(VFL_VK_HANDLE_DEVICE_MEMORY, device, &mem) != 0)
        return VK_ERROR_TOO_MANY_OBJECTS;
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
    vfl_mem_size_put(mem, pAllocateInfo->allocationSize);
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
    if (st == 0) vfl_bind_put(image, memory);
    return st == 0 ? VK_SUCCESS : vk_from_status(st);
}

void VKAPI vkFreeMemory(VkDevice device, VkDeviceMemory memory, const void *pAllocator) {
    (void)device; (void)pAllocator;
    for (uint32_t i = 0; i < 64; ++i)
        if (g_shadows[i].mem == memory && g_shadows[i].buf) {
            free(g_shadows[i].buf);
            g_shadows[i].buf = NULL; g_shadows[i].mem = 0;
        }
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
        stream_release(pCommandBuffers[i]);
        vfl_vk_handle_release(pCommandBuffers[i]);
    }
}

VkResult VKAPI vkBeginCommandBuffer(VkCommandBuffer commandBuffer,
                                    const VkCommandBufferBeginInfo *pBeginInfo) {
    VFLVkCmdStream *s = stream_get(commandBuffer, 1);
    if (!s) return VK_ERROR_OUT_OF_HOST_MEMORY;
    s->off = 0;
    s->cmd_count = 0;
    uint8_t payload[16];
    put_u64(payload, commandBuffer);
    put_u32(payload + 8, pBeginInfo ? pBeginInfo->flags : 0);
    put_u32(payload + 12, 0);
    return vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_BEGIN_COMMAND_BUFFER),
                           payload, sizeof(payload), NULL, NULL) == 0
           ? VK_SUCCESS : VK_ERROR_INITIALIZATION_FAILED;
}

VkResult VKAPI vkEndCommandBuffer(VkCommandBuffer commandBuffer) {
    VFLVkCmdStream *s = stream_get(commandBuffer, 0);
    /* 即使没有流式录制命令，也要通知 host 调 vkEndCommandBuffer：
     * 生成函数是即时转发的，host 侧的命令缓冲仍处于录制状态。 */
    uint32_t blob = 0;
    if (s && s->off > 0) {
        if (vfl_vk_rpc_blob_send(s->buf, s->off, &blob) != 0)
            return VK_ERROR_OUT_OF_HOST_MEMORY;
    }
    uint8_t payload[20];
    put_u64(payload, commandBuffer);
    put_u32(payload + 8, s ? s->cmd_count : 0);
    put_u32(payload + 12, blob);
    put_u32(payload + 16, s ? s->off : 0);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_END_COMMAND_BUFFER),
                             payload, sizeof(payload), NULL, NULL);
    if (s) { s->off = 0; s->cmd_count = 0; }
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
    if (submitCount == 0) return VK_SUCCESS;
    if (!pSubmits) return VK_ERROR_INITIALIZATION_FAILED;
    if (submitCount > 4) submitCount = 4;
    uint8_t payload[2048];
    memset(payload, 0, sizeof(payload));
    uint32_t off = 0;
    put_u64(payload + off, queue); off += 8;
    put_u64(payload + off, fence); off += 8;
    put_u32(payload + off, submitCount); off += 4;
    for (uint32_t s = 0; s < submitCount; ++s) {
        const VkSubmitInfo *si = &pSubmits[s];
        /* timeline 值在 pNext 的 VkTimelineSemaphoreSubmitInfo 里 */
        const VkTimelineSemaphoreSubmitInfo *ts = NULL;
        for (const void *p = si->pNext; p; ) {
            uint32_t st;
            memcpy(&st, p, 4);
            if (st == VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO) {
                ts = (const VkTimelineSemaphoreSubmitInfo *)p;
                break;
            }
            memcpy(&p, (const uint8_t *)p + 8, 8);
        }
        uint32_t cbCount = si->commandBufferCount;
        if (cbCount > 16) cbCount = 16;
        uint32_t waitCount = si->waitSemaphoreCount;
        if (waitCount > 16) waitCount = 16;
        uint32_t sigCount = si->signalSemaphoreCount;
        if (sigCount > 16) sigCount = 16;
        put_u32(payload + off, cbCount); off += 4;
        put_u32(payload + off, waitCount); off += 4;
        put_u32(payload + off, sigCount); off += 4;
        for (uint32_t i = 0; i < waitCount; ++i) {
            put_u64(payload + off, si->pWaitSemaphores ? si->pWaitSemaphores[i] : 0); off += 8;
            uint64_t v = (ts && ts->pWaitSemaphoreValues && i < ts->waitSemaphoreValueCount)
                         ? ts->pWaitSemaphoreValues[i] : 0;
            put_u64(payload + off, v); off += 8;
            uint32_t stg = si->pWaitDstStageMask ? (uint32_t)si->pWaitDstStageMask[i] : 0;
            put_u32(payload + off, stg); off += 4;
        }
        for (uint32_t i = 0; i < sigCount; ++i) {
            put_u64(payload + off, si->pSignalSemaphores ? si->pSignalSemaphores[i] : 0); off += 8;
            uint64_t v = (ts && ts->pSignalSemaphoreValues && i < ts->signalSemaphoreValueCount)
                         ? ts->pSignalSemaphoreValues[i] : 0;
            put_u64(payload + off, v); off += 8;
        }
        for (uint32_t i = 0; i < cbCount; ++i) {
            put_u64(payload + off, si->pCommandBuffers ? si->pCommandBuffers[i] : 0); off += 8;
        }
    }
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_QUEUE_SUBMIT),
                             payload, off, NULL, NULL);
    if (st == 0) vfl_extmem_flush();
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
 * host 映射指针不能直接给 guest 用；g_shadows（见文件前部）维护影子缓冲，
 * vkUnmapMemory 时把内容一次性 RPC 回传给 host 写入真实映射内存。 */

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
    if (size == (VkDeviceSize)~0ULL) {   /* VK_WHOLE_SIZE */
        uint64_t total = vfl_mem_size_get(memory);
        size = total > offset ? total - offset : 0;
    }
    uint8_t payload[24];
    put_u64(payload, memory);
    put_u64(payload + 8, offset);
    put_u64(payload + 16, size);
    void *buf = calloc(1, (size_t)size ? (size_t)size : 1);
    if (!buf) return VK_ERROR_OUT_OF_HOST_MEMORY;
    uint32_t rlen = (uint32_t)size;
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_MAP_MEMORY),
                             payload, sizeof(payload), buf, &rlen);
    if (st != 0) { free(buf); return vk_from_status(st); }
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
    { "vkCreateXlibSurfaceKHR",            VFL_VK_FN(vkCreateXlibSurfaceKHR),            0 },
    { "vkCreateXcbSurfaceKHR",             VFL_VK_FN(vkCreateXcbSurfaceKHR),             0 },
    { "vkDestroySurfaceKHR",               VFL_VK_FN(vkDestroySurfaceKHR),               0 },
    { "vkGetPhysicalDeviceSurfaceSupportKHR", VFL_VK_FN(vkGetPhysicalDeviceSurfaceSupportKHR), 0 },
    { "vkGetPhysicalDeviceSurfaceCapabilitiesKHR", VFL_VK_FN(vkGetPhysicalDeviceSurfaceCapabilitiesKHR), 0 },
    { "vkGetPhysicalDeviceSurfaceFormatsKHR", VFL_VK_FN(vkGetPhysicalDeviceSurfaceFormatsKHR), 0 },
    { "vkGetPhysicalDeviceSurfacePresentModesKHR", VFL_VK_FN(vkGetPhysicalDeviceSurfacePresentModesKHR), 0 },
    { "vkCreateSwapchainKHR",              VFL_VK_FN(vkCreateSwapchainKHR),              0 },
    { "vkDestroySwapchainKHR",             VFL_VK_FN(vkDestroySwapchainKHR),             0 },
    { "vkGetSwapchainImagesKHR",           VFL_VK_FN(vkGetSwapchainImagesKHR),           0 },
    { "vkAcquireNextImageKHR",             VFL_VK_FN(vkAcquireNextImageKHR),             0 },
    { "vkQueuePresentKHR",                 VFL_VK_FN(vkQueuePresentKHR),                 0 },
    { "vkGetPhysicalDeviceExternalBufferProperties", VFL_VK_FN(vkGetPhysicalDeviceExternalBufferProperties), 0 },
    { "vkGetMemoryFdPropertiesKHR",        VFL_VK_FN(vkGetMemoryFdPropertiesKHR),        0 },
    { "vkImportMemoryFdKHR",               VFL_VK_FN(vkImportMemoryFdKHR),               0 },
    { "vkGetMemoryFdKHR",                  VFL_VK_FN(vkGetMemoryFdKHR),                  0 },
    { "vkGetImageDrmFormatModifierPropertiesEXT", VFL_VK_FN(vkGetImageDrmFormatModifierPropertiesEXT), 0 },
    { "vkGetSemaphoreFdKHR",               VFL_VK_FN(vkGetSemaphoreFdKHR),                0 },
    { "vkImportSemaphoreFdKHR",            VFL_VK_FN(vkImportSemaphoreFdKHR),             0 },
};

/* 查询 host (MoltenVK) 是否实现指定函数：避免把不存在的扩展函数暴露给 zink。
 * Mesa 的 vk_device_uncompacted_dispatch_table_load 会无条件加载所有函数指针，
 * 若我们返回非空 stub，zink 会误以为支持 VK_EXT_shader_object 等扩展并调用，
 * 最终在 MoltenVK 内部崩溃。 */
static int vfl_vk_host_has_proc(const char *name) {
    if (!name) return 0;
    uint8_t buf[256];
    uint32_t len = (uint32_t)strlen(name) + 1;
    if (len > sizeof(buf)) return 0;
    memcpy(buf, name, len);
    return vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_GEN_LOOKUP), buf, len, NULL, NULL) == 0;
}

static void *lookup(const VFLVkEntry *table, size_t count, const char *name) {
    if (!name) return NULL;
    for (size_t i = 0; i < count; ++i)
        if (strcmp(table[i].name, name) == 0)
            return table[i].fn;
    /* 生成的函数（core + Zink 需要的扩展）：仅当 host 真正实现时才暴露 */
    for (uint32_t i = 0; i < g_vk_gen_entry_count; ++i)
        if (strcmp(g_vk_gen_entries[i].name, name) == 0)
            return vfl_vk_host_has_proc(name) ? g_vk_gen_entries[i].fn : NULL;
    /* 扩展别名（vkCmdBeginRenderingKHR → vkCmdBeginRendering） */
    for (uint32_t i = 0; i < g_vk_alias_count; ++i) {
        if (strcmp(g_vk_aliases[i].alias, name) == 0) {
            for (uint32_t j = 0; j < g_vk_gen_entry_count; ++j)
                if (strcmp(g_vk_gen_entries[j].name, g_vk_aliases[i].target) == 0)
                    return vfl_vk_host_has_proc(g_vk_aliases[i].target) ? g_vk_gen_entries[j].fn : NULL;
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

/* ---- DRM dumb buffer 导出（virtio-gpu 能导入的 GEM 对象） ---- */
struct vfl_drm_create_dumb { uint32_t height, width, bpp, flags, handle, pitch; uint64_t size; };
struct vfl_drm_map_dumb { uint32_t handle, pad; uint64_t offset; };
struct vfl_drm_prime_handle { uint32_t handle, flags; int32_t fd; };
#define VFL_DRM_IOWR(nr, type) _IOWR('d', nr, type)
#define VFL_DRM_IOCTL_MODE_CREATE_DUMB VFL_DRM_IOWR(0xB2, struct vfl_drm_create_dumb)
#define VFL_DRM_IOCTL_MODE_MAP_DUMB VFL_DRM_IOWR(0xB3, struct vfl_drm_map_dumb)
#define VFL_DRM_IOCTL_PRIME_HANDLE_TO_FD VFL_DRM_IOWR(0x2D, struct vfl_drm_prime_handle)

typedef struct VflImgInfo { uint64_t image; uint32_t width, height; } VflImgInfo;
static VflImgInfo g_vfl_img_info[64];
typedef struct VflBindInfo { uint64_t image; uint64_t memory; } VflBindInfo;
static VflBindInfo g_vfl_bind[64];
typedef struct VflDumbExp { uint64_t mem; uint64_t device; void *map; uint64_t size; uint32_t pitch, width, height; } VflDumbExp;
static VflDumbExp g_vfl_dumb[32];

static void vfl_img_info_put(uint64_t img, uint32_t w, uint32_t h) {
    for (int i = 0; i < 64; ++i)
        if (g_vfl_img_info[i].image == 0 || g_vfl_img_info[i].image == img) {
            g_vfl_img_info[i].image = img;
            g_vfl_img_info[i].width = w;
            g_vfl_img_info[i].height = h;
            return;
        }
}

static int vfl_img_info_get(uint64_t img, uint32_t *w, uint32_t *h) {
    for (int i = 0; i < 64; ++i)
        if (g_vfl_img_info[i].image == img) { *w = g_vfl_img_info[i].width; *h = g_vfl_img_info[i].height; return 1; }
    return 0;
}

static void vfl_bind_put(uint64_t img, uint64_t mem) {
    for (int i = 0; i < 64; ++i)
        if (g_vfl_bind[i].image == 0 || g_vfl_bind[i].image == img) {
            g_vfl_bind[i].image = img;
            g_vfl_bind[i].memory = mem;
            return;
        }
}

static uint64_t vfl_mem_to_image(uint64_t mem) {
    for (int i = 0; i < 64; ++i)
        if (g_vfl_bind[i].memory == mem) return g_vfl_bind[i].image;
    return 0;
}

static int vfl_drm_dumb_export(uint32_t width, uint32_t height, void **out_map, uint32_t *out_pitch) {
    int fd = open("/dev/dri/card0", O_RDWR);
    if (fd < 0) fd = open("/dev/dri/renderD128", O_RDWR);
    if (fd < 0) return -1;
    struct vfl_drm_create_dumb c;
    memset(&c, 0, sizeof(c));
    c.width = width; c.height = height; c.bpp = 32;
    if (ioctl(fd, VFL_DRM_IOCTL_MODE_CREATE_DUMB, &c) != 0) { close(fd); return -1; }
    struct vfl_drm_map_dumb m;
    memset(&m, 0, sizeof(m));
    m.handle = c.handle;
    void *map = MAP_FAILED;
    if (ioctl(fd, VFL_DRM_IOCTL_MODE_MAP_DUMB, &m) == 0)
        map = mmap(NULL, c.size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, (off_t)m.offset);
    struct vfl_drm_prime_handle p;
    memset(&p, 0, sizeof(p));
    p.handle = c.handle;
    p.fd = -1;
    if (ioctl(fd, VFL_DRM_IOCTL_PRIME_HANDLE_TO_FD, &p) != 0 || p.fd < 0) {
        if (map != MAP_FAILED) munmap(map, c.size);
        close(fd);
        return -1;
    }
    close(fd);
    *out_map = (map == MAP_FAILED) ? NULL : map;
    *out_pitch = c.pitch;
    return p.fd;
}

/* memfd → udmabuf（真正的 dma-buf），失败返回 -1 */
struct vfl_udmabuf_create { uint32_t memfd; uint32_t flags; uint64_t offset; uint64_t size; };
#ifndef UDMABUF_CREATE
#define UDMABUF_CREATE _IOW('u', 0x42, struct vfl_udmabuf_create)
#endif
static int vfl_memfd_to_udmabuf(int memfd, uint64_t size) {
    int dev = open("/dev/udmabuf", O_RDWR);
    if (dev < 0) return -1;
    struct vfl_udmabuf_create c;
    memset(&c, 0, sizeof(c));
    c.memfd = (uint32_t)memfd;
    c.size = size;
    int fd = ioctl(dev, UDMABUF_CREATE, &c);
    close(dev);
    return fd;
}

/* image → drm format modifier 记录（vkGetImageDrmFormatModifierPropertiesEXT 用） */
typedef struct VflImgMod { uint64_t image; uint64_t modifier; } VflImgMod;
static VflImgMod g_vfl_img_mod[64];

static void vfl_img_mod_put(uint64_t img, uint64_t mod) {
    for (int i = 0; i < 64; ++i)
        if (g_vfl_img_mod[i].image == 0 || g_vfl_img_mod[i].image == img) {
            g_vfl_img_mod[i].image = img;
            g_vfl_img_mod[i].modifier = mod;
            return;
        }
}

static uint64_t vfl_img_mod_get(uint64_t img) {
    for (int i = 0; i < 64; ++i)
        if (g_vfl_img_mod[i].image == img) return g_vfl_img_mod[i].modifier;
    return 0;   /* DRM_FORMAT_MOD_LINEAR */
}

/* ==================== 外部内存（dma-buf / fd）模拟 ==================== */
typedef struct VflExtMem {
    uint64_t mem;
    uint64_t device;
    void *map;
    uint64_t size;
    int fd;
} VflExtMem;
static VflExtMem g_vfl_extmem[32];

VkResult VKAPI vkGetPhysicalDeviceExternalBufferProperties(
        VkPhysicalDevice physicalDevice,
        const VkPhysicalDeviceExternalBufferInfo *pExternalBufferInfo,
        VkExternalBufferProperties *pExternalBufferProperties) {
    (void)physicalDevice; (void)pExternalBufferInfo;
    if (!pExternalBufferProperties) return VK_ERROR_OUT_OF_HOST_MEMORY;
    pExternalBufferProperties->externalMemoryProperties.externalMemoryFeatures = 0x1 | 0x2 | 0x4;
    pExternalBufferProperties->externalMemoryProperties.exportFromImportedHandleTypes = 0x1 | 0x200;
    pExternalBufferProperties->externalMemoryProperties.compatibleHandleTypes = 0x1 | 0x200;
    pExternalBufferProperties->externalMemoryProperties.dedicatedOnly = VK_FALSE;
    return VK_SUCCESS;
}

VkResult VKAPI vkGetMemoryFdPropertiesKHR(VkDevice device, uint32_t handleType, int fd,
                                          VkMemoryFdPropertiesKHR *pMemoryFdProperties) {
    (void)device; (void)handleType; (void)fd;
    if (!pMemoryFdProperties) return VK_ERROR_OUT_OF_HOST_MEMORY;
    pMemoryFdProperties->memoryTypeBits = 0xFFFFFFFFu;
    return VK_SUCCESS;
}

static VkResult vfl_extmem_import(VkDevice device, int fd, VkDeviceMemory *pMemory) {
    if (!pMemory) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (fd < 0) return VK_ERROR_INVALID_EXTERNAL_HANDLE;
    struct stat st;
    if (fstat(fd, &st) != 0 || st.st_size <= 0) return VK_ERROR_INVALID_EXTERNAL_HANDLE;
    uint64_t size = (uint64_t)st.st_size;
    void *map = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) return VK_ERROR_INVALID_EXTERNAL_HANDLE;
    VkPhysicalDeviceMemoryProperties mp;
    memset(&mp, 0, sizeof(mp));
    if (g_vfl_pd) {
        extern void vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice, VkPhysicalDeviceMemoryProperties *);
        vkGetPhysicalDeviceMemoryProperties(g_vfl_pd, &mp);
    }
    uint32_t mt = 0;
    for (uint32_t i = 0; i < mp.memoryTypeCount && i < 32; ++i)
        if ((mp.memoryTypes[i].propertyFlags & 0x6) == 0x6) { mt = i; break; }
    VkMemoryAllocateInfo mai;
    memset(&mai, 0, sizeof(mai));
    mai.sType = 5;
    mai.allocationSize = size;
    mai.memoryTypeIndex = mt;
    VkDeviceMemory mem = 0;
    VkResult r = vkAllocateMemory(device, &mai, NULL, &mem);
    if (r != VK_SUCCESS) { munmap(map, size); return r; }
    void *ptr = NULL;
    if (vkMapMemory(device, mem, 0, size, 0, &ptr) == VK_SUCCESS && ptr) {
        memcpy(ptr, map, size);
        vkUnmapMemory(device, mem);
    }
    for (int i = 0; i < 32; ++i)
        if (g_vfl_extmem[i].mem == 0) {
            g_vfl_extmem[i].mem = mem;
            g_vfl_extmem[i].device = device;
            g_vfl_extmem[i].map = map;
            g_vfl_extmem[i].size = size;
            g_vfl_extmem[i].fd = fd;
            break;
        }
    *pMemory = mem;
    return VK_SUCCESS;
}

VkResult VKAPI vkImportMemoryFdKHR(VkDevice device,
                                   const VkImportMemoryFdInfoKHR *pImportMemoryFdInfo,
                                   VkDeviceMemory *pMemory) {
    if (!pImportMemoryFdInfo) return VK_ERROR_OUT_OF_HOST_MEMORY;
    return vfl_extmem_import(device, pImportMemoryFdInfo->fd, pMemory);
}

VkResult VKAPI vkGetImageDrmFormatModifierPropertiesEXT(
        VkDevice device, VkImage image,
        VkImageDrmFormatModifierPropertiesEXT *pProperties) {
    (void)device;
    if (!pProperties) return VK_ERROR_OUT_OF_HOST_MEMORY;
    pProperties->drmFormatModifier = vfl_img_mod_get((uint64_t)image);
    return VK_SUCCESS;
}

/* 模拟 sync_file：返回一个已可读的 pipe 读端（进程内有效 fd，guest 可安全 close） */
VkResult VKAPI vkGetSemaphoreFdKHR(VkDevice device, const VkSemaphoreGetFdInfoKHR *pGetFdInfo, int *pFd) {
    (void)device; (void)pGetFdInfo;
    if (!pFd) return VK_ERROR_OUT_OF_HOST_MEMORY;
    int fds[2];
    if (pipe(fds) != 0) { *pFd = -1; return VK_ERROR_OUT_OF_HOST_MEMORY; }
    char b = 1;
    (void)!write(fds[1], &b, 1);
    close(fds[1]);
    *pFd = fds[0];
    return VK_SUCCESS;
}

VkResult VKAPI vkImportSemaphoreFdKHR(VkDevice device, const VkImportSemaphoreFdInfoKHR *pImport) {
    (void)device;
    if (!pImport) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (pImport->fd >= 0) close(pImport->fd);
    /* 通知 host：这个信号量视为已 signal，vkQueueSubmit 跳过它的等待 */
    uint8_t payload[8];
    put_u64(payload, (uint64_t)pImport->semaphore);
    int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_NOTE_EMULATED_SEM), payload, 8, NULL, NULL);
    return st == 0 ? VK_SUCCESS : VK_ERROR_OUT_OF_HOST_MEMORY;
}

VkResult VKAPI vkGetMemoryFdKHR(VkDevice device, const VkMemoryGetFdInfoKHR *pGetFdInfo, int *pFd) {
    if (!pGetFdInfo || !pFd) return VK_ERROR_OUT_OF_HOST_MEMORY;
    { FILE *_l = fopen("/tmp/vflmem.log", "a"); if (_l) { fprintf(_l, "GetFd mem=%llu size=%llu img=%llu\n", (unsigned long long)pGetFdInfo->memory, (unsigned long long)vfl_mem_size_get((uint64_t)pGetFdInfo->memory), (unsigned long long)vfl_mem_to_image((uint64_t)pGetFdInfo->memory)); fclose(_l); } }
    uint64_t mem = vfl_vk_unwrap_memory((uint64_t)pGetFdInfo->memory);
    uint64_t size = vfl_mem_size_get(mem);
    if (!size) size = 4096;
    /* 若内存绑定到 image：用 DRM dumb buffer（virtio-gpu GEM）导出，drmPrimeFDToHandle 可用 */
    {
        uint64_t img = vfl_mem_to_image(mem);
        uint32_t w = 0, h = 0;
        if (img && vfl_img_info_get(img, &w, &h) && w && h) {
            void *dmap = NULL;
            uint32_t pitch = 0;
            int dfd = vfl_drm_dumb_export(w, h, &dmap, &pitch);
            { FILE *_l = fopen("/tmp/vflmem.log", "a"); if (_l) { fprintf(_l, "  dumb %ux%u dfd=%d\n", w, h, dfd); fclose(_l); } }
            if (dfd >= 0) {
                if (dmap) {
                    void *ptr = NULL;
                    if (vkMapMemory(device, mem, 0, size, 0, &ptr) == VK_SUCCESS && ptr) {
                        uint32_t row = w * 4;
                        uint32_t copy = row < pitch ? row : pitch;
                        for (uint32_t y = 0; y < h; ++y) {
                            uint64_t src = (uint64_t)y * row;
                            uint64_t dst = (uint64_t)y * pitch;
                            if (src + copy <= size && dst + copy <= size)
                                memcpy((uint8_t *)dmap + dst, (const uint8_t *)ptr + src, copy);
                        }
                        vkUnmapMemory(device, mem);
                    }
                    for (int i = 0; i < 32; ++i)
                        if (g_vfl_dumb[i].mem == 0 || g_vfl_dumb[i].mem == mem) {
                            g_vfl_dumb[i].mem = mem;
                            g_vfl_dumb[i].device = device;
                            g_vfl_dumb[i].map = dmap;
                            g_vfl_dumb[i].size = size;
                            g_vfl_dumb[i].pitch = pitch;
                            g_vfl_dumb[i].width = w;
                            g_vfl_dumb[i].height = h;
                            break;
                        }
                }
                *pFd = dfd;
                return VK_SUCCESS;
            }
        }
    }
    { FILE *_l = fopen("/tmp/vflmem.log", "a"); if (_l) { fprintf(_l, "  FALLBACK memfd\n"); fclose(_l); } }
    int fd = (int)syscall(SYS_memfd_create, "vfl-mem", 0);
    if (fd < 0) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (ftruncate(fd, (off_t)size) != 0) { close(fd); return VK_ERROR_OUT_OF_HOST_MEMORY; }
    void *map = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map != MAP_FAILED) {
        void *ptr = NULL;
        if (vkMapMemory(device, mem, 0, size, 0, &ptr) == VK_SUCCESS && ptr) {
            memcpy(map, ptr, size);
            vkUnmapMemory(device, mem);
        }
        munmap(map, size);
    }
    /* 封住 memfd 让 udmabuf 能接受，再转成 dma-buf fd */
    fcntl(fd, F_ADD_SEALS, F_SEAL_SHRINK);
    int dmabuf = vfl_memfd_to_udmabuf(fd, size);
    if (dmabuf >= 0) {
        close(fd);
        *pFd = dmabuf;
    } else {
        *pFd = fd;
    }
    return VK_SUCCESS;
}

/* 渲染完成后把 host 内存内容同步回导入的 dma-buf/fd 映射 */
static void vfl_extmem_flush(void) {
    for (int i = 0; i < 32; ++i) {
        if (!g_vfl_dumb[i].mem || !g_vfl_dumb[i].map) continue;
        void *ptr = NULL;
        if (vkMapMemory(g_vfl_dumb[i].device, g_vfl_dumb[i].mem, 0, g_vfl_dumb[i].size, 0, &ptr) == VK_SUCCESS && ptr) {
            uint32_t row = g_vfl_dumb[i].width * 4;
            uint32_t copy = row < g_vfl_dumb[i].pitch ? row : g_vfl_dumb[i].pitch;
            for (uint32_t y = 0; y < g_vfl_dumb[i].height; ++y) {
                uint64_t src = (uint64_t)y * row;
                uint64_t dst = (uint64_t)y * g_vfl_dumb[i].pitch;
                if (src + copy <= g_vfl_dumb[i].size && dst + copy <= g_vfl_dumb[i].size)
                    memcpy((uint8_t *)g_vfl_dumb[i].map + dst, (const uint8_t *)ptr + src, copy);
            }
            vkUnmapMemory(g_vfl_dumb[i].device, g_vfl_dumb[i].mem);
        }
    }
    for (int i = 0; i < 32; ++i) {
        if (!g_vfl_extmem[i].mem || !g_vfl_extmem[i].map) continue;
        void *ptr = NULL;
        if (vkMapMemory(g_vfl_extmem[i].device, g_vfl_extmem[i].mem, 0, g_vfl_extmem[i].size, 0, &ptr) == VK_SUCCESS && ptr) {
            memcpy(g_vfl_extmem[i].map, ptr, g_vfl_extmem[i].size);
            vkUnmapMemory(g_vfl_extmem[i].device, g_vfl_extmem[i].mem);
        }
    }
}

/* ==================== 虚拟 WSI（X11 surface + swapchain + present） ==================== */
typedef struct VflSurface {
    void *dpy;
    unsigned long win;
    int is_xcb;
    uint32_t width, height;
} VflSurface;

typedef struct VflSwapchain {
    uint64_t device;
    uint64_t surface;
    uint64_t images[8];
    uint64_t mems[8];
    uint32_t count;
    uint32_t format;
    uint32_t width, height;
    uint32_t next;
    int used;
} VflSwapchain;

static VflSwapchain g_vfl_sw[8];
static void *g_x11lib;

static void *x11_sym(const char *n) {
    if (!g_x11lib) g_x11lib = dlopen("libX11.so.6", RTLD_NOW | RTLD_GLOBAL);
    return g_x11lib ? dlsym(g_x11lib, n) : NULL;
}

VkResult VKAPI vkCreateXlibSurfaceKHR(VkInstance instance,
                                      const VkXlibSurfaceCreateInfoKHR *pCreateInfo,
                                      const void *pAllocator, VkSurfaceKHR *pSurface) {
    (void)instance; (void)pAllocator;
    if (!pCreateInfo || !pSurface) return VK_ERROR_OUT_OF_HOST_MEMORY;
    VflSurface *sf = (VflSurface *)calloc(1, sizeof(VflSurface));
    if (!sf) return VK_ERROR_OUT_OF_HOST_MEMORY;
    sf->dpy = pCreateInfo->dpy;
    sf->win = pCreateInfo->window;
    sf->width = 1600; sf->height = 1200;
    typedef int (*PFN_XGetGeometry)(void *, unsigned long, unsigned long *, int *, int *,
                                    unsigned *, unsigned *, unsigned *, unsigned *);
    PFN_XGetGeometry fg = (PFN_XGetGeometry)x11_sym("XGetGeometry");
    if (fg && sf->dpy) {
        unsigned long root = 0; int x = 0, y = 0;
        unsigned w = 0, h = 0, bw = 0, depth = 0;
        if (fg(sf->dpy, sf->win, &root, &x, &y, &w, &h, &bw, &depth) && w && h) {
            sf->width = w; sf->height = h;
        }
    }
    *pSurface = (VkSurfaceKHR)(uintptr_t)sf;
    return VK_SUCCESS;
}

VkResult VKAPI vkCreateXcbSurfaceKHR(VkInstance instance,
                                     const VkXcbSurfaceCreateInfoKHR *pCreateInfo,
                                     const void *pAllocator, VkSurfaceKHR *pSurface) {
    (void)instance; (void)pAllocator;
    if (!pCreateInfo || !pSurface) return VK_ERROR_OUT_OF_HOST_MEMORY;
    VflSurface *sf = (VflSurface *)calloc(1, sizeof(VflSurface));
    if (!sf) return VK_ERROR_OUT_OF_HOST_MEMORY;
    sf->dpy = pCreateInfo->connection;
    sf->win = pCreateInfo->window;
    sf->is_xcb = 1;
    sf->width = 1600; sf->height = 1200;
    *pSurface = (VkSurfaceKHR)(uintptr_t)sf;
    return VK_SUCCESS;
}

void VKAPI vkDestroySurfaceKHR(VkInstance instance, VkSurfaceKHR surface, const void *pAllocator) {
    (void)instance; (void)pAllocator;
    VflSurface *sf = (VflSurface *)(uintptr_t)surface;
    if (sf) free(sf);
}

VkResult VKAPI vkGetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice pd, uint32_t qfi,
                                                    VkSurfaceKHR surface, VkBool32 *pSupported) {
    (void)pd; (void)qfi; (void)surface;
    if (!pSupported) return VK_ERROR_OUT_OF_HOST_MEMORY;
    *pSupported = VK_TRUE;
    return VK_SUCCESS;
}

VkResult VKAPI vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice pd, VkSurfaceKHR surface,
                                                         VkSurfaceCapabilitiesKHR *caps) {
    (void)pd;
    if (!caps) return VK_ERROR_OUT_OF_HOST_MEMORY;
    VflSurface *sf = (VflSurface *)(uintptr_t)surface;
    memset(caps, 0, sizeof(*caps));
    caps->minImageCount = 2;
    caps->maxImageCount = 8;
    caps->currentExtent.width = sf ? sf->width : 1600;
    caps->currentExtent.height = sf ? sf->height : 1200;
    caps->minImageExtent.width = 1; caps->minImageExtent.height = 1;
    caps->maxImageExtent.width = 4096; caps->maxImageExtent.height = 4096;
    caps->maxImageArrayLayers = 1;
    caps->supportedTransforms = 1;
    caps->currentTransform = 1;
    caps->supportedCompositeAlpha = 1;
    caps->supportedUsageFlags = 0x1 | 0x2 | 0x4 | 0x10;
    return VK_SUCCESS;
}

VkResult VKAPI vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice pd, VkSurfaceKHR surface,
                                                    uint32_t *pCount, VkSurfaceFormatKHR *pFormats) {
    (void)pd; (void)surface;
    if (!pCount) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (!pFormats) { *pCount = 2; return VK_SUCCESS; }
    if (*pCount < 1) { *pCount = 2; return VK_INCOMPLETE; }
    pFormats[0].format = 44; pFormats[0].colorSpace = 0;   /* B8G8R8A8_UNORM */
    if (*pCount >= 2) {
        pFormats[1].format = 37; pFormats[1].colorSpace = 0;  /* R8G8B8A8_UNORM */
        *pCount = 2;
    } else {
        *pCount = 1;
    }
    return VK_SUCCESS;
}

VkResult VKAPI vkGetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice pd, VkSurfaceKHR surface,
                                                         uint32_t *pCount, VkPresentModeKHR *pModes) {
    (void)pd; (void)surface;
    if (!pCount) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (!pModes) { *pCount = 1; return VK_SUCCESS; }
    if (*pCount < 1) { *pCount = 1; return VK_INCOMPLETE; }
    pModes[0] = VK_PRESENT_MODE_FIFO_KHR;
    *pCount = 1;
    return VK_SUCCESS;
}

VkResult VKAPI vkCreateSwapchainKHR(VkDevice device, const VkSwapchainCreateInfoKHR *ci,
                                    const void *pAllocator, VkSwapchainKHR *pSwapchain) {
    (void)pAllocator;
    if (!ci || !pSwapchain) return VK_ERROR_OUT_OF_HOST_MEMORY;
    VflSwapchain *sc = NULL;
    for (int i = 0; i < 8; ++i)
        if (!g_vfl_sw[i].used) { sc = &g_vfl_sw[i]; break; }
    if (!sc) return VK_ERROR_TOO_MANY_OBJECTS;
    memset(sc, 0, sizeof(*sc));
    sc->device = device;
    sc->surface = ci->surface;
    sc->format = ci->imageFormat;
    sc->width = ci->imageExtent.width;
    sc->height = ci->imageExtent.height;
    if (!sc->width) sc->width = 1600;
    if (!sc->height) sc->height = 1200;
    uint32_t n = ci->minImageCount;
    if (n < 2) n = 2;
    if (n > 8) n = 8;
    VkPhysicalDeviceMemoryProperties mp;
    memset(&mp, 0, sizeof(mp));
    if (g_vfl_pd) {
        /* 块内声明：避免生成器把手写检测误判为已实现（顶层声明会被匹配） */
        extern void vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice,
                                                       VkPhysicalDeviceMemoryProperties *);
        vkGetPhysicalDeviceMemoryProperties(g_vfl_pd, &mp);
    }
    for (uint32_t i = 0; i < n; ++i) {
        VkImageCreateInfo ici;
        memset(&ici, 0, sizeof(ici));
        ici.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        ici.imageType = VK_IMAGE_TYPE_2D;
        ici.format = (VkFormat)ci->imageFormat;
        ici.extent.width = sc->width;
        ici.extent.height = sc->height;
        ici.extent.depth = 1;
        ici.mipLevels = 1;
        ici.arrayLayers = 1;
        ici.samples = 1;
        ici.tiling = VK_IMAGE_TILING_OPTIMAL;
        ici.usage = ci->imageUsage ? ci->imageUsage : (0x1 | 0x10);
        ici.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        ici.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        VkImage img = 0;
        if (vkCreateImage(device, &ici, NULL, &img) != VK_SUCCESS)
            return VK_ERROR_OUT_OF_HOST_MEMORY;
        VkMemoryRequirements req;
        memset(&req, 0, sizeof(req));
        vkGetImageMemoryRequirements(device, img, &req);
        uint32_t mt = UINT32_MAX;
        for (uint32_t j = 0; j < mp.memoryTypeCount && j < 32; ++j) {
            if (!(req.memoryTypeBits & (1u << j))) continue;
            if (mp.memoryTypes[j].propertyFlags & 0x1) { mt = j; break; }
        }
        if (mt == UINT32_MAX)
            for (uint32_t j = 0; j < mp.memoryTypeCount && j < 32; ++j)
                if (req.memoryTypeBits & (1u << j)) { mt = j; break; }
        if (mt == UINT32_MAX) return VK_ERROR_OUT_OF_DEVICE_MEMORY;
        VkMemoryAllocateInfo mai;
        memset(&mai, 0, sizeof(mai));
        mai.sType = 5;
        mai.allocationSize = req.size;
        mai.memoryTypeIndex = mt;
        VkDeviceMemory mem = 0;
        if (vkAllocateMemory(device, &mai, NULL, &mem) != VK_SUCCESS)
            return VK_ERROR_OUT_OF_DEVICE_MEMORY;
        vkBindImageMemory(device, img, mem, 0);
        sc->images[sc->count] = img;
        sc->mems[sc->count] = mem;
        sc->count++;
    }
    sc->used = 1;
    *pSwapchain = (VkSwapchainKHR)(uintptr_t)sc;
    return VK_SUCCESS;
}

void VKAPI vkDestroySwapchainKHR(VkDevice device, VkSwapchainKHR swapchain, const void *pAllocator) {
    (void)device; (void)pAllocator;
    VflSwapchain *sc = (VflSwapchain *)(uintptr_t)swapchain;
    if (sc) memset(sc, 0, sizeof(*sc));
}

VkResult VKAPI vkGetSwapchainImagesKHR(VkDevice device, VkSwapchainKHR swapchain,
                                       uint32_t *pCount, VkImage *pImages) {
    (void)device;
    VflSwapchain *sc = (VflSwapchain *)(uintptr_t)swapchain;
    if (!sc || !pCount) return VK_ERROR_OUT_OF_HOST_MEMORY;
    if (!pImages) { *pCount = sc->count; return VK_SUCCESS; }
    uint32_t n = *pCount < sc->count ? *pCount : sc->count;
    for (uint32_t i = 0; i < n; ++i) pImages[i] = (VkImage)sc->images[i];
    *pCount = n;
    return n < sc->count ? VK_INCOMPLETE : VK_SUCCESS;
}

VkResult VKAPI vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout,
                                     VkSemaphore semaphore, VkFence fence, uint32_t *pImageIndex) {
    (void)timeout; (void)fence;
    VflSwapchain *sc = (VflSwapchain *)(uintptr_t)swapchain;
    if (!sc || !sc->used || !pImageIndex) return VK_ERROR_OUT_OF_HOST_MEMORY;
    *pImageIndex = sc->next % sc->count;
    sc->next = (sc->next + 1) % sc->count;
    if (semaphore) {
        VkQueue q = 0;
        vkGetDeviceQueue(device, 0, 0, &q);
        if (q) {
            VkSubmitInfo si;
            memset(&si, 0, sizeof(si));
            si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            si.signalSemaphoreCount = 1;
            si.pSignalSemaphores = &semaphore;
            vkQueueSubmit(q, 1, &si, 0);
        }
    }
    return VK_SUCCESS;
}

VkResult VKAPI vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR *pi) {
    if (!pi) return VK_ERROR_OUT_OF_HOST_MEMORY;
    for (uint32_t i = 0; i < pi->swapchainCount; ++i) {
        VflSwapchain *sc = (VflSwapchain *)(uintptr_t)pi->pSwapchains[i];
        if (!sc || !sc->used) continue;
        uint32_t idx = pi->pImageIndices ? pi->pImageIndices[i] : 0;
        if (idx >= sc->count) idx = 0;
        vkQueueWaitIdle(queue);
        uint32_t w = sc->width, h = sc->height;
        uint32_t need = w * h * 4;
        uint8_t *buf = (uint8_t *)malloc(need);
        if (!buf) continue;
        uint8_t payload[24];
        put_u64(payload, sc->images[idx]);
        int32_t rx = 0, ry = 0;
        memcpy(payload + 8, &rx, 4);
        memcpy(payload + 12, &ry, 4);
        memcpy(payload + 16, &w, 4);
        memcpy(payload + 20, &h, 4);
        uint32_t rlen = need;
        int st = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_READ_PIXELS), payload, 24, buf, &rlen);
        if (st == 0 && rlen == need) {
            VflSurface *sf = (VflSurface *)(uintptr_t)sc->surface;
            if (sf && sf->dpy && !sf->is_xcb) {
                typedef void *(*PFN_XCreateGC)(void *, unsigned long, unsigned long, void *);
                typedef int (*PFN_XPutImage)(void *, unsigned long, void *, void *, int, int, int, int, unsigned, unsigned);
                typedef void *(*PFN_XCreateImage)(void *, void *, unsigned, int, int, void *, unsigned, unsigned, int, int);
                typedef int (*PFN_XDefaultScreen)(void *);
                typedef void *(*PFN_XDefaultVisual)(void *, int);
                typedef int (*PFN_XDefaultDepth)(void *, int);
                typedef int (*PFN_XFlush)(void *);
                typedef int (*PFN_XFreeGC)(void *, void *);
                typedef int (*PFN_XDestroyImage)(void *);
                PFN_XCreateGC fgc = (PFN_XCreateGC)x11_sym("XCreateGC");
                PFN_XPutImage fput = (PFN_XPutImage)x11_sym("XPutImage");
                PFN_XCreateImage fimg = (PFN_XCreateImage)x11_sym("XCreateImage");
                PFN_XDefaultScreen fscr = (PFN_XDefaultScreen)x11_sym("XDefaultScreen");
                PFN_XDefaultVisual fvis = (PFN_XDefaultVisual)x11_sym("XDefaultVisual");
                PFN_XDefaultDepth fdep = (PFN_XDefaultDepth)x11_sym("XDefaultDepth");
                PFN_XFlush fflush_ = (PFN_XFlush)x11_sym("XFlush");
                PFN_XFreeGC ffreegc = (PFN_XFreeGC)x11_sym("XFreeGC");
                PFN_XDestroyImage fdimg = (PFN_XDestroyImage)x11_sym("XDestroyImage");
                if (fgc && fput && fimg && fscr && fvis && fdep && fflush_ && fdimg) {
                    int scr = fscr(sf->dpy);
                    void *vis = fvis(sf->dpy, scr);
                    int depth = fdep(sf->dpy, scr);
                    void *img = fimg(sf->dpy, vis, (unsigned)depth, 2 /* ZPixmap */, 0,
                                     (char *)buf, w, h, 32, (int)(w * 4));
                    void *gc = fgc(sf->dpy, sf->win, 0, NULL);
                    if (img && gc) {
                        fput(sf->dpy, sf->win, gc, img, 0, 0, 0, 0, w, h);
                        fflush_(sf->dpy);
                    }
                    if (gc && ffreegc) ffreegc(sf->dpy, gc);
                    if (img) { fdimg(img); buf = NULL; }
                }
            }
        }
        if (buf) free(buf);
        if (pi->pResults) pi->pResults[i] = VK_SUCCESS;
    }
    return VK_SUCCESS;
}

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
