/* SPDX-License-Identifier: Apache-2.0
 * Vulkan 转发 marshalling 运行时（guest/host 共用）。
 * 序列化格式与 vk_gen_stubs.c / VFLVKGenDispatch.c 严格对称。
 */
#ifndef VK_MARSHAL_H
#define VK_MARSHAL_H
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    uint8_t *buf;
    uint32_t off, cap;
    int err;
} VflVkWriter;

typedef struct {
    const uint8_t *buf;
    uint32_t off, len;
} VflVkReader;

static void vfl_vk_w_bytes(VflVkWriter *w, const void *p, uint32_t n) {
    if (n == 0 || w->err) return;
    if (!w->buf || w->off + n > w->cap) { w->err = 1; return; }
    memcpy(w->buf + w->off, p, n);
    w->off += n;
}
static void vfl_vk_w_u32(VflVkWriter *w, uint32_t v) { vfl_vk_w_bytes(w, &v, 4); }
static void vfl_vk_w_u64(VflVkWriter *w, uint64_t v) { vfl_vk_w_bytes(w, &v, 8); }

static void vfl_vk_r_bytes(VflVkReader *r, void *p, uint32_t n) {
    if (n == 0) return;
    if (!r->buf || r->off + n > r->len) { memset(p, 0, n); return; }
    memcpy(p, r->buf + r->off, n);
    r->off += n;
}
static void vfl_vk_r_u32(VflVkReader *r, uint32_t *v) { vfl_vk_r_bytes(r, v, 4); }
static void vfl_vk_r_u64(VflVkReader *r, uint64_t *v) { vfl_vk_r_bytes(r, v, 8); }

/* guest 侧 RPC 调用（libvulkan_vfl.c 提供） */
int vfl_vk_gen_call(uint32_t opcode, const void *params, uint32_t plen,
                    void *result, uint32_t *rlen);

#endif
