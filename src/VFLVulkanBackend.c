// SPDX-License-Identifier: Apache-2.0
// VFL host Vulkan 后端骨架实现（新增文件）。
//
// 尚未接入 VFLRenderServer.c：集成时只需要在 handle_request() 中加：
//   if (req->opcode >= VFL_OP_VK_BASE)
//       resp.status = VFLVulkanCall(req->opcode, params, req->payload_len, result, &rlen);
// 本文件不修改任何现有文件。
#include "VFLVulkanBackend.h"

#include "vfl_rpc_protocol.h"
#include "../guest/vfl/rpc/VFLVKGenDispatch.h"
#include "../guest/vfl/rpc/vk_gen_opcodes.h"
#include "../guest/vfl/rpc/vk_opcodes.h"
#include "../guest/vfl/rpc/vk_wire.h"
#include "../guest/vfl/rpc/vk_types_min.h"

#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

extern void (*vfl_hook_logf)(const char *fmt, ...);

/* ---- host 侧 Vulkan 动态加载（无链接期依赖） ---- */
static void *g_vklib = NULL;
static void *(*p_vkGetInstanceProcAddr)(VkInstance, const char *) = NULL;
static void *(*p_vkGetDeviceProcAddr)(VkDevice, const char *) = NULL;

#define PFN_DECLARE(name) typedef VkResult (*PFN_##name)
PFN_DECLARE(vkCreateInstance)(const VkInstanceCreateInfo *, const void *, VkInstance *);
PFN_DECLARE(vkDestroyInstance)(VkInstance, const void *);
PFN_DECLARE(vkEnumeratePhysicalDevices)(VkInstance, uint32_t *, VkPhysicalDevice *);
PFN_DECLARE(vkCreateDevice)(VkPhysicalDevice, const VkDeviceCreateInfo *, const void *, VkDevice *);
PFN_DECLARE(vkDestroyDevice)(VkDevice, const void *);
PFN_DECLARE(vkCreateImage)(VkDevice, const VkImageCreateInfo *, const void *, VkImage *);
PFN_DECLARE(vkAllocateMemory)(VkDevice, const VkMemoryAllocateInfo *, const void *, VkDeviceMemory *);
PFN_DECLARE(vkBindImageMemory)(VkDevice, VkImage, VkDeviceMemory, VkDeviceSize);
PFN_DECLARE(vkCreateCommandPool)(VkDevice, const VkCommandPoolCreateInfo *, const void *, VkCommandPool *);
PFN_DECLARE(vkAllocateCommandBuffers)(VkDevice, const VkCommandBufferAllocateInfo *, VkCommandBuffer *);
PFN_DECLARE(vkBeginCommandBuffer)(VkCommandBuffer, const VkCommandBufferBeginInfo *);
PFN_DECLARE(vkEndCommandBuffer)(VkCommandBuffer);
PFN_DECLARE(vkQueueSubmit)(VkQueue, uint32_t, const VkSubmitInfo *, VkFence);
PFN_DECLARE(vkDeviceWaitIdle)(VkDevice);
PFN_DECLARE(vkQueueWaitIdle)(VkQueue);
PFN_DECLARE(vkCreateFence)(VkDevice, const VkFenceCreateInfo *, const void *, VkFence *);
PFN_DECLARE(vkDestroyFence)(VkDevice, VkFence, const void *);
PFN_DECLARE(vkCreateBuffer)(VkDevice, const VkBufferCreateInfo *, const void *, VkBuffer *);
PFN_DECLARE(vkGetBufferMemoryRequirements)(VkDevice, VkBuffer, VkMemoryRequirements *);
PFN_DECLARE(vkBindBufferMemory)(VkDevice, VkBuffer, VkDeviceMemory, VkDeviceSize);
PFN_DECLARE(vkDestroyBuffer)(VkDevice, VkBuffer, const void *);
typedef void (*PFN_vkCmdCopyImageToBuffer)(VkCommandBuffer, VkImage, VkImageLayout,
        VkBuffer, uint32_t, const VkBufferImageCopy *);
typedef void (*PFN_vkFreeMemory)(VkDevice, VkDeviceMemory, const void *);
typedef void (*PFN_vkGetPhysicalDeviceMemoryProperties)(VkPhysicalDevice, VkPhysicalDeviceMemoryProperties *);
PFN_DECLARE(vkGetImageMemoryRequirements)(VkDevice, VkImage, VkMemoryRequirements *);
typedef void (*PFN_vkDestroyImage)(VkDevice, VkImage, const void *);
typedef void (*PFN_vkDestroyCommandPool)(VkDevice, VkCommandPool, const void *);

typedef void (*PFN_vkGetDeviceQueue)(VkDevice, uint32_t, uint32_t, VkQueue *);
typedef void (*PFN_vkCmdPipelineBarrier)(VkCommandBuffer, VkPipelineStageFlags,
        VkPipelineStageFlags, VkDependencyFlags, uint32_t, const void *,
        uint32_t, const VkImageMemoryBarrier *);
typedef void (*PFN_vkCmdClearColorImage)(VkCommandBuffer, VkImage, VkImageLayout,
        const VkClearColorValue *, uint32_t, const VkImageSubresourceRange *);

static PFN_vkCreateInstance                 p_vkCreateInstance = NULL;
static PFN_vkDestroyInstance                p_vkDestroyInstance = NULL;
static PFN_vkEnumeratePhysicalDevices       p_vkEnumeratePhysicalDevices = NULL;
typedef VkResult (*PFN_vkEnumerateDeviceExtensionProperties)(VkPhysicalDevice, const char *, uint32_t *, VkExtensionProperties *);
static PFN_vkEnumerateDeviceExtensionProperties p_vkEnumerateDeviceExtensionProperties = NULL;
static PFN_vkCreateDevice                   p_vkCreateDevice = NULL;
static PFN_vkDestroyDevice                  p_vkDestroyDevice = NULL;
static PFN_vkGetDeviceQueue                 p_vkGetDeviceQueue = NULL;
static PFN_vkCreateImage                    p_vkCreateImage = NULL;
static PFN_vkAllocateMemory                 p_vkAllocateMemory = NULL;
static PFN_vkBindImageMemory                p_vkBindImageMemory = NULL;
static PFN_vkCreateCommandPool              p_vkCreateCommandPool = NULL;
static PFN_vkAllocateCommandBuffers         p_vkAllocateCommandBuffers = NULL;
static PFN_vkBeginCommandBuffer             p_vkBeginCommandBuffer = NULL;
static PFN_vkEndCommandBuffer               p_vkEndCommandBuffer = NULL;
static PFN_vkCmdPipelineBarrier             p_vkCmdPipelineBarrier = NULL;
static PFN_vkCmdClearColorImage             p_vkCmdClearColorImage = NULL;
static PFN_vkQueueSubmit                    p_vkQueueSubmit = NULL;
static PFN_vkDeviceWaitIdle                 p_vkDeviceWaitIdle = NULL;
static PFN_vkQueueWaitIdle                  p_vkQueueWaitIdle = NULL;
static PFN_vkCreateFence                    p_vkCreateFence = NULL;
static PFN_vkDestroyFence                   p_vkDestroyFence = NULL;
static PFN_vkCreateBuffer                   p_vkCreateBuffer = NULL;
static PFN_vkGetBufferMemoryRequirements    p_vkGetBufferMemoryRequirements = NULL;
static PFN_vkBindBufferMemory               p_vkBindBufferMemory = NULL;
static PFN_vkDestroyBuffer                  p_vkDestroyBuffer = NULL;
static PFN_vkCmdCopyImageToBuffer           p_vkCmdCopyImageToBuffer = NULL;
static PFN_vkFreeMemory                     p_vkFreeMemory = NULL;
static PFN_vkGetPhysicalDeviceMemoryProperties p_vkGetPhysicalDeviceMemoryProperties = NULL;
static PFN_vkGetImageMemoryRequirements   p_vkGetImageMemoryRequirements = NULL;
static PFN_vkDestroyImage                 p_vkDestroyImage = NULL;
static PFN_vkDestroyCommandPool           p_vkDestroyCommandPool = NULL;

static VkInstance g_instance = VK_NULL_HANDLE;
static VkPhysicalDevice g_physical = VK_NULL_HANDLE;
static VkDevice g_device = VK_NULL_HANDLE;
static int g_ready = 0;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

/* ---- guest ID → host handle 镜像表 ---- */
typedef struct VFLVkMirror {
    uint64_t id;
    uint32_t type;
    uint64_t host;
} VFLVkMirror;
#define MIRROR_CAP 65536
static VFLVkMirror g_mirror[MIRROR_CAP];

/* MoltenVK 的 host 句柄都是 arm64 用户态指针；异常值（ASCII、小整数、
 * 内核地址）一律不能传给 MoltenVK，否则会在其内部解引用时崩溃。 */
static int vfl_host_handle_ok(uint64_t h) {
    return h >= 0x10000ULL && h < 0x0001000000000000ULL;
}

static int mirror_put(uint64_t id, uint32_t type, uint64_t host) {
    if (host && !vfl_host_handle_ok(host)) {
        if (vfl_hook_logf) vfl_hook_logf("[VFL VK] mirror_put bogus host=%llu id=%llu type=%u",
            (unsigned long long)host, (unsigned long long)id, type);
        return -1;
    }
    pthread_mutex_lock(&g_lock);
    for (uint32_t i = 0; i < MIRROR_CAP; ++i) {
        if (g_mirror[i].id == 0 || g_mirror[i].id == id) {
            g_mirror[i].id = id;
            g_mirror[i].type = type;
            g_mirror[i].host = host;
            pthread_mutex_unlock(&g_lock);
            return 0;
        }
    }
    pthread_mutex_unlock(&g_lock);
    if (vfl_hook_logf) vfl_hook_logf("[VFL VK] mirror table full (id=%llu)", (unsigned long long)id);
    return -1;
}

static uint64_t mirror_get(uint64_t id, uint32_t expect_type) {
    pthread_mutex_lock(&g_lock);
    for (uint32_t i = 0; i < MIRROR_CAP; ++i) {
        if (g_mirror[i].id == id &&
            (expect_type == 0 || g_mirror[i].type == expect_type)) {
            uint64_t h = g_mirror[i].host;
            pthread_mutex_unlock(&g_lock);
            return h;
        }
    }
    pthread_mutex_unlock(&g_lock);
    return 0;
}

static void mirror_del(uint64_t id) {
    pthread_mutex_lock(&g_lock);
    for (uint32_t i = 0; i < MIRROR_CAP; ++i)
        if (g_mirror[i].id == id) memset(&g_mirror[i], 0, sizeof(g_mirror[i]));
    pthread_mutex_unlock(&g_lock);
}

