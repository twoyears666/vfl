/* SPDX-License-Identifier: Apache-2.0
 * 【临时诊断模块，后续可整体删除】见 VFLGpuTrace.h 的删除说明。
 */
#include "VFLGpuTrace.h"

#include <fcntl.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define VFLT_LOG_PATH "/var/mobile/Media/VFL/gpu-trace.log"
#define VFLT_MAX_LINES 120000u

static int g_fd = -1;
static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static uint32_t g_lines;

static uint64_t vflt_now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

static int vflt_fd(void) {
    if (g_fd < 0) {
        g_fd = open(VFLT_LOG_PATH, O_WRONLY | O_CREAT | O_APPEND, 0666);
    }
    return g_fd;
}

void VFLGpuTraceLog(const char *fmt, ...) {
    char body[3072];
    char line[3200];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(body, sizeof(body), fmt, ap);
    va_end(ap);
    if (n < 0) return;
    if (n > (int)sizeof(body) - 1) n = (int)sizeof(body) - 1;

    pthread_mutex_lock(&g_mu);
    if (g_lines >= VFLT_MAX_LINES) {
        pthread_mutex_unlock(&g_mu);
        return;
    }
    g_lines++;
    int len = snprintf(line, sizeof(line), "[%llu] %.*s\n",
                       (unsigned long long)vflt_now_ms(), n, body);
    int fd = vflt_fd();
    if (fd >= 0 && len > 0) {
        ssize_t unused = write(fd, line, (size_t)len);
        (void)unused;
    }
    pthread_mutex_unlock(&g_mu);
}

int VFLGpuTraceAllow(uint32_t key, uint32_t maxCount, uint32_t intervalMs) {
    static struct { uint32_t key, count; uint64_t last; } s_slots[128];
    uint64_t now = vflt_now_ms();
    int rc = 0;
    pthread_mutex_lock(&g_mu);
    int slot = -1;
    for (int i = 0; i < 128; i++) {
        if (s_slots[i].key == key) { slot = i; break; }
        if (s_slots[i].key == 0 && slot < 0) slot = i;
    }
    if (slot >= 0) {
        if (s_slots[slot].key == 0) { s_slots[slot].key = key; s_slots[slot].count = 0; s_slots[slot].last = 0; }
        if (s_slots[slot].count < maxCount &&
            (intervalMs == 0 || now - s_slots[slot].last >= intervalMs)) {
            s_slots[slot].count++;
            s_slots[slot].last = now;
            rc = 1;
        }
    }
    pthread_mutex_unlock(&g_mu);
    return rc;
}

void VFLGpuTracePixels(const char *tag, uint32_t res, const uint8_t *px,
                       uint32_t w, uint32_t h, int isBGRA) {
    if (!px || !w || !h) {
        VFLGpuTraceLog("PIX %s res=%u null/empty", tag, res);
        return;
    }
    uint64_t rs = 0, gs = 0, bs = 0;
    uint32_t nz = 0, samples = 0;
    uint32_t minx = w, miny = h, maxx = 0, maxy = 0;
    for (uint32_t y = 0; y < h; y += (h > 240 ? h / 240 : 1)) {
        for (uint32_t x = 0; x < w; x += (w > 320 ? w / 320 : 1)) {
            const uint8_t *p = px + ((size_t)y * w + x) * 4;
            uint32_t b = isBGRA ? p[0] : p[2];
            uint32_t r = isBGRA ? p[2] : p[0];
            uint32_t g = p[1];
            rs += r; gs += g; bs += b;
            samples++;
            if (r | g | b) {
                nz++;
                if (x < minx) minx = x;
                if (x > maxx) maxx = x;
                if (y < miny) miny = y;
                if (y > maxy) maxy = y;
            }
        }
    }
    VFLGpuTraceLog("PIX %s res=%u %ux%u avgRGB=(%llu,%llu,%llu) nonzero=%u/%u bbox=(%u,%u)-(%u,%u)",
                   tag, res, w, h,
                   (unsigned long long)(samples ? rs / samples : 0),
                   (unsigned long long)(samples ? gs / samples : 0),
                   (unsigned long long)(samples ? bs / samples : 0),
                   nz, samples, minx, miny, maxx, maxy);
    if (VFLT_ALLOW(0x900000u | (res & 0xffffu), 60, 0)) {
        char grid[512];
        int off = 0;
        for (int gy = 0; gy < 4; gy++) {
            for (int gx = 0; gx < 4; gx++) {
                uint32_t x = (w - 1) * (uint32_t)(gx * 2 + 1) / 8u;
                uint32_t y = (h - 1) * (uint32_t)(gy * 2 + 1) / 8u;
                const uint8_t *p = px + ((size_t)y * w + x) * 4;
                uint32_t b = isBGRA ? p[0] : p[2];
                uint32_t r = isBGRA ? p[2] : p[0];
                off += snprintf(grid + off, sizeof(grid) - (size_t)off, "%s%02x%02x%02x",
                                (gx || gy) ? " " : "", r, p[1], b);
                if (off >= (int)sizeof(grid) - 10) break;
            }
        }
        VFLGpuTraceLog("PIXGRID %s res=%u: %s", tag, res, grid);
    }
}

