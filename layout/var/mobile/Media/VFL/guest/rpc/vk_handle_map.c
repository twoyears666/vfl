/* SPDX-License-Identifier: Apache-2.0
 * guest Vulkan handle 表骨架实现（线性表 + 互斥锁；P2 换 hash）。
 */
#include "vk_handle_map.h"
#include "vk_gen_handles.h"
#include <pthread.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

static VFLVkHandleEntry g_entries[VFL_VK_HANDLE_CAPACITY];
static uint64_t g_serial = 1;

/* 多个 guest 进程（Xorg/kwin/plasmashell/应用）的 calloc 地址可能相同，
 * 而 host 镜像表按句柄数值索引 → 跨进程撞号会互相销毁对象（vkDestroyBuffer
 * SIGBUS / 描述符集镜像缺失）。给非 dispatchable 句柄加进程唯一高 16 位标签。 */
static uint16_t g_proc_tag = 0;
static uint16_t proc_tag(void) {
    if (!g_proc_tag) {
        uint32_t pid = (uint32_t)getpid();
        uint32_t t = (VFL_VK_HANDLE_TAG_PREFIX ^ (pid * 2654435761u)) & 0x7FFFu;
        g_proc_tag = (uint16_t)(t | 0x8000u);
    }
    return g_proc_tag;
}

static int is_dispatchable(uint32_t type) {
    return type == VFL_VK_HANDLE_INSTANCE || type == VFL_VK_HANDLE_PHYSICAL_DEV ||
           type == VFL_VK_HANDLE_DEVICE || type == VFL_VK_HANDLE_QUEUE ||
           type == VFL_VK_HANDLE_COMMAND_BUFFER ||
           type == VFL_VK_HT_VkInstance || type == VFL_VK_HT_VkPhysicalDevice ||
           type == VFL_VK_HT_VkDevice || type == VFL_VK_HT_VkQueue ||
           type == VFL_VK_HT_VkCommandBuffer;
}
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

void vfl_vk_handle_map_init(void) {
    pthread_mutex_lock(&g_lock);
    memset(g_entries, 0, sizeof(g_entries));
    g_serial = 1;
    pthread_mutex_unlock(&g_lock);
}

void vfl_vk_handle_map_shutdown(void) {
    pthread_mutex_lock(&g_lock);
    memset(g_entries, 0, sizeof(g_entries));
    pthread_mutex_unlock(&g_lock);
}

static VFLVkHandleEntry *find_locked(uint64_t id) {
    for (uint32_t i = 0; i < VFL_VK_HANDLE_CAPACITY; ++i) {
        if (g_entries[i].id == id && g_entries[i].refcount != 0)
            return &g_entries[i];
    }
    return NULL;
}

int vfl_vk_handle_alloc(uint32_t type, uint64_t parent_id, uint64_t *out_id) {
    if (!out_id || type == 0 || type >= VFL_VK_HANDLE_LAST) return -1;
    int rc = -1;
    pthread_mutex_lock(&g_lock);
    for (uint32_t i = 0; i < VFL_VK_HANDLE_CAPACITY; ++i) {
        if (g_entries[i].refcount == 0) {
            /* Vulkan loader 会在 dispatchable handle 第一字写 dispatch 指针，
             * 并在接口版本 >=5 时校验 ICD_LOADER_MAGIC（vk_icd.h）。
             * 所以 handle 必须指向可写内存，且第一字初始化为 magic。 */
            uint32_t *blk = (uint32_t *)calloc(4, sizeof(uint32_t));
            if (!blk) break;
            blk[0] = 0x01CDC0DEu;   /* ICD_LOADER_MAGIC */
            uint64_t id = (uint64_t)blk;
            if (!is_dispatchable(type))
                id |= ((uint64_t)proc_tag() << VFL_VK_HANDLE_TAG_SHIFT);
            memset(&g_entries[i], 0, sizeof(g_entries[i]));
            g_entries[i].id = id;
            g_entries[i].type = type;
            g_entries[i].parent_id = parent_id;
            g_entries[i].refcount = 1;
            g_entries[i].host_valid = 0;
            *out_id = id;
            rc = 0;
            break;
        }
    }
    pthread_mutex_unlock(&g_lock);
    return rc;
}

int vfl_vk_handle_lookup(uint64_t id, uint32_t *type, uint64_t *parent_id) {
    int rc = -1;
    pthread_mutex_lock(&g_lock);
    VFLVkHandleEntry *e = find_locked(id);
    if (e) {
        if (type) *type = e->type;
        if (parent_id) *parent_id = e->parent_id;
        rc = 0;
    }
    pthread_mutex_unlock(&g_lock);
    return rc;
}

int vfl_vk_handle_mark_valid(uint64_t id) {
    int rc = -1;
    pthread_mutex_lock(&g_lock);
    VFLVkHandleEntry *e = find_locked(id);
    if (e) { e->host_valid = 1; rc = 0; }
    pthread_mutex_unlock(&g_lock);
    return rc;
}

int vfl_vk_handle_release(uint64_t id) {
    int rc = -1;
    pthread_mutex_lock(&g_lock);
    VFLVkHandleEntry *e = find_locked(id);
    if (e) {
        if (e->refcount > 0 && --e->refcount == 0)
            memset(e, 0, sizeof(*e));
        rc = 0;
    }
    pthread_mutex_unlock(&g_lock);
    return rc;
}

int vfl_vk_handle_release_tree(uint64_t root_id) {
    if (!vfl_vk_handle_lookup(root_id, NULL, NULL)) return -1;
    pthread_mutex_lock(&g_lock);
    /* 先基于当前图求出闭包，再统一删除（避免删父后子找不到祖先）。 */
    uint8_t marked[VFL_VK_HANDLE_CAPACITY];
    memset(marked, 0, sizeof(marked));
    for (uint32_t i = 0; i < VFL_VK_HANDLE_CAPACITY; ++i)
        if (g_entries[i].id == root_id) marked[i] = 1;
    int changed = 1;
    while (changed) {
        changed = 0;
        for (uint32_t i = 0; i < VFL_VK_HANDLE_CAPACITY; ++i) {
            if (!marked[i] || g_entries[i].refcount == 0) continue;
            uint64_t pid = g_entries[i].parent_id;
            for (uint32_t j = 0; j < VFL_VK_HANDLE_CAPACITY; ++j) {
                if (marked[j] || g_entries[j].refcount == 0) continue;
                if (g_entries[j].id == pid) { marked[j] = 1; changed = 1; }
            }
        }
    }
    /* 祖先方向：只删除 root 及其后代，不删除 root 的祖先。 */
    for (uint32_t i = 0; i < VFL_VK_HANDLE_CAPACITY; ++i)
        if (marked[i]) memset(&g_entries[i], 0, sizeof(g_entries[i]));
    pthread_mutex_unlock(&g_lock);
    return 0;
}

uint32_t vfl_vk_handle_type(uint64_t id) {
    uint32_t type = 0;
    (void)vfl_vk_handle_lookup(id, &type, NULL);
    return type;
}

int vfl_vk_handle_is_valid(uint64_t id) {
    int rc = -1;
    pthread_mutex_lock(&g_lock);
    VFLVkHandleEntry *e = find_locked(id);
    if (e) rc = e->host_valid ? 1 : 0;
    pthread_mutex_unlock(&g_lock);
    return rc;
}