void VFLVkMirrorDel(uint64_t id) { mirror_del(id); }
VkDevice VFLVkHostDevice(void) { return g_device; }
VkPhysicalDevice VFLVkHostPhysical(void) { return g_physical; }

/* 生成代码用的镜像查询 / 函数查找 */
/* 渲染错误日志：缺失函数只记一次，错误码每次都记 */
void VFLVkLogMissing(const char *name) {
    static const char *logged[128];
    static int count = 0;
    if (!name) return;
    for (int i = 0; i < count; ++i)
        if (strcmp(logged[i], name) == 0) return;
    if (count < 128) logged[count++] = name;
    if (vfl_hook_logf) vfl_hook_logf("[VFL VK] missing: %s", name);
}

/* 补 guest virtio-gpu DRM 信息：Zink 用 VkPhysicalDeviceDrmPropertiesEXT
 * 的 renderMajor/renderMinor 匹配 DRM card（virtio-gpu 226:128）。
 * MoltenVK 不知道 guest 的 DRM 设备，这里在 props2 调用后补上。 */
void VFLVkPatchDrmProps(void *pNext) {
    const uint32_t stDrm = 1000353000; /* VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRM_PROPERTIES_EXT */
    uint8_t *cur = (uint8_t *)pNext;
    while (cur) {
        uint32_t st;
        memcpy(&st, cur, 4);
        if (st == stDrm) {
            /* hasPrimary=1 hasRender=1 primaryMajor=226 primaryMinor=0
             * renderMajor=226 renderMinor=128 */
            uint32_t one = 1;
            int64_t maj = 226, pmin = 0, rmin = 128;
            /* VkPhysicalDeviceDrmPropertiesEXT: sType@0 pNext@8
             * hasPrimary@16 hasRender@20 primaryMajor@24 primaryMinor@32
             * renderMajor@40 renderMinor@48 */
            memcpy(cur + 16, &one, 4);  /* hasPrimary */
            memcpy(cur + 20, &one, 4);  /* hasRender */
            memcpy(cur + 24, &maj, 8);  /* primaryMajor */
            memcpy(cur + 32, &pmin, 8); /* primaryMinor */
            memcpy(cur + 40, &maj, 8);  /* renderMajor */
            memcpy(cur + 48, &rmin, 8); /* renderMinor */
            if (vfl_hook_logf) vfl_hook_logf("[VFL VK] DRM props patched: %lld:%lld", (long long)maj, (long long)rmin);
            return;
        }
        void *nx = NULL;
        memcpy(&nx, cur + 8, 8);
        cur = (uint8_t *)nx;
    }
}

void VFLVkLogError(const char *name, int result) {
    if (vfl_hook_logf) vfl_hook_logf("[VFL VK] %s failed: %d", name, result);
}

uint64_t VFLVkMirrorGet(uint64_t id) { return mirror_get(id, 0); }
void VFLVkMirrorPut(uint64_t id, uint64_t host) { mirror_put(id, 0, host); }

void *VFLVkGenLookup(const char *name) {
    if (!name) return NULL;
    void *f = NULL;
    if (p_vkGetDeviceProcAddr && g_device)
        f = p_vkGetDeviceProcAddr(g_device, name);
    if (!f && p_vkGetInstanceProcAddr)
        f = p_vkGetInstanceProcAddr(g_instance, name);
    /* dlsym 兜底只用于 core 1.0 函数（如 vkMapMemory）：
     * 扩展函数在 MoltenVK dylib 里可能导出符号，但对应扩展未启用时不能调用，
     * 否则 zink 会误以为支持 VK_EXT_shader_object 等扩展。 */
    if (!f && g_vklib && !strstr(name, "EXT") && !strstr(name, "KHR") &&
        !strstr(name, "NV") && !strstr(name, "AMD") && !strstr(name, "INTEL"))
        f = dlsym(g_vklib, name);
    if (!f && vfl_hook_logf)
        vfl_hook_logf("[VFL VK] lookup failed: %s (instance=%p device=%p)",
                      name, (void *)g_instance, (void *)g_device);
    return f;
}

/* ---- blob 暂存（大 payload：SPIR-V / 命令流 / 像素） ---- */
typedef struct VFLVkBlob {
    uint32_t id;
    uint8_t *data;
    uint32_t len;
    uint32_t cap;
} VFLVkBlob;
#define BLOB_CAP 256
static VFLVkBlob g_blobs[BLOB_CAP];

static VFLVkBlob *blob_find(uint32_t id) {
    for (uint32_t i = 0; i < BLOB_CAP; ++i)
        if (g_blobs[i].id == id) return &g_blobs[i];
    return NULL;
}

static uint64_t rd64(const uint8_t *p) { uint64_t v; memcpy(&v, p, 8); return v; }
static uint32_t rd32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }
static float rdflt(const uint8_t *p) { float v; memcpy(&v, p, 4); return v; }

/* vkMapMemory 影子缓冲：host 保存真实映射指针，guest 在 vkUnmapMemory 时回传数据 */
typedef struct { uint64_t mem_id; void *ptr; } VFLVkMapped;
static VFLVkMapped g_mapped[64];

typedef VkResult (*PFN_vkMapMemory)(VkDevice, VkDeviceMemory, VkDeviceSize, VkDeviceSize, uint32_t, void **);
typedef void (*PFN_vkUnmapMemory)(VkDevice, VkDeviceMemory);
static PFN_vkMapMemory p_vkMapMemory = NULL;
static PFN_vkUnmapMemory p_vkUnmapMemory = NULL;

int VFLVulkanIsReady(void) { return g_ready; }

int VFLVulkanInit(void) {
    if (g_ready) return 0;
    /* 顺序：专用 MoltenVK → ANGLE 内置 Vulkan loader → 系统 loader。
     * 历史坑：MoltenVK dylib 在 VMM 进程可能 SIGBUS；若失败可回退到
     * ANGLE 自包含 libGLESv2.dylib（状态在同一 dylib 内，避免 TLS 分裂）。 */
    static const char *candidates[] = {
        "/var/jb/var/mobile/Media/VFL/gpu/MoltenVK.framework/MoltenVK",
        "/var/jb/var/mobile/Media/VFL/gpu/angle/libGLESv2.dylib",
        "libvulkan.dylib",
        NULL
    };
    for (int i = 0; candidates[i]; ++i) {
        g_vklib = dlopen(candidates[i], RTLD_NOW | RTLD_LOCAL);
        if (g_vklib) break;
    }
    if (!g_vklib) return -1;

    p_vkGetInstanceProcAddr = (void *(*)(VkInstance, const char *))
        dlsym(g_vklib, "vkGetInstanceProcAddr");
    if (!p_vkGetInstanceProcAddr) {
        /* ANGLE 可能只导出 ICD 入口 */
        void *(*icd)(VkInstance, const char *) =
            (void *(*)(VkInstance, const char *))dlsym(g_vklib, "vk_icdGetInstanceProcAddr");
        if (icd) {
            p_vkGetInstanceProcAddr = icd;
            p_vkGetInstanceProcAddr((VkInstance)0, "vkGetInstanceProcAddr");
        }
    }
    if (!p_vkGetInstanceProcAddr) return -2;

    /* 先只加载 global 函数；instance/device 函数在 CREATE_INSTANCE/CREATE_DEVICE 后加载 */
    p_vkCreateInstance = (PFN_vkCreateInstance)p_vkGetInstanceProcAddr((VkInstance)0, "vkCreateInstance");
    p_vkDestroyInstance = (PFN_vkDestroyInstance)p_vkGetInstanceProcAddr((VkInstance)0, "vkDestroyInstance");
    p_vkEnumeratePhysicalDevices =
        (PFN_vkEnumeratePhysicalDevices)p_vkGetInstanceProcAddr((VkInstance)0, "vkEnumeratePhysicalDevices");
    if (!p_vkCreateInstance) return -3;

    g_ready = 1;
    return 0;
}

static void load_instance_procs(void) {
#define LOAD_INST(fn) p_##fn = (PFN_##fn)p_vkGetInstanceProcAddr(g_instance, #fn)
#define LOAD_INST_VOID(fn, type) p_##fn = (type)p_vkGetInstanceProcAddr(g_instance, #fn)
    LOAD_INST(vkEnumeratePhysicalDevices);
    p_vkMapMemory = (PFN_vkMapMemory)dlsym(g_vklib, "vkMapMemory");
    p_vkUnmapMemory = (PFN_vkUnmapMemory)dlsym(g_vklib, "vkUnmapMemory");
    if (vfl_hook_logf)
        vfl_hook_logf("[VFL VK] mapMemory=%p unmapMemory=%p",
                      (void *)p_vkMapMemory, (void *)p_vkUnmapMemory);
    p_vkEnumerateDeviceExtensionProperties = (PFN_vkEnumerateDeviceExtensionProperties)
        p_vkGetInstanceProcAddr(g_instance, "vkEnumerateDeviceExtensionProperties");
    LOAD_INST(vkCreateDevice);
    LOAD_INST(vkDestroyDevice);
    LOAD_INST(vkCreateImage);
    LOAD_INST(vkAllocateMemory);
    LOAD_INST(vkBindImageMemory);
    LOAD_INST(vkCreateCommandPool);
    LOAD_INST(vkAllocateCommandBuffers);
    LOAD_INST(vkBeginCommandBuffer);
    LOAD_INST(vkEndCommandBuffer);
    LOAD_INST(vkCmdPipelineBarrier);
    LOAD_INST(vkCmdClearColorImage);
    LOAD_INST(vkQueueSubmit);
    LOAD_INST(vkDeviceWaitIdle);
    LOAD_INST(vkQueueWaitIdle);
    LOAD_INST(vkCreateFence);
    LOAD_INST(vkDestroyFence);
    LOAD_INST_VOID(vkGetDeviceQueue, PFN_vkGetDeviceQueue);
    LOAD_INST(vkCreateBuffer);
    LOAD_INST(vkGetBufferMemoryRequirements);
    LOAD_INST(vkBindBufferMemory);
    LOAD_INST(vkDestroyBuffer);
    LOAD_INST_VOID(vkCmdCopyImageToBuffer, PFN_vkCmdCopyImageToBuffer);
    LOAD_INST_VOID(vkFreeMemory, PFN_vkFreeMemory);
    LOAD_INST_VOID(vkGetPhysicalDeviceMemoryProperties, PFN_vkGetPhysicalDeviceMemoryProperties);
    LOAD_INST(vkGetImageMemoryRequirements);
    LOAD_INST_VOID(vkDestroyImage, PFN_vkDestroyImage);
    LOAD_INST_VOID(vkDestroyCommandPool, PFN_vkDestroyCommandPool);
#undef LOAD_INST
#undef LOAD_INST_VOID
}