/* ---- virgl 命令流解析（只读，不影响渲染行为） ---- */
#define VFLT_MAX_SURF 4096
static struct { uint32_t handle, res, fmt; } g_surfs[VFLT_MAX_SURF];
static int g_surf_n;

static uint32_t vflt_surf_res(uint32_t handle) {
    for (int i = 0; i < g_surf_n; i++) if (g_surfs[i].handle == handle) return g_surfs[i].res;
    return 0xffffffffu;
}

static void vflt_add_surf(uint32_t handle, uint32_t res, uint32_t fmt) {
    for (int i = 0; i < g_surf_n; i++) {
        if (g_surfs[i].handle == handle) { g_surfs[i].res = res; g_surfs[i].fmt = fmt; return; }
    }
    if (g_surf_n < VFLT_MAX_SURF) {
        g_surfs[g_surf_n].handle = handle;
        g_surfs[g_surf_n].res = res;
        g_surfs[g_surf_n].fmt = fmt;
        g_surf_n++;
    }
}

static const char *vflt_cmd_name(uint32_t cmd) {
    switch (cmd) {
        case 0: return "NOP";
        case 1: return "CREATE_OBJ";
        case 2: return "BIND_OBJ";
        case 3: return "DESTROY_OBJ";
        case 4: return "SET_VIEWPORT";
        case 5: return "SET_FBO";
        case 6: return "SET_VB";
        case 7: return "CLEAR";
        case 8: return "DRAW_VBO";
        case 9: return "INLINE_WRITE";
        case 10: return "SET_SAMP_VIEW";
        case 11: return "SET_IB";
        case 12: return "SET_CONST";
        case 16: return "BLIT";
        case 17: return "COPY_REGION";
        case 27: return "SET_UNIFORM";
        case 28: return "SET_SUB_CTX";
        case 29: return "CREATE_SUB_CTX";
        case 38: return "SET_FBO_NOATT";
        case 43: return "TRANSFER3D";
        case 44: return "END_TRANSFERS";
        case 45: return "COPY_TRANS3D";
        case 47: return "CLEAR_TEX";
        case 48: return "PIPE_RES_CREATE";
        case 52: return "LINK_SHADER";
        default: return NULL;
    }
}

