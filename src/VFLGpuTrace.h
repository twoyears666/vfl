/* SPDX-License-Identifier: Apache-2.0
 * 【临时诊断模块，后续可整体删除】
 * 独立 GPU/3D 显示链路日志，不与其它模块共享全局状态。
 * 日志文件：/var/mobile/Media/VFL/gpu-trace.log
 *
 * 删除方式：
 *   1) 删除 src/VFLGpuTrace.c、src/VFLGpuTrace.h；
 *   2) 去掉 VFLVirtioGpu3D.c 里的 #include "VFLGpuTrace.h" 以及所有 VFLT* 宏调用
 *      （所有插入点都带标记注释 [VFL_GPU_TRACE]，可一键搜索清理）；
 *   3) 从 tools/build-vmm-compat.sh 的编译源列表里去掉 src/VFLGpuTrace.c。
 * 仅把 VFL_GPU_TRACE_ENABLED 改成 0 也能让所有调用点变成空语句。
 */
#ifndef VFLGpuTrace_h
#define VFLGpuTrace_h

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VFL_GPU_TRACE_ENABLED 1

#if VFL_GPU_TRACE_ENABLED

void VFLGpuTraceLog(const char *fmt, ...);
/* 频率限制：key 相同的日志最多 count 次且间隔至少 intervalMs。返回 1 表示本次放行。 */
int VFLGpuTraceAllow(uint32_t key, uint32_t maxCount, uint32_t intervalMs);
/* 像素摘要：平均色、非黑像素数、4x4 网格采样色，用于判断读回内容到底是什么 */
void VFLGpuTracePixels(const char *tag, uint32_t res, const uint8_t *px,
                       uint32_t w, uint32_t h, int isBGRA);
/* 解析一段 virgl SUBMIT_3D 命令流并记录关键命令（surface→资源 映射、FBO 绘制目标等） */
void VFLGpuTraceSubmit(uint32_t ctx, const uint8_t *buf, size_t bytes);

#define VFLT(...) VFLGpuTraceLog(__VA_ARGS__)
#define VFLT_ALLOW(key, count, ms) VFLGpuTraceAllow((key), (count), (ms))

#else

#define VFLT(...) ((void)0)
#define VFLT_ALLOW(key, count, ms) (0)

#endif

#ifdef __cplusplus
}
#endif

#endif /* VFLGpuTrace_h */
