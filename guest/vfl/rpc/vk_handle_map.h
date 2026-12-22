/* SPDX-License-Identifier: Apache-2.0
 * guest IC D 侧 Vulkan handle 映射（新增文件）。
 *
 * ICD 返回给 loader 的永远是类型化 64 位 ID，不是 host 指针。
 * loader 会包裹 dispatchable handle，所以 ID 必须稳定且可重复解包。
 */
#ifndef VFL_VK_HANDLE_MAP_H
#define VFL_VK_HANDLE_MAP_H

#include <stdint.h>
#include "vk_opcodes.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct VFLVkHandleEntry {
    uint64_t id;
    uint32_t type;       /* VFLVkHandleType */
    uint64_t parent_id;  /* 0 = 无父对象 */
    uint32_t refcount;
    uint32_t host_valid; /* host 是否确认创建成功 */
} VFLVkHandleEntry;

/* 固定容量骨架；P2 可改成 hash 表。 */
#define VFL_VK_HANDLE_CAPACITY 4096u

void vfl_vk_handle_map_init(void);
void vfl_vk_handle_map_shutdown(void);

/* 分配一个新 ID。成功返回 0，*out_id 为 (tag<<48)|serial。 */
int  vfl_vk_handle_alloc(uint32_t type, uint64_t parent_id, uint64_t *out_id);

/* 查找；type/parent 可为 NULL。 */
int  vfl_vk_handle_lookup(uint64_t id, uint32_t *type, uint64_t *parent_id);

/* 标记 host 已创建成功（RPC 成功后调用）。 */
int  vfl_vk_handle_mark_valid(uint64_t id);

/* 引用计数 -1；归零后移除条目。 */
int  vfl_vk_handle_release(uint64_t id);

/* 级联释放：删除 root 及其所有后代（vkDestroyInstance/Device 用）。 */
int  vfl_vk_handle_release_tree(uint64_t root_id);

uint32_t vfl_vk_handle_type(uint64_t id);
int      vfl_vk_handle_is_valid(uint64_t id);

/* 便于日志/断言：把 ID 拆成 tag + serial。 */
#define VFL_VK_HANDLE_TAG(id)  ((uint32_t)(((uint64_t)(id)) >> VFL_VK_HANDLE_TAG_SHIFT))
#define VFL_VK_HANDLE_SERIAL(id) ((uint64_t)(id) & VFL_VK_HANDLE_ID_MASK)

#ifdef __cplusplus
}
#endif

#endif /* VFL_VK_HANDLE_MAP_H */
