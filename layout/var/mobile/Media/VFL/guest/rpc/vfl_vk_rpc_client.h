/* SPDX-License-Identifier: Apache-2.0
 * guest Vulkan 专用 RPC client（新增文件）。
 *
 * 与现有 vfl_rpc_client.c 的区别：
 *  - seq 用原子操作（Vulkan app 常多线程调用）；
 *  - 提供 blob 分块接口（SPIR-V / 顶点数据 / 回读像素）；
 *  - 不修改现有 client，避免影响已验证的 GL 路径。
 */
#ifndef VFL_VK_RPC_CLIENT_H
#define VFL_VK_RPC_CLIENT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 发送一个 opcode + payload，等待响应。result/rlen 可为 NULL。 */
int vfl_vk_rpc_call(uint32_t opcode, const void *params, uint32_t plen,
                    void *result, uint32_t *rlen);

/* blob 分块：先 BEGIN 得到 id，再若干 CHUNK；正式调用 payload 里引用 id。 */
int vfl_vk_rpc_blob_begin(uint32_t *blob_id);
int vfl_vk_rpc_blob_chunk(uint32_t blob_id, const void *data, uint32_t len);
int vfl_vk_rpc_blob_send(const void *data, uint32_t len, uint32_t *blob_id);

/* 释放 host 侧暂存 blob（可选，TTL 兜底）。 */
int vfl_vk_rpc_blob_release(uint32_t blob_id);

#ifdef __cplusplus
}
#endif

#endif /* VFL_VK_RPC_CLIENT_H */
