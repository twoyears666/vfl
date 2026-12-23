/* SPDX-License-Identifier: Apache-2.0
 * 最小 Vulkan 类型定义（新增文件，骨架用）。
 *
 * 注意：P0 只覆盖少量函数，这里只定义用到的 ABI 兼容布局。
 * P2 的代码生成器会直接从 vk.xml / vulkan_core.h 生成完整类型，
 * 因此本文件不追求 100% 覆盖，禁止被当作公共头文件使用。
 */
#ifndef VFL_VK_TYPES_MIN_H
#define VFL_VK_TYPES_MIN_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t  VkResult;
typedef uint32_t VkBool32;
typedef uint32_t VkFlags;
typedef uint32_t VkSampleCountFlags;
typedef uint32_t VkPipelineStageFlags;
typedef uint32_t VkDependencyFlags;
typedef uint32_t VkImageAspectFlags;
typedef uint32_t VkMemoryPropertyFlags;
typedef uint32_t VkMemoryMapFlags;
typedef uint32_t VkMemoryHeapFlags;
typedef uint64_t VkDeviceSize;

typedef uint64_t VkInstance;
typedef uint64_t VkPhysicalDevice;
typedef uint64_t VkDevice;
typedef uint64_t VkQueue;
typedef uint64_t VkCommandBuffer;
typedef uint64_t VkBuffer;
typedef uint64_t VkImage;
typedef uint64_t VkDeviceMemory;
typedef uint64_t VkFence;
typedef uint64_t VkSemaphore;
typedef uint64_t VkEvent;
typedef uint64_t VkCommandPool;
typedef uint64_t VkRenderPass;
typedef uint64_t VkFramebuffer;
typedef uint64_t VkImageView;
typedef uint64_t VkPipelineLayout;
typedef uint64_t VkPipeline;
typedef uint64_t VkDescriptorSetLayout;
typedef uint64_t VkDescriptorPool;
typedef uint64_t VkDescriptorSet;
typedef uint64_t VkSampler;
typedef uint64_t VkShaderModule;
typedef uint64_t VkSurfaceKHR;
typedef uint64_t VkSwapchainKHR;

#define VK_NULL_HANDLE 0ULL
#define VK_TRUE  1u
#define VK_FALSE 0u

/* VkResult（Vulkan 1.0 core） */
enum {
    VK_SUCCESS                        = 0,
    VK_NOT_READY                      = 1,
    VK_TIMEOUT                        = 2,
    VK_EVENT_SET                      = 3,
    VK_EVENT_RESET                    = 4,
    VK_INCOMPLETE                     = 5,
    VK_ERROR_OUT_OF_HOST_MEMORY       = -1,
    VK_ERROR_OUT_OF_DEVICE_MEMORY     = -2,
    VK_ERROR_INITIALIZATION_FAILED    = -3,
    VK_ERROR_DEVICE_LOST              = -4,
    VK_ERROR_MEMORY_MAP_FAILED        = -5,
    VK_ERROR_LAYER_NOT_PRESENT        = -6,
    VK_ERROR_EXTENSION_NOT_PRESENT    = -7,
    VK_ERROR_FEATURE_NOT_PRESENT      = -8,
    VK_ERROR_INCOMPATIBLE_DRIVER      = -9,
    VK_ERROR_TOO_MANY_OBJECTS         = -10,
    VK_ERROR_FORMAT_NOT_SUPPORTED     = -11,
    VK_ERROR_FRAGMENTED_POOL          = -12,
    VK_ERROR_UNKNOWN                  = -13
};

/* 只列 P0/P1 用到的 sType（值与 vulkan_core.h 一致；P2 由生成器全量生成） */
typedef enum VkStructureType {
    VK_STRUCTURE_TYPE_APPLICATION_INFO              = 0,
    VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO          = 1,
    VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO      = 2,
    VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO            = 3,
    VK_STRUCTURE_TYPE_SUBMIT_INFO                   = 4,
    VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO          = 5,
    VK_STRUCTURE_TYPE_FENCE_CREATE_INFO             = 8,
    VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO         = 9,
    VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO            = 12,
    VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO             = 14,
    VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO        = 15,
    VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO      = 38,
    VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO  = 39,
    VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO     = 41,
    VK_STRUCTURE_TYPE_MAX_ENUM                      = 0x7FFFFFFF
} VkStructureType;

enum {
    VK_SYSTEM_ALLOCATION_SCOPE_OBJECT = 0,
    VK_API_VERSION_1_0 = (1u << 22)
};

typedef enum VkPhysicalDeviceType {
    VK_PHYSICAL_DEVICE_TYPE_OTHER = 0,
    VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU = 1,
    VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU = 2,
    VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU = 3,
    VK_PHYSICAL_DEVICE_TYPE_CPU = 4
} VkPhysicalDeviceType;

