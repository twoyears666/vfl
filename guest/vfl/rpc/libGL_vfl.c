/* SPDX-License-Identifier: Apache-2.0
 * guest 侧 libGL override：拦截 GL 函数，通过 vsock RPC 转发到 host ANGLE。
 * 用 LD_PRELOAD 注入，不改系统文件，兼容所有发行版。
 *
 * 666 个核心 GL 函数由 gl_stubs.c（gen_full.py 从 gl.xml 生成）提供，
 * RPC 失败时 fallback 到本地 libGL（dlsym RTLD_NEXT）。
 */
#define _GNU_SOURCE
#include "vfl_rpc_protocol.h"
#include "vfl_rpc_client.c"
#include "gl_types.h"
#include "gl_stub_runtime.h"
#include "gl_stubs.c"
#include "gl_immediate.c"
#include "gl_immediate_rt.c"