static void load_device_procs(void) {
    if (!p_vkGetDeviceProcAddr)
        p_vkGetDeviceProcAddr = (void *(*)(VkDevice, const char *))
            p_vkGetInstanceProcAddr(g_instance, "vkGetDeviceProcAddr");
    if (!p_vkGetDeviceProcAddr) return;
#define LOAD_DEV(fn) p_##fn = (PFN_##fn)p_vkGetDeviceProcAddr(g_device, #fn)
#define LOAD_DEV_VOID(fn, type) p_##fn = (type)p_vkGetDeviceProcAddr(g_device, #fn)
    LOAD_DEV(vkQueueSubmit);
    LOAD_DEV(vkDeviceWaitIdle);
    LOAD_DEV(vkQueueWaitIdle);
    LOAD_DEV(vkCreateFence);
    LOAD_DEV(vkDestroyFence);
    LOAD_DEV_VOID(vkCmdPipelineBarrier, PFN_vkCmdPipelineBarrier);
    LOAD_DEV_VOID(vkCmdClearColorImage, PFN_vkCmdClearColorImage);
#undef LOAD_DEV
#undef LOAD_DEV_VOID
}

/* ---- opcode 处理 ---- */
static int op_blob_begin(const uint8_t *p, uint32_t n) {
    if (n < 8) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    uint32_t id = rd32(p);
    VFLVkBlob *b = blob_find(id);
    if (!b) {
        for (uint32_t i = 0; i < BLOB_CAP; ++i)
            if (g_blobs[i].id == 0) { b = &g_blobs[i]; b->id = id; break; }
    }
    if (!b) return VFL_VK_STATUS_ERROR_OUT_OF_HOST_MEM;
    b->len = 0;
    return 0;
}

static int op_blob_chunk(const uint8_t *p, uint32_t n) {
    if (n < 8) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    uint32_t id = rd32(p), len = rd32(p + 4);
    VFLVkBlob *b = blob_find(id);
    if (!b || n < 8 + len) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    if (b->len + len > b->cap) {
        uint32_t cap = b->len + len + 4096;
        uint8_t *nb = (uint8_t *)realloc(b->data, cap);
        if (!nb) return VFL_VK_STATUS_ERROR_OUT_OF_HOST_MEM;
        b->data = nb; b->cap = cap;
    }
    memcpy(b->data + b->len, p + 8, len);
    b->len += len;
    return 0;
}

static int op_create_instance(const uint8_t *p, uint32_t n) {
    if (n < 16 || !p_vkCreateInstance) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t guest_id = rd64(p);
    uint32_t api = rd32(p + 8);
    uint32_t want = rd32(p + 12);
    if (api == 0) api = VK_API_VERSION_1_0;
    /* guest 请求的实例扩展：只转发 MoltenVK 真正支持的（其余静默丢弃） */
    const char *want_names[64];
    uint32_t want_n = 0;
    uint32_t off = 16;
    for (uint32_t i = 0; i < want && i < 64 && off + 4 <= n; ++i) {
        uint32_t len;
        memcpy(&len, p + off, 4); off += 4;
        if (len == 0 || len > 256 || off + len > n) break;
        want_names[want_n++] = (const char *)(p + off);
        off += len;
    }
    const char *exts[72];
    uint32_t ext_n = 0;
    /* src/VFLGPUPOC.m：iOS MoltenVK 建实例必须带 surface 扩展，否则 -9。
     * 这些扩展只在 host 内部启用，不暴露给 guest。 */
    exts[ext_n++] = "VK_KHR_surface";
    exts[ext_n++] = "VK_MVK_ios_surface";
    /* 最小头里没有 VkExtensionProperties/PFN，这里就地声明 ABI 等价类型 */
    typedef struct { char extensionName[256]; uint32_t specVersion; } VflExtProp;
    VkResult (*enum_fn)(const char *, uint32_t *, VflExtProp *) = NULL;
    if (g_vklib)
        enum_fn = (VkResult (*)(const char *, uint32_t *, VflExtProp *))
            dlsym(g_vklib, "vkEnumerateInstanceExtensionProperties");
    if (enum_fn) {
        uint32_t cnt = 0;
        VflExtProp props[256];
        if (enum_fn(NULL, &cnt, NULL) == VK_SUCCESS && cnt > 0) {
            if (cnt > 256) cnt = 256;
            if (enum_fn(NULL, &cnt, props) == VK_SUCCESS) {
                for (uint32_t i = 0; i < want_n && ext_n < 72; ++i) {
                    int dup = 0;
                    for (uint32_t j = 0; j < ext_n; ++j)
                        if (strcmp(exts[j], want_names[i]) == 0) { dup = 1; break; }
                    if (dup) continue;
                    for (uint32_t k = 0; k < cnt; ++k)
                        if (strcmp(props[k].extensionName, want_names[i]) == 0) {
                            exts[ext_n++] = want_names[i];
                            break;
                        }
                }
            }
        }
    }
    VkApplicationInfo app;
    memset(&app, 0, sizeof(app));
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.pApplicationName = "VFL-guest";
    app.apiVersion = api;
    VkInstanceCreateInfo info;
    memset(&info, 0, sizeof(info));
    info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    info.pApplicationInfo = &app;
    info.enabledExtensionCount = ext_n;
    info.ppEnabledExtensionNames = exts;
    VkInstance inst = VK_NULL_HANDLE;
    VkResult r = p_vkCreateInstance(&info, NULL, &inst);
    if (vfl_hook_logf)
        vfl_hook_logf("[VFL VK] createInstance api=%u exts=%u -> %d", api, ext_n, (int)r);
    if (r != VK_SUCCESS || inst == VK_NULL_HANDLE) return VFL_VK_STATUS_ERROR_INCOMPAT_DRIVER;
    g_instance = inst;
    load_instance_procs();
    return mirror_put(guest_id, VFL_VK_HANDLE_INSTANCE, (uint64_t)inst);
}

static int op_enum_physical_devices(const uint8_t *p, uint32_t n) {
    if (n < 24 || !p_vkEnumeratePhysicalDevices) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t inst_id = rd64(p);
    VkInstance inst = (VkInstance)mirror_get(inst_id, 0);
    if (!inst) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    uint64_t guest_pd = rd64(p + 16);
    /* 多个 guest 客户端共享同一个 host physical device：否则每个客户端
     * 拿到不同 handle，而 backend 的 g_physical/g_device 是全局的。 */
    if (g_physical != VK_NULL_HANDLE)
        return mirror_put(guest_pd, VFL_VK_HANDLE_PHYSICAL_DEV, (uint64_t)g_physical);
    uint32_t count = 0;
    VkResult r = p_vkEnumeratePhysicalDevices(inst, &count, NULL);
    if (r != VK_SUCCESS || count == 0) return VFL_VK_STATUS_ERROR_DEVICE_LOST;
    VkPhysicalDevice devs[8];
    if (count > 8) count = 8;
    r = p_vkEnumeratePhysicalDevices(inst, &count, devs);
    if (r != VK_SUCCESS) return VFL_VK_STATUS_ERROR_DEVICE_LOST;
    g_physical = devs[0];
    return mirror_put(guest_pd, VFL_VK_HANDLE_PHYSICAL_DEV, (uint64_t)g_physical);
}

static int op_enum_device_extensions(const uint8_t *p, uint32_t n,
                                     void *result, uint32_t *rlen) {
    if (n < 8 || !p_vkEnumerateDeviceExtensionProperties || !g_physical || !result || !rlen)
        return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint32_t count = 0;
    p_vkEnumerateDeviceExtensionProperties(g_physical, NULL, &count, NULL);
    if (count > 256) count = 256;
    VkExtensionProperties props[256];
    if (count > 0)
        p_vkEnumerateDeviceExtensionProperties(g_physical, NULL, &count, props);
    /* 不虚报 VK_KHR_external_memory_fd：loader 看到该扩展会包装 VkDeviceMemory，
     * 而我们的 vkMapMemory 是 ICD 直接导出的（无 loader 解包），会收到 wrapper 地址。
     * OSMesa+Zink 走无 winsys 的 zink_create_screen，不需要 dma-buf 扩展。 */
    uint8_t *out = (uint8_t *)result;
    uint32_t off = 0;
    memcpy(out + off, &count, 4); off += 4;
    uint32_t kept = 0;
    for (uint32_t i = 0; i < count; ++i) {
        const char *en = props[i].extensionName;
        /* VK_KHR_external_* 会让 loader 包装 VkDeviceMemory（而我们的 vkMapMemory
         * 是 ICD 直接导出的），OSMesa+Zink 不需要这些扩展。 */
        if (strncmp(en, "VK_KHR_external_", 16) == 0)
            continue;
        /* VK_EXT_host_image_copy 的 pHostPointer 是调用方宿主地址（guest 地址），
         * 原样转发会让 MoltenVK 读 guest 指针而崩；我们不做该扩展的转发。 */
        if (strcmp(en, "VK_EXT_host_image_copy") == 0)
            continue;
        memset(out + off, 0, 256);
        size_t len = strlen(en);
        if (len > 255) len = 255;
        memcpy(out + off, en, len);
        memcpy(out + off + 256, &props[i].specVersion, 4);
        off += 260;
        ++kept;
    }
    /* 虚拟通告：guest 侧模拟的 dma-buf 外部内存（zink DRM winsys / glamor 需要） */
    static const char *kVirtual[] = {
        "VK_KHR_external_memory_fd",
        "VK_EXT_external_memory_dma_buf",
        "VK_KHR_external_memory",
        "VK_EXT_image_drm_format_modifier",
        "VK_EXT_queue_family_foreign",
    };
    for (uint32_t i = 0; i < sizeof(kVirtual) / sizeof(kVirtual[0]); ++i) {
        if (off + 260 > VFL_VK_RESULT_LIMIT) break;
        memset(out + off, 0, 260);
        size_t len = strlen(kVirtual[i]);
        if (len > 255) len = 255;
        memcpy(out + off, kVirtual[i], len);
        uint32_t ver = 1;
        memcpy(out + off + 256, &ver, 4);
        off += 260;
        ++kept;
    }
    memcpy(out, &kept, 4);
    *rlen = off;
    return 0;
}

/* 共享 host device 已启用的扩展（多客户端复用同一 device） */
static char g_enabled_exts[256][64];
static uint32_t g_enabled_ext_n = 0;