typedef enum VkImageType {
    VK_IMAGE_TYPE_1D = 0, VK_IMAGE_TYPE_2D = 1, VK_IMAGE_TYPE_3D = 2
} VkImageType;
typedef enum VkFormat { VK_FORMAT_UNDEFINED = 0, VK_FORMAT_R8G8B8A8_UNORM = 37 } VkFormat;
typedef enum VkImageTiling { VK_IMAGE_TILING_OPTIMAL = 0, VK_IMAGE_TILING_LINEAR = 1 } VkImageTiling;
typedef enum VkImageLayout {
    VK_IMAGE_LAYOUT_UNDEFINED = 0,
    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL = 4,
    VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL = 5,
    VK_IMAGE_LAYOUT_PRESENT_SRC_KHR = 1000001002
} VkImageLayout;
typedef enum VkSharingMode { VK_SHARING_MODE_EXCLUSIVE = 0, VK_SHARING_MODE_CONCURRENT = 1 } VkSharingMode;
typedef enum VkCommandBufferLevel { VK_COMMAND_BUFFER_LEVEL_PRIMARY = 0 } VkCommandBufferLevel;
typedef enum VkImageViewType { VK_IMAGE_VIEW_TYPE_2D = 1 } VkImageViewType;
typedef enum VkComponentSwizzle { VK_COMPONENT_SWIZZLE_IDENTITY = 0 } VkComponentSwizzle;

typedef enum VkImageAspectFlagBits {
    VK_IMAGE_ASPECT_COLOR_BIT = 0x00000001
} VkImageAspectFlagBits;

typedef enum VkMemoryPropertyFlagBits {
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT  = 0x00000001,
    VK_MEMORY_PROPERTY_HOST_COHERENT_BIT = 0x00000002,
    VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT  = 0x00000004
} VkMemoryPropertyFlagBits;

typedef struct VkExtent3D { uint32_t width, height, depth; } VkExtent3D;
typedef struct VkExtent2D { uint32_t width, height; } VkExtent2D;
typedef struct VkOffset3D { int32_t x, y, z; } VkOffset3D;

typedef struct VkApplicationInfo {
    VkStructureType sType;
    const void *pNext;
    const char *pApplicationName;
    uint32_t applicationVersion;
    const char *pEngineName;
    uint32_t engineVersion;
    uint32_t apiVersion;
} VkApplicationInfo;

typedef struct VkInstanceCreateInfo {
    VkStructureType sType;
    const void *pNext;
    VkFlags flags;
    const VkApplicationInfo *pApplicationInfo;
    uint32_t enabledLayerCount;
    const char *const *ppEnabledLayerNames;
    uint32_t enabledExtensionCount;
    const char *const *ppEnabledExtensionNames;
} VkInstanceCreateInfo;

typedef struct VkDeviceQueueCreateInfo {
    VkStructureType sType;
    const void *pNext;
    VkFlags flags;
    uint32_t queueFamilyIndex;
    uint32_t queueCount;
    const float *pQueuePriorities;
} VkDeviceQueueCreateInfo;

typedef struct VkDeviceCreateInfo {
    VkStructureType sType;
    const void *pNext;
    VkFlags flags;
    uint32_t queueCreateInfoCount;
    const VkDeviceQueueCreateInfo *pQueueCreateInfos;
    uint32_t enabledLayerCount;
    const char *const *ppEnabledLayerNames;
    uint32_t enabledExtensionCount;
    const char *const *ppEnabledExtensionNames;
    const void *pEnabledFeatures;
} VkDeviceCreateInfo;

typedef struct VkExtensionProperties {
    char extensionName[256];
    uint32_t specVersion;
} VkExtensionProperties;

typedef struct VkLayerProperties {
    char layerName[256];
    uint32_t specVersion;
    uint32_t implementationVersion;
    char description[256];
} VkLayerProperties;

/* 与真实 Vulkan ABI 大小一致（LP64）：Limits=504（8 字节对齐）、
 * SparseProperties=20，这样 sizeof(VkPhysicalDeviceProperties)==824，
 * 不会写超调用方的栈缓冲区。 */
typedef struct VkPhysicalDeviceLimits { uint64_t _reserved[63]; } VkPhysicalDeviceLimits;
typedef struct VkPhysicalDeviceSparseProperties { uint32_t _reserved[5]; } VkPhysicalDeviceSparseProperties;

typedef struct VkPhysicalDeviceProperties {
    uint32_t apiVersion;
    uint32_t driverVersion;
    uint32_t vendorID;
    uint32_t deviceID;
    VkPhysicalDeviceType deviceType;
    char deviceName[256];
    uint8_t pipelineCacheUUID[16];
    VkPhysicalDeviceLimits limits;
    VkPhysicalDeviceSparseProperties sparseProperties;
} VkPhysicalDeviceProperties;

typedef struct VkQueueFamilyProperties {
    VkFlags queueFlags;
    uint32_t queueCount;
    uint32_t timestampValidBits;
    VkExtent3D minImageTransferGranularity;
} VkQueueFamilyProperties;

#define VK_MAX_MEMORY_TYPES 32
#define VK_MAX_MEMORY_HEAPS 32

