/* SPDX-License-Identifier: Apache-2.0
 * VFL Vulkan 转发 opcode 定义（新增文件，不修改 vfl_rpc_protocol.h）。
 *
 * 所有 opcode 落在 VFL_OP_VK_BASE = 0x2000 段内。
 * 分段：
 *   0x0000-0x00FF 生命周期/查询/资源（P0）
 *   0x0100-0x01FF 命令录制与提交（P0/P1）
 *   0x0200-0x02FF 内存 / blob 上传下载（P1）
 *   0x0300-0x03FF WSI / swapchain（P1）
 *   0x0400-0xFFFF 由 vk.xml 生成器分配（P2）
 */
#ifndef VFL_VK_OPCODES_H
#define VFL_VK_OPCODES_H

#include <stdint.h>
#include "vfl_rpc_protocol.h"   /* VFL_OP_VK_BASE（现有文件，只读引用） */

#define VFL_VK_WIRE_MAGIC   0x4B4C4656U   /* 'VFLK' little-endian */
#define VFL_VK_WIRE_VERSION 1u

/* 单帧内联上限；超过则走 blob 表（见 vk_wire.h） */
#define VFL_VK_INLINE_LIMIT 8192u
#define VFL_VK_BLOB_CHUNK_SIZE 32768u
#define VFL_VK_RESULT_LIMIT (4u * 1024u * 1024u)

/* 将段内编号映射为协议 opcode */
#define VFL_VK_OP(n) ((uint32_t)(VFL_OP_VK_BASE + (uint32_t)(n)))

typedef enum VFLVkOpcode {
    /* ---- 0x0000: global / instance / device 生命周期 ---- */
    VFL_VK_CREATE_INSTANCE                 = 0x0000,
    VFL_VK_DESTROY_INSTANCE                = 0x0001,
    VFL_VK_ENUM_INSTANCE_EXTENSIONS        = 0x0002,
    VFL_VK_ENUM_INSTANCE_LAYERS            = 0x0003,
    VFL_VK_ENUM_PHYSICAL_DEVICES           = 0x0004,
    VFL_VK_GET_PHYSICAL_DEVICE_PROPERTIES  = 0x0005,
    VFL_VK_GET_QUEUE_FAMILY_PROPERTIES     = 0x0006,
    VFL_VK_GET_MEMORY_PROPERTIES           = 0x0007,
    VFL_VK_GET_PHYSICAL_DEVICE_FEATURES    = 0x0008,
    VFL_VK_ENUM_DEVICE_EXTENSIONS          = 0x0009,
    VFL_VK_CREATE_DEVICE                   = 0x000A,
    VFL_VK_DESTROY_DEVICE                  = 0x000B,
    VFL_VK_GET_DEVICE_QUEUE                = 0x000C,
    VFL_VK_DEVICE_WAIT_IDLE                = 0x000D,
    VFL_VK_QUEUE_WAIT_IDLE                 = 0x000E,

    /* ---- 0x0010: 资源（P0） ---- */
    VFL_VK_CREATE_IMAGE                    = 0x0010,
    VFL_VK_DESTROY_IMAGE                   = 0x0011,
    VFL_VK_GET_IMAGE_MEMORY_REQUIREMENTS   = 0x0012,
    VFL_VK_ALLOCATE_MEMORY                 = 0x0013,
    VFL_VK_BIND_IMAGE_MEMORY               = 0x0014,
    VFL_VK_FREE_MEMORY                     = 0x0015,
    VFL_VK_CREATE_COMMAND_POOL             = 0x0016,
    VFL_VK_DESTROY_COMMAND_POOL            = 0x0017,
    VFL_VK_ALLOCATE_COMMAND_BUFFERS        = 0x0018,
    VFL_VK_FREE_COMMAND_BUFFERS            = 0x0019,

    /* ---- 0x0020: 同步（P0/P1） ---- */
    VFL_VK_CREATE_FENCE                    = 0x0020,
    VFL_VK_DESTROY_FENCE                   = 0x0021,
    VFL_VK_RESET_FENCES                    = 0x0022,
    VFL_VK_WAIT_FOR_FENCES                 = 0x0023,
    VFL_VK_CREATE_SEMAPHORE                = 0x0024,
    VFL_VK_DESTROY_SEMAPHORE               = 0x0025,

    /* ---- 0x0100: 命令录制与提交 ---- */
    VFL_VK_BEGIN_COMMAND_BUFFER            = 0x0100,
    VFL_VK_END_COMMAND_BUFFER              = 0x0101,   /* 携带 P0 录制的命令 blob */
    VFL_VK_CMD_RECORD                      = 0x0102,   /* P1 单条命令 blob（调试用） */
    VFL_VK_QUEUE_SUBMIT                    = 0x0103,

    /* ---- 0x0200: 内存 / blob ---- */
    VFL_VK_BLOB_BEGIN                      = 0x0200,
    VFL_VK_BLOB_CHUNK                      = 0x0201,
    VFL_VK_MEMORY_WRITE                    = 0x0202,
    VFL_VK_MEMORY_READ                     = 0x0203,
    VFL_VK_READ_PIXELS                     = 0x0204,   /* image ID + rect → RGBA blob */
    /* 影子缓冲映射（guest 不能直接访问 host 映射指针） */
    VFL_VK_MAP_MEMORY                      = 0x0028,
    VFL_VK_UNMAP_MEMORY                    = 0x0029,
    VFL_VK_GEN_LOOKUP                      = 0x002A,   /* 查询 host 是否实现某 Vulkan 函数 */
    VFL_VK_NOTE_EMULATED_SEM               = 0x002B,
    VFL_VK_NOTE_SCANOUT                    = 0x002C,   /* 通知 host：scanout image id + w/h */

    /* ---- 0x0300: 虚拟 WSI（P1） ---- */
    VFL_VK_CREATE_SURFACE                  = 0x0300,
    VFL_VK_DESTROY_SURFACE                 = 0x0301,
    VFL_VK_CREATE_SWAPCHAIN                = 0x0302,
    VFL_VK_DESTROY_SWAPCHAIN               = 0x0303,
    VFL_VK_ACQUIRE_NEXT_IMAGE              = 0x0304,
    VFL_VK_QUEUE_PRESENT                   = 0x0305,

    /* ---- 0x0400+: 生成器分配（P2） ---- */
    VFL_VK_OPCODE_GENERATED_BASE           = 0x0400
} VFLVkOpcode;