static int op_create_device(const uint8_t *p, uint32_t n) {
    if (n < 24 || !p_vkCreateDevice) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t pd_id = rd64(p), dev_id = rd64(p + 8);
    uint32_t fam = rd32(p + 16), nqueue = rd32(p + 20);
    if (nqueue == 0) nqueue = 1;
    VkPhysicalDevice pd = (VkPhysicalDevice)mirror_get(pd_id, 0);
    if (!pd) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qinfo;
    memset(&qinfo, 0, sizeof(qinfo));
    qinfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qinfo.queueFamilyIndex = fam;
    qinfo.queueCount = nqueue;
    qinfo.pQueuePriorities = &prio;
    /* 解析 guest 传来的 features + 扩展名（32 字节头之后） */
    VkPhysicalDeviceFeatures features;
    memset(&features, 0, sizeof(features));
    int hasFeatures = 0;
    const char *exts[64];
    uint32_t extCount = 0;
    uint32_t off = 32;
    if (n >= 36) {
        hasFeatures = (int)rd32(p + off); off += 4;
        if (hasFeatures && off + 220 <= n) {
            memcpy(&features, p + off, 220); off += 220;
        }
        uint32_t wantExt = rd32(p + 24);
        for (uint32_t i = 0; i < wantExt && i < 64 && off + 4 <= n; ++i) {
            uint32_t l = rd32(p + off); off += 4;
            if (off + l > n || l == 0 || l > 255) break;
            char *nm = malloc(l + 1);
            if (!nm) break;
            memcpy(nm, p + off, l); nm[l] = 0; off += l;
            exts[extCount++] = nm;
        }
    }
    /* 只把 MoltenVK 真正支持的扩展传给底层：guest 可能请求我们虚拟通告的
     * 扩展（如 VK_KHR_external_memory_fd），原样转发会导致 vkCreateDevice 失败。 */
    const char *filtered[256];
    /* 常驻存储：filtered[] 必须指向 vkCreateDevice 返回后仍有效的字符串 */
    static char ext_pool[256][256];
    uint32_t nFiltered = 0;
    uint32_t supCount = 0;
    if (p_vkEnumerateDeviceExtensionProperties)
        p_vkEnumerateDeviceExtensionProperties(pd, NULL, &supCount, NULL);
    if (supCount > 256) supCount = 256;
    VkExtensionProperties *sup = supCount ? calloc(supCount, sizeof(VkExtensionProperties)) : NULL;
    if (sup)
        p_vkEnumerateDeviceExtensionProperties(pd, NULL, &supCount, sup);
    /* host device 在所有 guest 客户端之间共享（g_device 全局唯一）。如果只启用
     * 第一个客户端请求的扩展，后续客户端（kwin/plasmashell/应用）需要的扩展
     * 就没启用 → VFLVkGenLookup 返回 NULL、命令静默丢失。这里一次性启用
     * MoltenVK 支持的全部安全扩展，让所有客户端看到一致的能力。 */
    if (g_device == VK_NULL_HANDLE && sup) {
        for (uint32_t j = 0; j < supCount && nFiltered < 256; ++j) {
            if (strcmp(sup[j].extensionName, "VK_EXT_host_image_copy") == 0)
                continue;   /* pHostPointer 是 guest 地址，不能转发 */
            strlcpy(ext_pool[nFiltered], sup[j].extensionName, sizeof(ext_pool[0]));
            filtered[nFiltered] = ext_pool[nFiltered];
            ++nFiltered;
        }
    } else {
        for (uint32_t i = 0; i < extCount && nFiltered < 256; ++i) {
            int ok = 0;
            for (uint32_t j = 0; j < supCount; ++j)
                if (strcmp(exts[i], sup[j].extensionName) == 0) { ok = 1; break; }
            if (ok && strcmp(exts[i], "VK_EXT_host_image_copy") == 0) ok = 0;
            if (ok) {
                strlcpy(ext_pool[nFiltered], exts[i], sizeof(ext_pool[0]));
                filtered[nFiltered] = ext_pool[nFiltered];
                ++nFiltered;
            }
        }
    }
    free(sup);
    /* guest 的 pNext 特性链（在扩展名之后：u32 长度 + 序列化字节） */
    extern void *VFLVkUnpackPnextFromBuf(const uint8_t *, uint32_t);
    void *pnext = NULL;
    if (off + 4 <= n) {
        uint32_t pnlen = rd32(p + off); off += 4;
        if (pnlen > 0 && off + pnlen <= n)
            pnext = VFLVkUnpackPnextFromBuf(p + off, pnlen);
    }
    /* 多个 guest 客户端（Xorg/plasmod/kwin/应用）共享同一个 host device：
     * 全局 g_device 只有一个，若每次创建新 device 会互相覆盖，旧客户端的
     * 手写 op（mapMemory 等）就会用错 device。这里复用已有 device。 */
    if (g_device != VK_NULL_HANDLE) {
        uint32_t missing = 0;
        for (uint32_t i = 0; i < nFiltered; ++i) {
            int found = 0;
            for (uint32_t j = 0; j < g_enabled_ext_n; ++j)
                if (strcmp(g_enabled_exts[j], filtered[i]) == 0) { found = 1; break; }
            if (!found) ++missing;
        }
        if (missing && vfl_hook_logf)
            vfl_hook_logf("[VFL VK] createDevice: reuse shared device, %u ext(s) not enabled", missing);
        for (uint32_t i = 0; i < extCount; ++i) free((void *)exts[i]);
        return mirror_put(dev_id, VFL_VK_HANDLE_DEVICE, (uint64_t)g_device);
    }
    VkDeviceCreateInfo info;
    memset(&info, 0, sizeof(info));
    info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    info.queueCreateInfoCount = 1;
    info.pQueueCreateInfos = &qinfo;
    info.pNext = pnext;
    /* pNext 里若已带 VkPhysicalDeviceFeatures2，就不能再给 pEnabledFeatures */
    if (pnext && *(const uint32_t *)pnext == 1000059000u)
        info.pEnabledFeatures = NULL;
    else if (hasFeatures)
        info.pEnabledFeatures = &features;
    info.enabledExtensionCount = nFiltered;
    info.ppEnabledExtensionNames = (const char *const *)filtered;
    VkDevice dev = VK_NULL_HANDLE;
    VkResult r = p_vkCreateDevice(pd, &info, NULL, &dev);
    if (r != VK_SUCCESS && vfl_hook_logf)
        vfl_hook_logf("[VFL VK] createDevice failed %d (guest_ext=%u filtered=%u)",
                      (int)r, extCount, nFiltered);
    for (uint32_t i = 0; i < extCount; ++i) free((void *)exts[i]);
    if (r != VK_SUCCESS) return VFL_VK_STATUS_ERROR_INITIALIZATION_FAILED;
    g_device = dev;
    g_enabled_ext_n = 0;
    for (uint32_t i = 0; i < nFiltered && g_enabled_ext_n < 256; ++i) {
        strlcpy(g_enabled_exts[g_enabled_ext_n], filtered[i], sizeof(g_enabled_exts[0]));
        ++g_enabled_ext_n;
    }
    load_device_procs();
    return mirror_put(dev_id, VFL_VK_HANDLE_DEVICE, (uint64_t)dev);
}

static int op_get_device_queue(const uint8_t *p, uint32_t n) {
    if (n < 24 || !p_vkGetDeviceQueue) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t dev_id = rd64(p), q_id = rd64(p + 8);
    uint32_t fam = rd32(p + 16), idx = rd32(p + 20);
    VkDevice dev = (VkDevice)mirror_get(dev_id, 0);
    if (!dev) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    VkQueue q = VK_NULL_HANDLE;
    p_vkGetDeviceQueue(dev, fam, idx, &q);
    if (!q) return VFL_VK_STATUS_ERROR_DEVICE_LOST;
    return mirror_put(q_id, VFL_VK_HANDLE_QUEUE, (uint64_t)q);
}

#define VFL_CAP_IMG_CAP 256
typedef struct { uint64_t id; VkImage img; uint32_t w, h; } VFLVkCapImg;
static VFLVkCapImg g_cap_imgs[VFL_CAP_IMG_CAP];
static uint32_t g_cap_img_n = 0;
static int op_create_image(const uint8_t *p, uint32_t n) {
    if (n < 56 || !p_vkCreateImage) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t img_id = rd64(p), dev_id = rd64(p + 8);
    VkDevice dev = (VkDevice)mirror_get(dev_id, 0);
    if (!dev) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    VkImageCreateInfo info;
    memset(&info, 0, sizeof(info));
    info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    info.imageType = (VkImageType)rd32(p + 44);
    info.format = (VkFormat)rd32(p + 16);
    info.extent.width = rd32(p + 20);
    info.extent.height = rd32(p + 24);
    info.extent.depth = rd32(p + 28);
    info.mipLevels = rd32(p + 48);
    if (info.mipLevels == 0) info.mipLevels = 1;
    info.arrayLayers = rd32(p + 52);
    if (info.arrayLayers == 0) info.arrayLayers = 1;
    info.samples = 1;
    info.tiling = (VkImageTiling)rd32(p + 36);
    info.usage = rd32(p + 32);
    info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    info.initialLayout = (VkImageLayout)rd32(p + 40);
    VkImage img = VK_NULL_HANDLE;
    VkResult r = p_vkCreateImage(dev, &info, NULL, &img);
    if (r != VK_SUCCESS) return VFL_VK_STATUS_ERROR_OUT_OF_DEVICE;
    if (g_cap_img_n < VFL_CAP_IMG_CAP)
        g_cap_imgs[g_cap_img_n++] = (VFLVkCapImg){ img_id, img, info.extent.width, info.extent.height };
    return mirror_put(img_id, VFL_VK_HANDLE_IMAGE, (uint64_t)img);
}

static int op_allocate_memory(const uint8_t *p, uint32_t n) {
    if (n < 28 || !p_vkAllocateMemory) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t mem_id = rd64(p), dev_id = rd64(p + 8);
    VkDevice dev = (VkDevice)mirror_get(dev_id, 0);
    if (!dev) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    VkMemoryAllocateInfo info;
    memset(&info, 0, sizeof(info));
    info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    info.allocationSize = rd64(p + 16);
    uint32_t wantType = rd32(p + 24);
    /* guest ICD 的 vkMapMemory 用影子缓冲，允许映射任何 VkDeviceMemory；
     * 而 MoltenVK 的 private GPU-only 类型（flags=DEVICE_LOCAL）不允许 map，
     * 会报 VK_ERROR_MEMORY_MAP_FAILED 且影子写回丢失。所以 host 侧统一选用
     * 同 heap 的 host-visible 类型（type 1: DEVICE_LOCAL|HOST_VISIBLE|...）。 */
    uint32_t useType = wantType;
    if (p_vkGetPhysicalDeviceMemoryProperties && g_physical) {
        VkPhysicalDeviceMemoryProperties mp;
        p_vkGetPhysicalDeviceMemoryProperties(g_physical, &mp);
        if (wantType >= mp.memoryTypeCount) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
        if (!(mp.memoryTypes[wantType].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)) {
            uint32_t heap = mp.memoryTypes[wantType].heapIndex;
            for (uint32_t t = 0; t < mp.memoryTypeCount; ++t)
                if (mp.memoryTypes[t].heapIndex == heap &&
                    (mp.memoryTypes[t].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)) {
                    useType = t;
                    break;
                }
        }
    }
    info.memoryTypeIndex = useType;
    VkDeviceMemory mem = VK_NULL_HANDLE;
    VkResult r = p_vkAllocateMemory(dev, &info, NULL, &mem);
    if (vfl_hook_logf) vfl_hook_logf("[VFL VK] allocMem id=%llu size=%llu type=%u->%u r=%d host=%p",
        (unsigned long long)mem_id, (unsigned long long)info.allocationSize,
        wantType, useType, (int)r, (void *)mem);
    if (r != VK_SUCCESS) return VFL_VK_STATUS_ERROR_OUT_OF_DEVICE;
    return mirror_put(mem_id, VFL_VK_HANDLE_DEVICE_MEMORY, (uint64_t)mem);
}

