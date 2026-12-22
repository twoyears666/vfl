/* SPDX-License-Identifier: Apache-2.0
 * guest 侧立即模式运行时（glBegin/glEnd 顶点累积 + 一次 RPC 到 host）。
 * ANGLE 是 GLES 实现，没有 glBegin/glVertex3f 这类桌面 GL 立即模式；
 * 这层把顶点攒成数组，host 用 ANGLE 的 GLES1 client arrays 画（仍然走 Metal）。
 */
#ifndef GL_IMMEDIATE_H
#define GL_IMMEDIATE_H
#include "gl_types.h"

void vfl_imm_begin(GLenum mode);
void vfl_imm_end(void);
void vfl_imm_vertex(float x, float y, float z);
void vfl_imm_color(float r, float g, float b, float a);
void vfl_imm_normal(float x, float y, float z);
void vfl_imm_texcoord(float s, float t);
#endif
