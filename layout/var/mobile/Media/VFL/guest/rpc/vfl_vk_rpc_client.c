/* SPDX-License-Identifier: Apache-2.0
 * guest Vulkan RPC client 骨架实现。
 * 传输仍复用现有协议帧：每次 call 新建 vsock 连接（host 端一请求一连接）。
 */
#include "vfl_vk_rpc_client.h"
#include "vfl_rpc_protocol.h"
#include "vk_opcodes.h"
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>

#ifndef AF_VSOCK
#define AF_VSOCK 40
#endif
struct sockaddr_vm {
    unsigned short svm_family;
    unsigned short svm_reserved1;
    unsigned int   svm_port;
    unsigned int   svm_cid;
    unsigned char  svm_zero[16];
};
#define VMADDR_CID_HOST 2

static uint32_t g_seq = 0;
static uint32_t g_blob_id = 1;

/* blob id 只在 guest 进程内自增；host 的 blob 表是全局的，多进程客户端
 * （Xorg/kwin/plasmashell）都会从 1 开始 → 互相覆盖对方的命令流。
 * 用 pid 派生的随机基数保证跨进程不撞号。 */
static uint32_t blob_id_base(void) {
    static uint32_t base;
    uint32_t b = __atomic_load_n(&base, __ATOMIC_ACQUIRE);
    if (!b) {
        b = ((uint32_t)getpid() * 2654435761u) | 1u;
        uint32_t zero = 0;
        __atomic_compare_exchange_n(&base, &zero, b, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
        b = __atomic_load_n(&base, __ATOMIC_ACQUIRE);
    }
    return b;
}

static int connect_once(void) {
    int fd = socket(AF_VSOCK, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    struct sockaddr_vm addr;
    memset(&addr, 0, sizeof(addr));
    addr.svm_family = AF_VSOCK;
    addr.svm_port = VFL_VSOCK_PORT;      /* 6666 */
    addr.svm_cid = VMADDR_CID_HOST;      /* 2 */
    if (connect(fd, (const struct sockaddr *)&addr, sizeof(addr)) < 0) {
        close(fd);
        return -1;
    }
    return fd;
}

static int read_full(int fd, void *buf, size_t n) {
    size_t off = 0;
    while (off < n) {
        ssize_t r = read(fd, (char *)buf + off, n - off);
        if (r <= 0) return -1;
        off += (size_t)r;
    }
    return 0;
}

static int write_full(int fd, const void *buf, size_t n) {
    size_t off = 0;
    while (off < n) {
        ssize_t w = write(fd, (const char *)buf + off, n - off);
        if (w <= 0) return -1;
        off += (size_t)w;
    }
    return 0;
}

/* 每线程复用一条 vsock 连接：每次调用新建连接会让 VZ 的 vsock 设备承受
 * 每秒成百上千次连接（桌面启动时），既慢又容易触发 VMM 内部崩溃。 */
static __thread int t_fd = -1;

int vfl_vk_rpc_call(uint32_t opcode, const void *params, uint32_t plen,
                    void *result, uint32_t *rlen) {
    for (int attempt = 0; attempt < 2; ++attempt) {
        int fd = t_fd;
        if (fd < 0) {
            fd = connect_once();
            if (fd < 0) return -1;
            t_fd = fd;
        }
        uint32_t seq = __atomic_add_fetch(&g_seq, 1, __ATOMIC_SEQ_CST);
        VFLRpcRequestHeader req = {
            .magic = VFL_RPC_MAGIC,
            .seq = seq,
            .opcode = opcode,
            .payload_len = plen
        };
        if (write_full(fd, &req, sizeof(req)) != 0 ||
            (plen > 0 && write_full(fd, params, plen) != 0)) {
            /* 连接可能已被服务端空闲回收：重连后重试一次（尚未发出/未处理） */
            close(fd); t_fd = -1;
            continue;
        }
        VFLRpcResponseHeader resp;
        if (read_full(fd, &resp, sizeof(resp)) != 0) { close(fd); t_fd = -1; return -1; }
        if (resp.magic != VFL_RPC_MAGIC || resp.seq != seq ||
            resp.opcode != opcode) { close(fd); t_fd = -1; return -1; }
        int status = resp.status;
        if (status == 0 && resp.result_len > 0 && result && rlen) {
            uint32_t want = resp.result_len < *rlen ? resp.result_len : *rlen;
            if (read_full(fd, result, want) != 0) { close(fd); t_fd = -1; return -1; }
            *rlen = want;
        }
        return status;
    }
    return -1;
}

int vfl_vk_rpc_blob_begin(uint32_t *blob_id) {
    if (!blob_id) return -1;
    uint32_t id = blob_id_base() + __atomic_add_fetch(&g_blob_id, 1, __ATOMIC_SEQ_CST);
    uint32_t payload[2] = { id, 0 };   /* id, total_len（CHUNK 累加） */
    int rc = vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_BLOB_BEGIN), payload,
                             sizeof(payload), NULL, NULL);
    if (rc == 0) *blob_id = id;
    return rc;
}

int vfl_vk_rpc_blob_chunk(uint32_t blob_id, const void *data, uint32_t len) {
    if (!data || len == 0 || len > VFL_VK_BLOB_CHUNK_SIZE) return -1;
    uint8_t buf[8 + VFL_VK_BLOB_CHUNK_SIZE];
    memcpy(buf, &blob_id, 4);
    memcpy(buf + 4, &len, 4);
    memcpy(buf + 8, data, len);
    return vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_BLOB_CHUNK), buf, 8 + len,
                           NULL, NULL);
}

int vfl_vk_rpc_blob_send(const void *data, uint32_t len, uint32_t *blob_id) {
    uint32_t id = 0;
    int rc = vfl_vk_rpc_blob_begin(&id);
    if (rc != 0) return rc;
    const uint8_t *p = (const uint8_t *)data;
    while (len > 0) {
        uint32_t n = len > VFL_VK_BLOB_CHUNK_SIZE ? VFL_VK_BLOB_CHUNK_SIZE : len;
        rc = vfl_vk_rpc_blob_chunk(id, p, n);
        if (rc != 0) return rc;
        p += n;
        len -= n;
    }
    if (blob_id) *blob_id = id;
    return 0;
}

int vfl_vk_rpc_blob_release(uint32_t blob_id) {
    return vfl_vk_rpc_call(VFL_VK_OP(VFL_VK_BLOB_BEGIN), &blob_id,
                           sizeof(blob_id), NULL, NULL); /* TODO: 独立 RELEASE opcode */
}