/* status 负值约定：0 成功；-1..-14 对齐 VkResult 常用错误；-100 未实现 */
enum {
    VFL_VK_STATUS_OK                    = 0,
    VFL_VK_STATUS_ERROR_OUT_OF_HOST_MEM = -1,
    VFL_VK_STATUS_ERROR_OUT_OF_DEVICE   = -2,
    VFL_VK_STATUS_ERROR_INCOMPAT_DRIVER = -3,
    VFL_VK_STATUS_ERROR_EXT_NOT_PRESENT = -4,
    VFL_VK_STATUS_ERROR_FEATURE_ABSENT  = -5,
    VFL_VK_STATUS_ERROR_DEVICE_LOST     = -6,
    VFL_VK_STATUS_ERROR_INITIALIZATION_FAILED = -7,
    VFL_VK_STATUS_ERROR_TOO_MANY_OBJECTS = -8,
    VFL_VK_STATUS_ERROR_INVALID_HANDLE  = -20,
    VFL_VK_STATUS_ERROR_BAD_PAYLOAD     = -21,
    VFL_VK_STATUS_NOT_IMPLEMENTED       = -100
};

/* handle 类型 tag（高 16 位；0x5646 = "VF" 便于日志识别） */
typedef enum VFLVkHandleType {
    VFL_VK_HANDLE_NONE          = 0,
    VFL_VK_HANDLE_INSTANCE      = 1,
    VFL_VK_HANDLE_PHYSICAL_DEV  = 2,
    VFL_VK_HANDLE_DEVICE        = 3,
    VFL_VK_HANDLE_QUEUE         = 4,
    VFL_VK_HANDLE_COMMAND_BUFFER= 5,
    VFL_VK_HANDLE_IMAGE         = 6,
    VFL_VK_HANDLE_BUFFER        = 7,
    VFL_VK_HANDLE_DEVICE_MEMORY = 8,
    VFL_VK_HANDLE_COMMAND_POOL  = 9,
    VFL_VK_HANDLE_FENCE         = 10,
    VFL_VK_HANDLE_SEMAPHORE     = 11,
    VFL_VK_HANDLE_RENDER_PASS   = 12,
    VFL_VK_HANDLE_FRAMEBUFFER   = 13,
    VFL_VK_HANDLE_IMAGE_VIEW    = 14,
    VFL_VK_HANDLE_PIPELINE      = 15,
    VFL_VK_HANDLE_PIPELINE_LAYOUT=16,
    VFL_VK_HANDLE_DESC_SET_LAYOUT=17,
    VFL_VK_HANDLE_DESC_POOL     = 18,
    VFL_VK_HANDLE_DESC_SET      = 19,
    VFL_VK_HANDLE_SAMPLER       = 20,
    VFL_VK_HANDLE_SHADER_MODULE = 21,
    VFL_VK_HANDLE_SURFACE       = 22,
    VFL_VK_HANDLE_SWAPCHAIN     = 23,
    VFL_VK_HANDLE_EVENT         = 24,
    VFL_VK_HANDLE_QUERY_POOL    = 25,
    VFL_VK_HANDLE_LAST          = 256   /* 生成代码用 100+ 的 VFL_VK_HT_* 类型 */
} VFLVkHandleType;

#define VFL_VK_HANDLE_TAG_PREFIX 0x5646u
#define VFL_VK_HANDLE_TAG_SHIFT  48u
#define VFL_VK_HANDLE_ID_MASK    0x0000FFFFFFFFFFFFULL

#endif /* VFL_VK_OPCODES_H */