void VFLGpuTraceSubmit(uint32_t ctx, const uint8_t *buf, size_t bytes) {
    if (!buf || bytes < 4) return;
    const uint32_t *w = (const uint32_t *)buf;
    size_t total = bytes / 4;
    size_t off = 0;

    uint32_t hist[256] = {0};
    uint32_t ncmds = 0, draws = 0, fbos = 0, creates = 0, surfaces_made = 0, fb_cbuf_res[64];
    uint32_t n_fb_cbuf = 0, zsurf_res = 0xffffffffu;
    int fbo_key_logged = 0;

    while (off < total) {
        uint32_t hdr = w[off];
        uint32_t len = hdr >> 16;
        uint32_t cmd = hdr & 0xffu;
        if (len == 0 || off + 1 + len > total) break;
        ncmds++;
        if (cmd < 256) hist[cmd]++;
        /* 记录 FBO 绑定的 surface（转成资源 handle），以及绑定该 FBO 时的 draw */
        if (cmd == 5 && len >= 2) {   /* SET_FRAMEBUFFER_STATE */
            fbos++;
            uint32_t nr = w[off + 1] & 0xffu;
            if (nr > 8) nr = 8;
            n_fb_cbuf = 0;
            for (uint32_t i = 0; i < nr && (off + 3 + i) < total && i < 64; i++) {
                uint32_t s = w[off + 3 + i];
                fb_cbuf_res[n_fb_cbuf++] = s ? vflt_surf_res(s) : 0;
            }
            uint32_t zs = w[off + 2];
            zsurf_res = zs ? vflt_surf_res(zs) : 0;
        } else if (cmd == 8) {        /* DRAW_VBO */
            draws++;
            if (!fbo_key_logged && n_fb_cbuf > 0) {
                /* 每个上下文只记录一次「draw 时的 FBO 目标资源」，避免刷屏 */
                fbo_key_logged = 1;
            }
        } else if (cmd == 1 && len >= 2) {  /* CREATE_OBJECT */
            uint32_t obj_type = (w[off] >> 8) & 0xffu;
            uint32_t handle = w[off + 1];
            creates++;
            if ((obj_type == 8 || obj_type == 11) && len >= 3) {
                uint32_t r = w[off + 2];
                uint32_t fmt = (len >= 4) ? w[off + 3] : 0;
                vflt_add_surf(handle, r, fmt);
                surfaces_made++;
            }
        }
        off += 1 + len;
    }

    /* 汇总：节流（同一 ctx 每秒最多一条） */
    if (VFLT_ALLOW(0x1000u | (ctx & 0xffu), 400, 1000)) {
        char top[256];
        int toff = 0;
        for (int pass = 0; pass < 5; pass++) {
            uint32_t best = 0, bc = 0;
            for (int c = 0; c < 256; c++) if (hist[c] > bc) { bc = hist[c]; best = (uint32_t)c; }
            if (!bc || toff >= (int)sizeof(top) - 32) break;
            hist[best] = 0;
            const char *nm = vflt_cmd_name(best);
            if (nm) toff += snprintf(top + toff, sizeof(top) - (size_t)toff, "%s%s:%u", toff ? " " : "", nm, bc);
            else toff += snprintf(top + toff, sizeof(top) - (size_t)toff, "%s%u:%u", toff ? " " : "", best, bc);
        }
        VFLGpuTraceLog("SUBMIT ctx=%u cmds=%u bytes=%zu draws=%u fboBinds=%u surfNew=%u top=[%s]",
                       ctx, ncmds, bytes, draws, fbos, surfaces_made, top);
    }
    /* 绑定 FBO 目标：按 (ctx, 目标资源集合) 去重+节流，能看出谁往哪个资源画 */
    if (n_fb_cbuf > 0) {
        uint32_t kh = ctx * 2654435761u;
        for (uint32_t i = 0; i < n_fb_cbuf; i++) kh = (kh ^ fb_cbuf_res[i]) * 16777619u;
        if (VFLT_ALLOW(0x20000u | (kh & 0x3ffffu), 80, 1000)) {
            char fb[160];
            int fo = 0;
            for (uint32_t i = 0; i < n_fb_cbuf && fo < (int)sizeof(fb) - 12; i++) {
                fo += snprintf(fb + fo, sizeof(fb) - (size_t)fo, "%s%u", i ? "," : "", fb_cbuf_res[i]);
            }
            VFLT("FBTARGET ctx=%u n=%u zsurfRes=%u cbRes=[%s] (drawsInBatch=%u)",
                 ctx, n_fb_cbuf, zsurf_res, fb, draws);
        }
    }
    (void)fbo_key_logged;
    (void)creates;
}
