/* SPDX-License-Identifier: Apache-2.0
 * 立即模式运行时（guest）：累积顶点，glEnd 时一次 RPC 发给 host。
 */
#include "gl_immediate.h"
#include "vfl_rpc_protocol.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int vfl_rpc_call(uint32_t opcode, const void *params, uint32_t plen,
                 void *result, uint32_t *rlen);

typedef struct {
    float x, y, z;
    float r, g, b, a;
    float nx, ny, nz;
    float s, t;
} VflImmVertex;

#define VFL_IMM_MAX 16384
static VflImmVertex g_imm[VFL_IMM_MAX];
static VflImmVertex g_imm_tmp[VFL_IMM_MAX * 2];
static int g_imm_count;
static GLenum g_imm_mode;
static int g_imm_active;
static float g_imm_color[4] = {1, 1, 1, 1};
static float g_imm_normal[3] = {0, 0, 1};
static float g_imm_tex[2] = {0, 0};

void vfl_imm_begin(GLenum mode) {
    g_imm_mode = mode;
    g_imm_count = 0;
    g_imm_active = 1;
}

void vfl_imm_vertex(float x, float y, float z) {
    if (!g_imm_active || g_imm_count >= VFL_IMM_MAX) return;
    VflImmVertex *v = &g_imm[g_imm_count++];
    v->x = x; v->y = y; v->z = z;
    v->r = g_imm_color[0]; v->g = g_imm_color[1];
    v->b = g_imm_color[2]; v->a = g_imm_color[3];
    v->nx = g_imm_normal[0]; v->ny = g_imm_normal[1]; v->nz = g_imm_normal[2];
    v->s = g_imm_tex[0]; v->t = g_imm_tex[1];
}

void vfl_imm_color(float r, float g, float b, float a) {
    g_imm_color[0] = r; g_imm_color[1] = g; g_imm_color[2] = b; g_imm_color[3] = a;
}
void vfl_imm_normal(float x, float y, float z) {
    g_imm_normal[0] = x; g_imm_normal[1] = y; g_imm_normal[2] = z;
}
void vfl_imm_texcoord(float s, float t) {
    g_imm_tex[0] = s; g_imm_tex[1] = t;
}

void vfl_imm_end(void) {
    if (!g_imm_active) return;
    g_imm_active = 0;
    int n = g_imm_count;
    g_imm_count = 0;
    if (n <= 0) return;

    /* 立即模式图元 → GLES 图元；GL_QUADS/QUAD_STRIP/POLYGON 展开成三角形。 */
    const VflImmVertex *src = g_imm;
    int m = n;
    GLenum mode = g_imm_mode;
    if (g_imm_mode == 0x0007 /*GL_QUADS*/) {
        int out = 0;
        for (int i = 0; i + 3 < n; i += 4) {
            g_imm_tmp[out++] = g_imm[i];
            g_imm_tmp[out++] = g_imm[i + 1];
            g_imm_tmp[out++] = g_imm[i + 2];
            g_imm_tmp[out++] = g_imm[i];
            g_imm_tmp[out++] = g_imm[i + 2];
            g_imm_tmp[out++] = g_imm[i + 3];
        }
        src = g_imm_tmp; m = out; mode = 0x0004 /*GL_TRIANGLES*/;
    } else if (g_imm_mode == 0x0008 /*GL_QUAD_STRIP*/) {
        int out = 0;
        for (int i = 0; i + 3 < n; i += 2) {
            g_imm_tmp[out++] = g_imm[i];
            g_imm_tmp[out++] = g_imm[i + 1];
            g_imm_tmp[out++] = g_imm[i + 2];
            g_imm_tmp[out++] = g_imm[i + 2];
            g_imm_tmp[out++] = g_imm[i + 1];
            g_imm_tmp[out++] = g_imm[i + 3];
        }
        src = g_imm_tmp; m = out; mode = 0x0004 /*GL_TRIANGLES*/;
    } else if (g_imm_mode == 0x0009 /*GL_POLYGON*/) {
        mode = 0x0006 /*GL_TRIANGLE_FAN*/;
    }

    /* payload: [u32 mode][u32 count][count 个 VflImmVertex] */
    uint32_t payload_len = 8 + (uint32_t)m * (uint32_t)sizeof(VflImmVertex);
    uint8_t *payload = (uint8_t *)malloc(payload_len);
    if (!payload) return;
    uint32_t mode32 = (uint32_t)mode, count32 = (uint32_t)m;
    memcpy(payload, &mode32, 4);
    memcpy(payload + 4, &count32, 4);
    memcpy(payload + 8, src, (size_t)m * sizeof(VflImmVertex));
    vfl_rpc_call(VFL_OP_GL_IMMEDIATE, payload, payload_len, NULL, NULL);
    free(payload);
}
