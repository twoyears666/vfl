// SPDX-License-Identifier: Apache-2.0
// VFL ANGLE 后端：在 VMM 进程里加载 ANGLE dylib，创建 EGL/Metal context，
// 执行 GL 命令。供 VFLRenderServer 调用。
#ifndef VFL_ANGLE_BACKEND_H
#define VFL_ANGLE_BACKEND_H
#include <stdint.h>

// 初始化 ANGLE（加载 dylib + eglInitialize + 创建 context/surface）。
// 返回 0 成功，负数是 EGL 错误。
int  VFLANGLEInit(void);
// 是否已初始化
int  VFLANGLEIsReady(void);
// 执行 GL 命令（opcode 见协议头，params 是打包的标量参数）。
int  VFLANGLECall(uint32_t opcode, const void *params, uint32_t plen,
                  void *result, uint32_t *rlen);
// 关闭
void VFLANGLEShutdown(void);
#endif