static int op_bind_image_memory(const uint8_t *p, uint32_t n) {
    if (n < 32 || !p_vkBindImageMemory) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t dev_id = rd64(p), img_id = rd64(p + 8), mem_id = rd64(p + 16);
    VkDevice dev = (VkDevice)mirror_get(dev_id, 0);
    VkImage img = (VkImage)mirror_get(img_id, 0);
    VkDeviceMemory mem = (VkDeviceMemory)mirror_get(mem_id, 0);
    if (!dev || !img || !mem) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    VkResult r = p_vkBindImageMemory(dev, img, mem, rd64(p + 24));
    return r == VK_SUCCESS ? 0 : VFL_VK_STATUS_ERROR_OUT_OF_DEVICE;
}

static int op_map_memory(const uint8_t *p, uint32_t n, void *result, uint32_t *rlen) {
    if (n < 24 || !p_vkMapMemory) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t mem_id = rd64(p), off = rd64(p + 8), size = rd64(p + 16);
    VkDeviceMemory mem = (VkDeviceMemory)mirror_get(mem_id, 0);
    if (!mem) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    void *ptr = NULL;
    VkResult r = p_vkMapMemory(g_device, mem, off, size, 0, &ptr);
    if (r != VK_SUCCESS || !ptr) return VFL_VK_STATUS_ERROR_OUT_OF_DEVICE;
    for (uint32_t i = 0; i < 64; ++i)
        if (g_mapped[i].mem_id == 0 || g_mapped[i].mem_id == mem_id) {
            g_mapped[i].mem_id = mem_id; g_mapped[i].ptr = ptr;
            break;
        }
    /* 回传当前内容：guest 侧用影子缓冲，读回（glReadPixels / 拷贝到 buffer）
     * 需要把 host 映射内存的内容先同步过去。 */
    if (result && rlen) {
        /* rlen 已被 VFLVulkanCall 清零（容量保存在其内部），这里按 render server
         * 结果缓冲上限（640x480 RGBA）截断。 */
        uint32_t cap = 640 * 480 * 4;
        uint32_t len = (uint32_t)(size < (VkDeviceSize)cap ? size : (VkDeviceSize)cap);
        if (len) memcpy(result, ptr, len);
        *rlen = len;
    }
    return 0;
}

static int op_unmap_memory(const uint8_t *p, uint32_t n) {
    if (n < 16 || !p_vkUnmapMemory) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t mem_id = rd64(p), dlen = rd64(p + 8);
    if (n < 16 + dlen) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    void *ptr = NULL;
    for (uint32_t i = 0; i < 64; ++i)
        if (g_mapped[i].mem_id == mem_id) { ptr = g_mapped[i].ptr; g_mapped[i].mem_id = 0; g_mapped[i].ptr = NULL; break; }
    VkDeviceMemory mem = (VkDeviceMemory)mirror_get(mem_id, 0);
    if (!mem || !ptr) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    if (dlen) memcpy(ptr, p + 16, (size_t)dlen);
    p_vkUnmapMemory(g_device, mem);
    return 0;
}

static int op_allocate_command_buffers(const uint8_t *p, uint32_t n) {
    if (n < 16 || !p_vkAllocateCommandBuffers) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t pool_id = rd64(p);
    uint32_t count = rd32(p + 8);
    if (count > 64 || n < 16 + 8 * count) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    VkCommandPool pool = (VkCommandPool)mirror_get(pool_id, 0);
    if (!pool) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    /* 设备从 pool 的父 device 取；P0 全局只有一个 device。 */
    VkCommandBuffer cbs[64];
    VkCommandBufferAllocateInfo info;
    memset(&info, 0, sizeof(info));
    info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    info.commandPool = pool;
    info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    info.commandBufferCount = count;
    VkResult r = p_vkAllocateCommandBuffers(g_device, &info, cbs);
    if (r != VK_SUCCESS) return VFL_VK_STATUS_ERROR_OUT_OF_DEVICE;
    for (uint32_t i = 0; i < count; ++i)
        mirror_put(rd64(p + 16 + 8 * i), VFL_VK_HANDLE_COMMAND_BUFFER, (uint64_t)cbs[i]);
    return 0;
}

/* 解析 guest 录制的命令 blob；P0 支持 barrier + clear。 */
static int replay_command_stream(VkCommandBuffer cb, const VFLVkBlob *blob) {
    uint32_t off = 0;
    while (off + sizeof(VFLVkCmdHeader) <= blob->len) {
        VFLVkCmdHeader h;
        memcpy(&h, blob->data + off, sizeof(h));
        off += sizeof(h);
        if (h.payload_len > blob->len - off) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
        const uint8_t *payload = blob->data + off;
        if (h.op == VFL_VK_CMD_PIPELINE_BARRIER && p_vkCmdPipelineBarrier) {
            VFLVkCmdBarrierPacked b;
            memcpy(&b, payload, sizeof(b));
            uint64_t img_id = ((uint64_t)b.imageHandleHi << 32) | b.imageHandleLo;
            VkImage img = (VkImage)mirror_get(img_id, 0);
            if (!img) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
            VkImageSubresourceRange range;
            memset(&range, 0, sizeof(range));
            range.aspectMask = b.aspectMask;
            range.baseMipLevel = b.baseMipLevel;
            range.levelCount = b.levelCount;
            range.baseArrayLayer = b.baseArrayLayer;
            range.layerCount = b.layerCount;
            VkImageMemoryBarrier mb;
            memset(&mb, 0, sizeof(mb));
            mb.sType = 45; /* VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER */
            mb.srcAccessMask = b.srcAccessMask;
            mb.dstAccessMask = b.dstAccessMask;
            mb.oldLayout = (VkImageLayout)b.oldLayout;
            mb.newLayout = (VkImageLayout)b.newLayout;
            mb.image = img;
            mb.subresourceRange = range;
            p_vkCmdPipelineBarrier(cb, b.srcStageMask, b.dstStageMask, 0,
                                   0, NULL, 1, &mb);
        } else if (h.op == VFL_VK_CMD_CLEAR_COLOR_IMAGE && p_vkCmdClearColorImage) {
            VFLVkCmdClearPacked c;
            memcpy(&c, payload, sizeof(c));
            uint64_t img_id = ((uint64_t)c.imageHandleHi << 32) | c.imageHandleLo;
            VkImage img = (VkImage)mirror_get(img_id, 0);
            if (!img) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
            VkClearColorValue color;
            memcpy(color.float32, c.color, sizeof(color.float32));
            VkImageSubresourceRange range;
            memset(&range, 0, sizeof(range));
            range.aspectMask = c.aspectMask;
            range.baseMipLevel = c.baseMipLevel;
            range.levelCount = c.levelCount;
            range.baseArrayLayer = c.baseArrayLayer;
            range.layerCount = c.layerCount;
            p_vkCmdClearColorImage(cb, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                   &color, 1, &range);
        } else {
            /* P1/P2 命令：TODO */
        }
        off += h.payload_len;
    }
    return 0;
}

static int op_get_image_memory_requirements(const uint8_t *p, uint32_t n,
                                            void *result, uint32_t *rlen) {
    if (n < 8 || !p_vkGetImageMemoryRequirements || !result || !rlen)
        return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t img_id = rd64(p);
    VkImage img = (VkImage)mirror_get(img_id, 0);
    if (!img) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    VkMemoryRequirements req;
    memset(&req, 0, sizeof(req));
    p_vkGetImageMemoryRequirements(g_device, img, &req);
    memcpy(result, &req.size, 8);
    memcpy((uint8_t *)result + 8, &req.alignment, 8);
    memcpy((uint8_t *)result + 16, &req.memoryTypeBits, 4);
    *rlen = 20;
    return 0;
}

static int op_destroy_image(const uint8_t *p, uint32_t n) {
    if (n < 8 || !p_vkDestroyImage) return 0;
    uint64_t id = rd64(p);
    VkImage img = (VkImage)mirror_get(id, 0);
    if (img) p_vkDestroyImage(g_device, img, NULL);
    mirror_del(id);
    return 0;
}

static int op_free_memory(const uint8_t *p, uint32_t n) {
    if (n < 8 || !p_vkFreeMemory) return 0;
    uint64_t id = rd64(p);
    VkDeviceMemory mem = (VkDeviceMemory)mirror_get(id, 0);
    if (mem) p_vkFreeMemory(g_device, mem, NULL);
    for (uint32_t i = 0; i < 64; ++i)
        if (g_mapped[i].mem_id == id) { g_mapped[i].mem_id = 0; g_mapped[i].ptr = NULL; }
    mirror_del(id);
    return 0;
}

static int op_destroy_command_pool(const uint8_t *p, uint32_t n) {
    if (n < 8 || !p_vkDestroyCommandPool) return 0;
    uint64_t id = rd64(p);
    VkCommandPool pool = (VkCommandPool)mirror_get(id, 0);
    if (pool) p_vkDestroyCommandPool(g_device, pool, NULL);
    mirror_del(id);
    return 0;
}

static int op_create_fence(const uint8_t *p, uint32_t n) {
    if (n < 20 || !p_vkCreateFence) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t fid = rd64(p), dev_id = rd64(p + 8);
    uint32_t flags = rd32(p + 16);
    VkDevice dev = (VkDevice)mirror_get(dev_id, 0);
    if (!dev) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    VkFenceCreateInfo ci;
    memset(&ci, 0, sizeof(ci));
    ci.sType = 8;   /* VK_STRUCTURE_TYPE_FENCE_CREATE_INFO */
    ci.flags = flags;
    VkFence f = VK_NULL_HANDLE;
    if (p_vkCreateFence(dev, &ci, NULL, &f) != VK_SUCCESS)
        return VFL_VK_STATUS_ERROR_DEVICE_LOST;
    return mirror_put(fid, VFL_VK_HANDLE_FENCE, (uint64_t)f);
}

