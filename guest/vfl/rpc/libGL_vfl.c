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
#include <stdlib.h>
#include "gl_immediate.c"
#include "gl_immediate_rt.c"

/* glReadPixels：走 VFL_OP_READ_PIXELS 专用 opcode（host 侧 glReadPixels 读到
 * result 缓冲再回传）。只支持 RGBA/UNSIGNED_BYTE；其他格式回退到真实 GL。 */
void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height,
                  GLenum format, GLenum type, void *data) {
	if (!data || width <= 0 || height <= 0) return;
	if (format == 0x1908 /*GL_RGBA*/ && type == 0x1401 /*GL_UNSIGNED_BYTE*/) {
		int32_t params[4] = { x, y, width, height };
		uint32_t rlen = (uint32_t)width * (uint32_t)height * 4u;
		uint8_t *tmp = (uint8_t *)malloc(rlen);
		if (tmp == NULL) return;
		if (vfl_rpc_call(VFL_OP_READ_PIXELS, params, sizeof(params), tmp, &rlen) == 0
			&& rlen > 0) {
			memcpy(data, tmp, rlen);
		}
		free(tmp);
		return;
	}
	typedef void (*_fn)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void *);
	static _fn real = NULL;
	if (!real) real = (_fn)dlsym(RTLD_NEXT, "glReadPixels");
	if (real) real(x, y, width, height, format, type, data);
}
