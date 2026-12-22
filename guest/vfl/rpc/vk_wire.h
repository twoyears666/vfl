/* SPDX-License-Identifier: Apache-2.0
 * Vulkan RPC wire 格式（新增文件）。
 *
 * 设计原则：
 *  - 所有结构固定宽度、小端、1 字节 packing，guest x86_64 与 host arm64e 布局一致；
 *  - 不直接传 Vulkan 原始结构体（避免对齐/扩展差异），用紧凑 packed 结构；
 *  - 指针类参数一律拆成「长度前缀 + 数据」或 blob 引用，host 侧重建到 arena。
 */
#ifndef VFL_VK_WIRE_H
#define VFL_VK_WIRE_H

#include <stdint.h>
#include "vk_opcodes.h"

#pragma pack(push, 1)

/* 每个 payload 的公共头（紧跟在 VFLRpcRequestHeader 之后） */
typedef struct VFLVkWireMeta {
    uint32_t magic;       /* VFL_VK_WIRE_MAGIC */
    uint16_t version;     /* VFL_VK_WIRE_VERSION */
    uint16_t flags;       /* bit0=含 blob, bit1=需要大 result, bit2=命令流 */
    uint32_t blob_count;  /* 后续 VFLVkBlobRef 数量 */
} VFLVkWireMeta;

/* blob 表项：data 区里的偏移/长度都相对整个 payload 起点 */
typedef struct VFLVkBlobRef {
    uint32_t id;
    uint32_t offset;
    uint32_t length;
} VFLVkBlobRef;

/* 长度前缀字符串（不含 NUL） */
typedef struct VFLVkPackedString {
    uint32_t length;
    /* length bytes follow */
} VFLVkPackedString;

/* 扩展属性 */
typedef struct VFLVkPackedExtension {
    char     name[256];
    uint32_t specVersion;
} VFLVkPackedExtension;

/* 队列族属性（VkQueueFamilyProperties 的紧凑投影） */
typedef struct VFLVkPackedQueueFamily {
    uint32_t queueFlags;
    uint32_t queueCount;
    uint32_t timestampValidBits;
    uint32_t minGranularityWidth;
    uint32_t minGranularityHeight;
    uint32_t minGranularityDepth;
} VFLVkPackedQueueFamily;

/* 内存属性 */
typedef struct VFLVkPackedMemoryType {
    uint32_t propertyFlags;
    uint32_t heapIndex;
} VFLVkPackedMemoryType;

typedef struct VFLVkPackedMemoryHeap {
    uint64_t size;
    uint32_t flags;
} VFLVkPackedMemoryHeap;

/* 物理设备头部；其后依次是 queueFamilyCount 个 QueueFamily、
 * memoryTypeCount 个 MemoryType、memoryHeapCount 个 MemoryHeap、
 * extensionCount 个 Extension。 */
typedef struct VFLVkPackedPhysicalDevice {
    char     deviceName[256];
    char     deviceType[32];
    uint32_t vendorID;
    uint32_t deviceID;
    uint32_t apiVersion;
    uint32_t queueFamilyCount;
    uint32_t memoryTypeCount;
    uint32_t memoryHeapCount;
    uint32_t extensionCount;
} VFLVkPackedPhysicalDevice;

/* vkGetImageMemoryRequirements / vkGetBufferMemoryRequirements 结果 */
typedef struct VFLVkPackedMemoryRequirements {
    uint64_t size;
    uint64_t alignment;
    uint32_t memoryTypeBits;
} VFLVkPackedMemoryRequirements;

/* 像素回传区域 */
typedef struct VFLVkPackedRect {
    int32_t  x;
    int32_t  y;
    uint32_t width;
    uint32_t height;
} VFLVkPackedRect;

/* ---- P0 命令流：vkEndCommandBuffer 一次打包多条命令 ---- */
typedef enum VFLVkCmdOp {
    VFL_VK_CMD_NOP                = 0,
    VFL_VK_CMD_PIPELINE_BARRIER   = 1,
    VFL_VK_CMD_CLEAR_COLOR_IMAGE  = 2,
    VFL_VK_CMD_BEGIN_RENDER_PASS  = 3,
    VFL_VK_CMD_END_RENDER_PASS    = 4,
    VFL_VK_CMD_BIND_PIPELINE      = 5,
    VFL_VK_CMD_SET_VIEWPORT       = 6,
    VFL_VK_CMD_SET_SCISSOR        = 7,
    VFL_VK_CMD_DRAW               = 8,
    VFL_VK_CMD_DRAW_INDEXED       = 9,
    VFL_VK_CMD_COPY_BUFFER_TO_IMAGE = 10,
    VFL_VK_CMD_COPY_IMAGE_TO_BUFFER = 11,
    VFL_VK_CMD_PIPELINE_BARRIER2  = 12,
    VFL_VK_CMD_LAST
} VFLVkCmdOp;

typedef struct VFLVkCmdHeader {
    uint16_t op;
    uint16_t reserved;
    uint32_t payload_len;
} VFLVkCmdHeader;

/* P0: vkCmdPipelineBarrier 的紧凑参数 */
typedef struct VFLVkCmdBarrierPacked {
    uint32_t srcStageMask;
    uint32_t dstStageMask;
    uint32_t srcAccessMask;
    uint32_t dstAccessMask;
    uint32_t oldLayout;
    uint32_t newLayout;
    uint32_t imageHandleLo;
    uint32_t imageHandleHi;
    uint32_t aspectMask;
    uint32_t baseMipLevel;
    uint32_t levelCount;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} VFLVkCmdBarrierPacked;

/* P0: vkCmdClearColorImage 的紧凑参数 */
typedef struct VFLVkCmdClearPacked {
    uint32_t imageHandleLo;
    uint32_t imageHandleHi;
    float    color[4];
    uint32_t aspectMask;
    uint32_t baseMipLevel;
    uint32_t levelCount;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} VFLVkCmdClearPacked;

#pragma pack(pop)

/* ---- P2 元数据驱动序列化描述符（由 vk.xml 生成器填充） ---- */
typedef enum VFLVkMemberKind {
    VFL_VK_MEM_SCALAR = 0,
    VFL_VK_MEM_HANDLE,
    VFL_VK_MEM_STRING,
    VFL_VK_MEM_ARRAY,
    VFL_VK_MEM_STRUCT_PTR,
    VFL_VK_MEM_PNEXT,
    VFL_VK_MEM_BLOB
} VFLVkMemberKind;

typedef struct VFLVkMemberDesc {
    uint16_t offset;          /* 成员在结构体中的偏移 */
    uint16_t size;            /* 标量/元素大小 */
    uint8_t  kind;            /* VFLVkMemberKind */
    uint8_t  len_source;      /* 0..N: 参数索引；0x80..: 结构体成员索引 */
    uint16_t element_desc;    /* 结构体描述符下标；0xFFFF 表示标量 */
} VFLVkMemberDesc;

typedef struct VFLVkStructDesc {
    uint32_t sType;           /* 0 表示顶层/无 sType */
    uint16_t member_count;
    uint16_t reserved;
    VFLVkMemberDesc members[16];
} VFLVkStructDesc;

/* 两遍序列化接口（P0 手写特化，P2 由描述符驱动） */
typedef struct VFLVkWireWriter {
    uint8_t *base;
    uint32_t capacity;
    uint32_t off;
} VFLVkWireWriter;

typedef struct VFLVkWireReader {
    const uint8_t *base;
    uint32_t length;
    uint32_t off;
} VFLVkWireReader;

#endif /* VFL_VK_WIRE_H */