static int op_wait_idle(const uint8_t *p, uint32_t n, int is_queue) {
    if (n < 8) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    uint64_t id = rd64(p);
    if (is_queue) {
        VkQueue q = (VkQueue)mirror_get(id, 0);
        if (!q || !p_vkQueueWaitIdle) return VFL_VK_STATUS_NOT_IMPLEMENTED;
        p_vkQueueWaitIdle(q);
    } else {
        VkDevice d = (VkDevice)mirror_get(id, 0);
        if (!d || !p_vkDeviceWaitIdle) return VFL_VK_STATUS_NOT_IMPLEMENTED;
        p_vkDeviceWaitIdle(d);
    }
    return 0;
}

static int op_begin_command_buffer(const uint8_t *p, uint32_t n) {
    if (n < 8 || !p_vkBeginCommandBuffer) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t cb_id = rd64(p);
    uint32_t flags = n >= 12 ? rd32(p + 8) : 0;
    VkCommandBuffer cb = (VkCommandBuffer)mirror_get(cb_id, 0);
    if (!cb) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    VkCommandBufferBeginInfo info;
    memset(&info, 0, sizeof(info));
    info.sType = 42;   /* VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO */
    info.flags = flags;
    VkResult r = p_vkBeginCommandBuffer(cb, &info);
    if (r != VK_SUCCESS && vfl_hook_logf)
        vfl_hook_logf("[VFL VK] vkBeginCommandBuffer failed: %d", (int)r);
    return r == VK_SUCCESS ? 0 : VFL_VK_STATUS_ERROR_DEVICE_LOST;
}

static int op_end_command_buffer(const uint8_t *p, uint32_t n) {
    if (n < 20 || !p_vkEndCommandBuffer) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t cb_id = rd64(p);
    uint32_t blob_id = rd32(p + 12);
    VkCommandBuffer cb = (VkCommandBuffer)mirror_get(cb_id, 0);
    if (!cb) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    /* blob 为 0 表示没有流式录制的命令（其余命令已即时转发），仍需结束录制 */
    if (blob_id) {
        VFLVkBlob *b = blob_find(blob_id);
        if (!b) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
        int rc = replay_command_stream(cb, b);
        free(b->data);   /* 用完即释放槽位（否则长时间运行会占满 256 槽） */
        memset(b, 0, sizeof(*b));
        if (rc != 0) return rc;
    }
    VkResult r = p_vkEndCommandBuffer(cb);
    if (r != VK_SUCCESS && vfl_hook_logf)
        vfl_hook_logf("[VFL VK] vkEndCommandBuffer failed: %d", (int)r);
    return r == VK_SUCCESS ? 0 : VFL_VK_STATUS_ERROR_DEVICE_LOST;
}

/* 通过模拟 vkImportSemaphoreFdKHR 导入的信号量：对应的 sync_file 视为已 signal，
 * 提交时不能再等它（否则 MoltenVK 永远等不到信号，GPU 队列挂死）。 */
#define EMUL_SEM_CAP 256
static VkSemaphore g_emul_sems[EMUL_SEM_CAP];
static uint32_t g_emul_sem_n = 0;
static uint32_t g_emul_sem_next = 0;

void VFLVkForgetEmulatedSemaphore(uint64_t host_semaphore);

void VFLVkNoteEmulatedImportSemaphore(uint64_t host_semaphore) {
    if (!host_semaphore) return;
    VFLVkForgetEmulatedSemaphore(host_semaphore);
    if (g_emul_sem_n < EMUL_SEM_CAP) {
        g_emul_sems[g_emul_sem_n++] = (VkSemaphore)host_semaphore;
    } else {
        /* 表满：覆盖最旧的条目（zink 每帧都会导入新的信号量） */
        g_emul_sems[g_emul_sem_next++ % EMUL_SEM_CAP] = (VkSemaphore)host_semaphore;
    }
}

void VFLVkForgetEmulatedSemaphore(uint64_t host_semaphore) {
    for (uint32_t i = 0; i < g_emul_sem_n; ++i)
        if ((uint64_t)g_emul_sems[i] == host_semaphore) {
            g_emul_sems[i] = g_emul_sems[--g_emul_sem_n];
            return;
        }
}

/* 一次性消费：TEMPORARY 导入的信号量只在下一次 submit 当作已 signal，
 * 之后该句柄恢复为普通 Vulkan 信号量，否则会跳过 GPU 同步导致命令乱序。 */
static int vfl_vk_emul_sem_consume(uint64_t host_semaphore) {
    for (uint32_t i = 0; i < g_emul_sem_n; ++i)
        if ((uint64_t)g_emul_sems[i] == host_semaphore) {
            g_emul_sems[i] = g_emul_sems[--g_emul_sem_n];
            return 1;
        }
    return 0;
}

/* host 侧 scanout 帧缓存：在 vkQueueSubmit 成功后同锁同步读回最大 color image，
 * 避免独立线程并发调 Metal 打崩 VMM；guest 经 VFL_OP_GET_SCANOUT 拉取后写回
 * /dev/fb0，使原生 VZ 显示实时更新。 */
static pthread_mutex_t g_scanout_lock = PTHREAD_MUTEX_INITIALIZER;
static uint8_t *g_scanout = NULL;
static uint32_t g_scanout_len = 0, g_scanout_seq = 0, g_scanout_w = 0, g_scanout_h = 0;
static uint64_t g_scanout_last_ms = 0;

static uint64_t vfl_now_ms(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000 + (uint64_t)(ts.tv_nsec / 1000000);
}

int VFLVkGetScanout(uint8_t *dst, uint32_t cap, uint32_t *out_len) {
    pthread_mutex_lock(&g_scanout_lock);
    uint32_t n = g_scanout_len;
    if (n > cap) n = 0;
    if (n && dst) memcpy(dst, g_scanout, n);
    *out_len = n;
    pthread_mutex_unlock(&g_scanout_lock);
    return n ? 0 : -1;
}

/* 同步读回并降采样到 <=800x600 BGRA；调用方已持 g_backend_lock */
static void vfl_capture_scanout(void) {
    uint64_t now = vfl_now_ms();
    if (now - g_scanout_last_ms < 100) return;
    g_scanout_last_ms = now;
    if (!g_ready || !p_vkCreateBuffer || !p_vkQueueWaitIdle || !p_vkMapMemory) return;
    VkImage img = VK_NULL_HANDLE; uint32_t sw = 0, sh = 0;
    uint64_t best = 0;
    for (uint32_t i = 0; i < g_cap_img_n; ++i) {
        uint64_t area = (uint64_t)g_cap_imgs[i].w * g_cap_imgs[i].h;
        if (area > best && g_cap_imgs[i].w >= 320 && g_cap_imgs[i].h >= 240 &&
            g_cap_imgs[i].w <= 4096 && g_cap_imgs[i].h <= 4096) {
            best = area; img = g_cap_imgs[i].img; sw = g_cap_imgs[i].w; sh = g_cap_imgs[i].h;
        }
    }
    if (!img) return;
    uint64_t need = (uint64_t)sw * sh * 4;
    if (need > 32u * 1024u * 1024u) return;
    VkBuffer buf = VK_NULL_HANDLE;
    VkBufferCreateInfo bci; memset(&bci, 0, sizeof(bci));
    bci.sType = 12; bci.size = need; bci.usage = 0x2;
    if (p_vkCreateBuffer(g_device, &bci, NULL, &buf) != VK_SUCCESS) return;
    VkMemoryRequirements req; memset(&req, 0, sizeof(req));
    p_vkGetBufferMemoryRequirements(g_device, buf, &req);
    VkPhysicalDeviceMemoryProperties mp; memset(&mp, 0, sizeof(mp));
    p_vkGetPhysicalDeviceMemoryProperties(g_physical, &mp);
    uint32_t mtype = UINT32_MAX;
    for (uint32_t i = 0; i < mp.memoryTypeCount; ++i) {
        if (!(req.memoryTypeBits & (1u << i))) continue;
        uint32_t f = mp.memoryTypes[i].propertyFlags;
        if ((f & 0x2) && (f & 0x4)) { mtype = i; break; }
    }
    if (mtype == UINT32_MAX) { p_vkDestroyBuffer(g_device, buf, NULL); return; }
    VkMemoryAllocateInfo mai; memset(&mai, 0, sizeof(mai));
    mai.sType = 5; mai.allocationSize = req.size; mai.memoryTypeIndex = mtype;
    VkDeviceMemory mem = VK_NULL_HANDLE;
    if (p_vkAllocateMemory(g_device, &mai, NULL, &mem) != VK_SUCCESS) {
        p_vkDestroyBuffer(g_device, buf, NULL); return;
    }
    p_vkBindBufferMemory(g_device, buf, mem, 0);
    static VkCommandPool s_pool = VK_NULL_HANDLE;
    if (!s_pool) {
        VkCommandPoolCreateInfo pci; memset(&pci, 0, sizeof(pci));
        pci.sType = 39; pci.flags = 1; pci.queueFamilyIndex = 0;
        if (p_vkCreateCommandPool(g_device, &pci, NULL, &s_pool) != VK_SUCCESS) s_pool = VK_NULL_HANDLE;
    }
    if (!s_pool) { p_vkFreeMemory(g_device, mem, NULL); p_vkDestroyBuffer(g_device, buf, NULL); return; }
    VkCommandBuffer cb = VK_NULL_HANDLE;
    VkCommandBufferAllocateInfo cai; memset(&cai, 0, sizeof(cai));
    cai.sType = 40; cai.commandPool = s_pool; cai.commandBufferCount = 1;
    p_vkAllocateCommandBuffers(g_device, &cai, &cb);
    VkCommandBufferBeginInfo bi; memset(&bi, 0, sizeof(bi));
    bi.sType = 42; bi.flags = 1;
    p_vkBeginCommandBuffer(cb, &bi);
    VkImageMemoryBarrier bar; memset(&bar, 0, sizeof(bar));
    bar.sType = 45; bar.srcAccessMask = 0x400; bar.dstAccessMask = 0x800;
    bar.oldLayout = 0; bar.newLayout = 6;
    bar.srcQueueFamilyIndex = bar.dstQueueFamilyIndex = UINT32_MAX;
    bar.image = img; bar.subresourceRange.levelCount = 1; bar.subresourceRange.layerCount = 1;
    if (p_vkCmdPipelineBarrier)
        p_vkCmdPipelineBarrier(cb, 0x400, 0x800, 0, 0, NULL, 1, &bar);
    VkBufferImageCopy region; memset(&region, 0, sizeof(region));
    region.imageSubresource.aspectMask = 1; region.imageSubresource.layerCount = 1;
    region.imageExtent = (VkExtent3D){ sw, sh, 1 };
    p_vkCmdCopyImageToBuffer(cb, img, 6, buf, 1, &region);
    p_vkEndCommandBuffer(cb);
    VkQueue q = VK_NULL_HANDLE;
    p_vkGetDeviceQueue(g_device, 0, 0, &q);
    if (!q) { p_vkFreeMemory(g_device, mem, NULL); p_vkDestroyBuffer(g_device, buf, NULL); return; }
    VkSubmitInfo si; memset(&si, 0, sizeof(si));
    si.sType = 4; si.commandBufferCount = 1; si.pCommandBuffers = &cb;
    if (p_vkQueueSubmit(q, 1, &si, VK_NULL_HANDLE) != VK_SUCCESS) {
        p_vkFreeMemory(g_device, mem, NULL); p_vkDestroyBuffer(g_device, buf, NULL); return;
    }
    p_vkQueueWaitIdle(q);
    void *ptr = NULL;
    if (p_vkMapMemory(g_device, mem, 0, need, 0, &ptr) == VK_SUCCESS && ptr) {
        uint32_t step = 1;
        while (sw / step > 800 || sh / step > 600) step++;
        uint32_t dw = sw / step, dh = sh / step;
        uint32_t fbytes = dw * dh * 4;
        uint8_t *out = malloc(12 + fbytes);
        if (out) {
            uint32_t w = dw, h = dh, seq = ++g_scanout_seq;
            memcpy(out, &w, 4); memcpy(out + 4, &h, 4); memcpy(out + 8, &seq, 4);
            const uint8_t *src = (const uint8_t *)ptr;
            for (uint32_t y = 0; y < dh; ++y)
                for (uint32_t x = 0; x < dw; ++x) {
                    const uint8_t *sp = src + ((size_t)(y * step) * sw + x * step) * 4;
                    uint8_t *dp = out + 12 + ((size_t)y * dw + x) * 4;
                    dp[0] = sp[0]; dp[1] = sp[1]; dp[2] = sp[2]; dp[3] = 255;
                }
            pthread_mutex_lock(&g_scanout_lock);
            free(g_scanout);
            g_scanout = out; g_scanout_len = 12 + fbytes; g_scanout_w = dw; g_scanout_h = dh;
            pthread_mutex_unlock(&g_scanout_lock);
        }
        p_vkUnmapMemory(g_device, mem);
    }
    p_vkFreeMemory(g_device, mem, NULL);
    p_vkDestroyBuffer(g_device, buf, NULL);
}