typedef struct VkMemoryType { VkMemoryPropertyFlags propertyFlags; uint32_t heapIndex; } VkMemoryType;
typedef struct VkMemoryHeap { VkDeviceSize size; VkFlags flags; } VkMemoryHeap;
typedef struct VkPhysicalDeviceMemoryProperties {
    uint32_t memoryTypeCount;
    VkMemoryType memoryTypes[32];
    uint32_t memoryHeapCount;
    VkMemoryHeap memoryHeaps[32];
} VkPhysicalDeviceMemoryProperties;

typedef struct VkPhysicalDeviceFeatures { uint32_t _reserved[55]; } VkPhysicalDeviceFeatures;

typedef struct VkImageCreateInfo {
    VkStructureType sType;
    const void *pNext;
    VkFlags flags;
    VkImageType imageType;
    VkFormat format;
    VkExtent3D extent;
    uint32_t mipLevels;
    uint32_t arrayLayers;
    VkSampleCountFlags samples;
    VkImageTiling tiling;
    VkFlags usage;
    VkSharingMode sharingMode;
    uint32_t queueFamilyIndexCount;
    const uint32_t *pQueueFamilyIndices;
    VkImageLayout initialLayout;
} VkImageCreateInfo;

typedef struct VkFormatProperties {
    VkFlags linearTilingFeatures;
    VkFlags optimalTilingFeatures;
    VkFlags bufferFeatures;
} VkFormatProperties;

typedef struct VkImageFormatProperties {
    VkExtent3D maxExtent;
    uint32_t maxMipLevels;
    uint32_t maxArrayLayers;
    VkSampleCountFlags sampleCounts;
    VkDeviceSize maxResourceSize;
} VkImageFormatProperties;

typedef struct VkSparseImageFormatProperties {
    VkImageAspectFlags aspectMask;
    VkExtent3D imageGranularity;
    VkFlags flags;
} VkSparseImageFormatProperties;

typedef struct VkMemoryRequirements {
    VkDeviceSize size;
    VkDeviceSize alignment;
    uint32_t memoryTypeBits;
} VkMemoryRequirements;

typedef struct VkMemoryAllocateInfo {
    VkStructureType sType;
    const void *pNext;
    VkDeviceSize allocationSize;
    uint32_t memoryTypeIndex;
} VkMemoryAllocateInfo;

typedef struct VkCommandPoolCreateInfo {
    VkStructureType sType;
    const void *pNext;
    VkFlags flags;
    uint32_t queueFamilyIndex;
} VkCommandPoolCreateInfo;

typedef struct VkCommandBufferAllocateInfo {
    VkStructureType sType;
    const void *pNext;
    VkCommandPool commandPool;
    VkCommandBufferLevel level;
    uint32_t commandBufferCount;
} VkCommandBufferAllocateInfo;

typedef struct VkCommandBufferBeginInfo {
    VkStructureType sType;
    const void *pNext;
    VkFlags flags;
    const void *pInheritanceInfo;
} VkCommandBufferBeginInfo;

typedef struct VkSubmitInfo {
    VkStructureType sType;
    const void *pNext;
    uint32_t waitSemaphoreCount;
    const VkSemaphore *pWaitSemaphores;
    const uint32_t *pWaitDstStageMask;
    uint32_t commandBufferCount;
    const VkCommandBuffer *pCommandBuffers;
    uint32_t signalSemaphoreCount;
    const VkSemaphore *pSignalSemaphores;
} VkSubmitInfo;

#define VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO 1000207003u

typedef struct VkTimelineSemaphoreSubmitInfo {
    VkStructureType sType;
    const void *pNext;
    uint32_t waitSemaphoreValueCount;
    const uint64_t *pWaitSemaphoreValues;
    uint32_t signalSemaphoreValueCount;
    const uint64_t *pSignalSemaphoreValues;
} VkTimelineSemaphoreSubmitInfo;

typedef struct VkFenceCreateInfo {
    VkStructureType sType;
    const void *pNext;
    VkFlags flags;
} VkFenceCreateInfo;

typedef union VkClearColorValue { float float32[4]; int32_t int32[4]; uint32_t uint32[4]; } VkClearColorValue;
typedef struct VkImageSubresourceRange {
    VkFlags aspectMask;
    uint32_t baseMipLevel;
    uint32_t levelCount;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} VkImageSubresourceRange;

typedef struct VkImageMemoryBarrier {
    VkStructureType sType;
    const void *pNext;
    VkFlags srcAccessMask;
    VkFlags dstAccessMask;
    VkImageLayout oldLayout;
    VkImageLayout newLayout;
    uint32_t srcQueueFamilyIndex;
    uint32_t dstQueueFamilyIndex;
    VkImage image;
    VkImageSubresourceRange subresourceRange;
} VkImageMemoryBarrier;

#define VK_ACCESS_TRANSFER_WRITE_BIT       0x00001000
#define VK_ACCESS_TRANSFER_READ_BIT        0x00000800
#define VK_PIPELINE_STAGE_TRANSFER_BIT     0x00000800
#define VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT 0x00000200
#define VK_COMMAND_POOL_CREATE_TRANSIENT_BIT 0x00000001

#ifdef __cplusplus
}
#endif

#endif /* VFL_VK_TYPES_MIN_H */