static int op_queue_submit(const uint8_t *p, uint32_t n) {
    if (n < 20 || !p_vkQueueSubmit) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    uint64_t q_id = rd64(p), fence_id = rd64(p + 8);
    uint32_t submitCount = rd32(p + 16);
    VkQueue q = (VkQueue)mirror_get(q_id, 0);
    VkFence fence = fence_id ? (VkFence)mirror_get(fence_id, 0) : VK_NULL_HANDLE;
    if (!q || submitCount == 0 || submitCount > 4) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    uint32_t off = 20;
    VkSubmitInfo subs[4];
    VkTimelineSemaphoreSubmitInfo tsis[4];
    VkSemaphore waits[4][16];
    uint64_t waitVals[4][16];
    VkPipelineStageFlags waitStages[4][16];
    VkSemaphore sigs[4][16];
    uint64_t sigVals[4][16];
    VkCommandBuffer cbs[4][16];
    memset(subs, 0, sizeof(subs));
    memset(tsis, 0, sizeof(tsis));
    for (uint32_t s = 0; s < submitCount; ++s) {
        if (n < off + 12) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
        uint32_t cbCount = rd32(p + off);
        uint32_t waitCount = rd32(p + off + 4);
        uint32_t sigCount = rd32(p + off + 8);
        off += 12;
        if (cbCount > 16 || waitCount > 16 || sigCount > 16) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
        uint32_t wkept = 0;
        for (uint32_t i = 0; i < waitCount; ++i) {
            if (n < off + 20) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
            VkSemaphore wsem = (VkSemaphore)mirror_get(rd64(p + off), 0);
            uint64_t wval = rd64(p + off + 8);
            VkPipelineStageFlags wstage = rd32(p + off + 16);
            off += 20;
            if (wsem && vfl_vk_emul_sem_consume((uint64_t)wsem)) continue;   /* 模拟导入：一次性已 signal */
            if (wsem && !vfl_host_handle_ok((uint64_t)wsem)) {
                if (vfl_hook_logf) vfl_hook_logf("[VFL VK] queueSubmit bogus wait sem=%llu",
                    (unsigned long long)(uint64_t)wsem);
                continue;
            }
            waits[s][wkept] = wsem;
            waitVals[s][wkept] = wval;
            waitStages[s][wkept] = wstage;
            ++wkept;
        }
        waitCount = wkept;
        for (uint32_t i = 0; i < sigCount; ++i) {
            if (n < off + 16) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
            sigs[s][i] = (VkSemaphore)mirror_get(rd64(p + off), 0);
            if (sigs[s][i] && !vfl_host_handle_ok((uint64_t)sigs[s][i])) {
                if (vfl_hook_logf) vfl_hook_logf("[VFL VK] queueSubmit bogus signal sem=%llu",
                    (unsigned long long)(uint64_t)sigs[s][i]);
                sigs[s][i] = VK_NULL_HANDLE;
            }
            sigVals[s][i] = rd64(p + off + 8);
            off += 16;
        }
        for (uint32_t i = 0; i < cbCount; ++i) {
            if (n < off + 8) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
            cbs[s][i] = (VkCommandBuffer)mirror_get(rd64(p + off), 0);
            if (cbs[s][i] && !vfl_host_handle_ok((uint64_t)cbs[s][i])) {
                if (vfl_hook_logf) vfl_hook_logf("[VFL VK] queueSubmit bogus cb=%llu",
                    (unsigned long long)(uint64_t)cbs[s][i]);
                cbs[s][i] = VK_NULL_HANDLE;
            }
            off += 8;
        }
        tsis[s].sType = 1000207003;   /* VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO */
        tsis[s].waitSemaphoreValueCount = waitCount;
        tsis[s].pWaitSemaphoreValues = waitCount ? waitVals[s] : NULL;
        tsis[s].signalSemaphoreValueCount = sigCount;
        tsis[s].pSignalSemaphoreValues = sigCount ? sigVals[s] : NULL;
        subs[s].sType = 4;            /* VK_STRUCTURE_TYPE_SUBMIT_INFO */
        subs[s].pNext = (waitCount || sigCount) ? &tsis[s] : NULL;
        subs[s].waitSemaphoreCount = waitCount;
        subs[s].pWaitSemaphores = waitCount ? waits[s] : NULL;
        subs[s].pWaitDstStageMask = waitCount ? waitStages[s] : NULL;
        subs[s].commandBufferCount = cbCount;
        subs[s].pCommandBuffers = cbs[s];
        subs[s].signalSemaphoreCount = sigCount;
        subs[s].pSignalSemaphores = sigCount ? sigs[s] : NULL;
    }
    VkResult r = p_vkQueueSubmit(q, submitCount, subs, fence);
    if (r != VK_SUCCESS && vfl_hook_logf)
        vfl_hook_logf("[VFL VK] vkQueueSubmit failed: %d (submits=%u)", (int)r, submitCount);
    if (r == VK_SUCCESS) vfl_capture_scanout();
    return r == VK_SUCCESS ? 0 : VFL_VK_STATUS_ERROR_DEVICE_LOST;
}

static int op_read_pixels(const uint8_t *p, uint32_t n,
                          void *result, uint32_t *rlen) {
    if (n < 8 + sizeof(VFLVkPackedRect) || !result || !rlen)
        return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    uint64_t img_id = rd64(p);
    VFLVkPackedRect rect;
    memcpy(&rect, p + 8, sizeof(rect));
    uint64_t need = (uint64_t)rect.width * rect.height * 4;
    if (need == 0 || need > VFL_VK_RESULT_LIMIT) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
    VkImage img = (VkImage)mirror_get(img_id, 0);
    if (!img) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
    if (!p_vkCreateBuffer || !p_vkGetBufferMemoryRequirements || !p_vkBindBufferMemory ||
        !p_vkCmdCopyImageToBuffer || !p_vkQueueSubmit || !p_vkQueueWaitIdle ||
        !p_vkCreateCommandPool || !p_vkAllocateCommandBuffers || !p_vkBeginCommandBuffer ||
        !p_vkEndCommandBuffer || !p_vkGetDeviceQueue || !p_vkMapMemory ||
        !p_vkGetPhysicalDeviceMemoryProperties || !p_vkDestroyBuffer || !p_vkFreeMemory)
        return VFL_VK_STATUS_NOT_IMPLEMENTED;

    VkBuffer buf = VK_NULL_HANDLE;
    VkBufferCreateInfo bci;
    memset(&bci, 0, sizeof(bci));
    bci.sType = 12;   /* VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO */
    bci.size = need;
    bci.usage = 0x2;  /* VK_BUFFER_USAGE_TRANSFER_DST_BIT */
    bci.sharingMode = 0;
    if (p_vkCreateBuffer(g_device, &bci, NULL, &buf) != VK_SUCCESS)
        return VFL_VK_STATUS_ERROR_OUT_OF_DEVICE;
    VkMemoryRequirements req;
    memset(&req, 0, sizeof(req));
    p_vkGetBufferMemoryRequirements(g_device, buf, &req);
    VkPhysicalDeviceMemoryProperties mp;
    memset(&mp, 0, sizeof(mp));
    p_vkGetPhysicalDeviceMemoryProperties(g_physical, &mp);
    uint32_t mtype = UINT32_MAX;
    for (uint32_t i = 0; i < mp.memoryTypeCount; ++i) {
        if (!(req.memoryTypeBits & (1u << i))) continue;
        uint32_t f = mp.memoryTypes[i].propertyFlags;
        if ((f & 0x2) && (f & 0x4)) { mtype = i; break; }   /* HOST_VISIBLE|HOST_COHERENT */
    }
    if (mtype == UINT32_MAX) { p_vkDestroyBuffer(g_device, buf, NULL); return VFL_VK_STATUS_ERROR_OUT_OF_DEVICE; }
    VkMemoryAllocateInfo mai;
    memset(&mai, 0, sizeof(mai));
    mai.sType = 5;   /* VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO */
    mai.allocationSize = req.size;
    mai.memoryTypeIndex = mtype;
    VkDeviceMemory mem = VK_NULL_HANDLE;
    if (p_vkAllocateMemory(g_device, &mai, NULL, &mem) != VK_SUCCESS) {
        p_vkDestroyBuffer(g_device, buf, NULL);
        return VFL_VK_STATUS_ERROR_OUT_OF_DEVICE;
    }
    p_vkBindBufferMemory(g_device, buf, mem, 0);

    static VkCommandPool s_pool = VK_NULL_HANDLE;
    if (!s_pool) {
        VkCommandPoolCreateInfo pci;
        memset(&pci, 0, sizeof(pci));
        pci.sType = 39;   /* VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO */
        pci.flags = 1;    /* TRANSIENT */
        pci.queueFamilyIndex = 0;
        if (p_vkCreateCommandPool(g_device, &pci, NULL, &s_pool) != VK_SUCCESS)
            s_pool = VK_NULL_HANDLE;
    }
    if (!s_pool) { p_vkFreeMemory(g_device, mem, NULL); p_vkDestroyBuffer(g_device, buf, NULL); return VFL_VK_STATUS_ERROR_OUT_OF_DEVICE; }
    VkCommandBuffer cb = VK_NULL_HANDLE;
    VkCommandBufferAllocateInfo cai;
    memset(&cai, 0, sizeof(cai));
    cai.sType = 40;   /* VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO */
    cai.commandPool = s_pool;
    cai.level = 0;
    cai.commandBufferCount = 1;
    p_vkAllocateCommandBuffers(g_device, &cai, &cb);
    VkCommandBufferBeginInfo bi;
    memset(&bi, 0, sizeof(bi));
    bi.sType = 42;    /* VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO */
    bi.flags = 1;     /* ONE_TIME_SUBMIT */
    p_vkBeginCommandBuffer(cb, &bi);

    VkImageMemoryBarrier bar;
    memset(&bar, 0, sizeof(bar));
    bar.sType = 45;   /* VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER */
    bar.srcAccessMask = 0x400;  /* COLOR_ATTACHMENT_WRITE */
    bar.dstAccessMask = 0x800;  /* TRANSFER_READ */
    bar.oldLayout = 0;          /* UNDEFINED */
    bar.newLayout = 6;          /* TRANSFER_SRC_OPTIMAL */
    bar.srcQueueFamilyIndex = UINT32_MAX;
    bar.dstQueueFamilyIndex = UINT32_MAX;
    bar.image = img;
    bar.subresourceRange.aspectMask = 1;
    bar.subresourceRange.levelCount = 1;
    bar.subresourceRange.layerCount = 1;
    if (p_vkCmdPipelineBarrier)
        p_vkCmdPipelineBarrier(cb, 0x400, 0x800, 0, 0, NULL, 1, &bar);

    VkBufferImageCopy region;
    memset(&region, 0, sizeof(region));
    region.bufferOffset = 0;
    region.imageSubresource.aspectMask = 1;
    region.imageSubresource.layerCount = 1;
    region.imageOffset.x = rect.x;
    region.imageOffset.y = rect.y;
    region.imageOffset.z = 0;
    region.imageExtent.width = rect.width;
    region.imageExtent.height = rect.height;
    region.imageExtent.depth = 1;
    p_vkCmdCopyImageToBuffer(cb, img, 6 /* TRANSFER_SRC_OPTIMAL */, buf, 1, &region);
    p_vkEndCommandBuffer(cb);

    VkQueue q = VK_NULL_HANDLE;
    p_vkGetDeviceQueue(g_device, 0, 0, &q);
    if (!q) { p_vkFreeMemory(g_device, mem, NULL); p_vkDestroyBuffer(g_device, buf, NULL); return VFL_VK_STATUS_ERROR_DEVICE_LOST; }
    VkSubmitInfo si;
    memset(&si, 0, sizeof(si));
    si.sType = 4;
    si.commandBufferCount = 1;
    si.pCommandBuffers = &cb;
    if (p_vkQueueSubmit(q, 1, &si, VK_NULL_HANDLE) != VK_SUCCESS) {
        p_vkFreeMemory(g_device, mem, NULL);
        p_vkDestroyBuffer(g_device, buf, NULL);
        return VFL_VK_STATUS_ERROR_DEVICE_LOST;
    }
    p_vkQueueWaitIdle(q);
    void *ptr = NULL;
    if (p_vkMapMemory(g_device, mem, 0, need, 0, &ptr) == VK_SUCCESS && ptr) {
        memcpy(result, ptr, (size_t)need);
        *rlen = (uint32_t)need;
        p_vkUnmapMemory(g_device, mem);
    }
    p_vkFreeMemory(g_device, mem, NULL);
    p_vkDestroyBuffer(g_device, buf, NULL);
    return 0;
}

int VFLVulkanCall(uint32_t opcode, const void *params, uint32_t plen,
                  void *result, uint32_t *rlen) {
    /* rlen 进来时是 result 容量；手写 handler 不设置它，必须清零，
     * 否则 render server 会把整块容量当结果写回去（阻塞）。 */
    uint32_t cap = rlen ? *rlen : 0;
    if (rlen) *rlen = 0;
    if (!g_ready && VFLVulkanInit() != 0) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    if (opcode < VFL_OP_VK_BASE) return VFL_VK_STATUS_NOT_IMPLEMENTED;
    const uint8_t *p = (const uint8_t *)params;
    /* 生成的 175 个核心 Vulkan 函数 */
    if (opcode >= VFL_VK_GEN_OP_BASE &&
        opcode < VFL_VK_GEN_OP_BASE + g_vk_gen_dispatch_count) {
        VflVkReader rd = { (const uint8_t *)params, 0, plen };
        VflVkWriter wr = { (uint8_t *)result, 0, cap, 0 };
        g_vk_gen_dispatch[opcode - VFL_VK_GEN_OP_BASE](&rd, &wr);
        if (rlen) *rlen = wr.off;
        return wr.err ? VFL_VK_STATUS_ERROR_BAD_PAYLOAD : 0;
    }
    switch (opcode) {
        case VFL_VK_OP(VFL_VK_BLOB_BEGIN):   return op_blob_begin(p, plen);
        case VFL_VK_OP(VFL_VK_BLOB_CHUNK):   return op_blob_chunk(p, plen);
        case VFL_VK_OP(VFL_VK_CREATE_INSTANCE): return op_create_instance(p, plen);
        case VFL_VK_OP(VFL_VK_DESTROY_INSTANCE): return 0; /* TODO */
        case VFL_VK_OP(VFL_VK_ENUM_PHYSICAL_DEVICES): return op_enum_physical_devices(p, plen);
        case VFL_VK_OP(VFL_VK_ENUM_DEVICE_EXTENSIONS): return op_enum_device_extensions(p, plen, result, rlen);
        case VFL_VK_OP(VFL_VK_CREATE_DEVICE): return op_create_device(p, plen);
        case VFL_VK_OP(VFL_VK_DESTROY_DEVICE): return 0;   /* TODO */
        case VFL_VK_OP(VFL_VK_GET_DEVICE_QUEUE): return op_get_device_queue(p, plen);
        case VFL_VK_OP(VFL_VK_CREATE_IMAGE): return op_create_image(p, plen);
        case VFL_VK_OP(VFL_VK_ALLOCATE_MEMORY): return op_allocate_memory(p, plen);
        case VFL_VK_OP(VFL_VK_BIND_IMAGE_MEMORY): return op_bind_image_memory(p, plen);
        case VFL_VK_OP(VFL_VK_CREATE_COMMAND_POOL): return 0; /* TODO(P0 补全) */
        case VFL_VK_OP(VFL_VK_ALLOCATE_COMMAND_BUFFERS): return op_allocate_command_buffers(p, plen);
        case VFL_VK_OP(VFL_VK_BEGIN_COMMAND_BUFFER): return op_begin_command_buffer(p, plen);
        case VFL_VK_OP(VFL_VK_END_COMMAND_BUFFER): return op_end_command_buffer(p, plen);
        case VFL_VK_OP(VFL_VK_QUEUE_SUBMIT): return op_queue_submit(p, plen);
        case VFL_VK_OP(VFL_VK_GET_IMAGE_MEMORY_REQUIREMENTS): return op_get_image_memory_requirements(p, plen, result, rlen);
        case VFL_VK_OP(VFL_VK_DESTROY_IMAGE): return op_destroy_image(p, plen);
        case VFL_VK_OP(VFL_VK_FREE_MEMORY): return op_free_memory(p, plen);
        case VFL_VK_OP(VFL_VK_DESTROY_COMMAND_POOL): return op_destroy_command_pool(p, plen);
        case VFL_VK_OP(VFL_VK_CREATE_FENCE): return op_create_fence(p, plen);
        case VFL_VK_OP(VFL_VK_DEVICE_WAIT_IDLE): return op_wait_idle(p, plen, 0);
        case VFL_VK_OP(VFL_VK_QUEUE_WAIT_IDLE): return op_wait_idle(p, plen, 1);
        case VFL_VK_OP(VFL_VK_READ_PIXELS): return op_read_pixels(p, plen, result, rlen);
        case VFL_VK_OP(VFL_VK_MAP_MEMORY): return op_map_memory(p, plen, result, rlen);
        case VFL_VK_OP(VFL_VK_UNMAP_MEMORY): return op_unmap_memory(p, plen);
        case VFL_VK_OP(VFL_VK_NOTE_EMULATED_SEM): {
            if (plen < 8) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
            uint64_t sid = rd64(p);
            uint64_t host = mirror_get(sid, 0);
            if (!host) return VFL_VK_STATUS_ERROR_INVALID_HANDLE;
            VFLVkNoteEmulatedImportSemaphore(host);
            return 0;
        }
        case VFL_VK_OP(VFL_VK_GEN_LOOKUP): {
            char name[256];
            if (plen == 0 || plen > sizeof(name)) return VFL_VK_STATUS_ERROR_BAD_PAYLOAD;
            memcpy(name, p, plen);
            name[plen - 1] = 0;
            return VFLVkGenLookup(name) ? 0 : VFL_VK_STATUS_NOT_IMPLEMENTED;
        }
        default: return VFL_VK_STATUS_NOT_IMPLEMENTED;
    }
}

void VFLVulkanShutdown(void) {
    g_ready = 0;
    if (g_vklib) { dlclose(g_vklib); g_vklib = NULL; }
    memset(g_mirror, 0, sizeof(g_mirror));
    for (uint32_t i = 0; i < BLOB_CAP; ++i) {
        free(g_blobs[i].data);
        memset(&g_blobs[i], 0, sizeof(g_blobs[i]));
    }
}
