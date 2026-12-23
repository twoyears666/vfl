/* SPDX-License-Identifier: Apache-2.0
 * OSMesa + Zink 渲染验证（手写声明，无需开发包） */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef void *OSMesaContext;
#define OSMESA_RGBA 0x1908u
#define GL_UNSIGNED_BYTE 0x1401u
#define GL_VENDOR 0x1F00u
#define GL_RENDERER 0x1F01u
#define GL_VERSION 0x1F02u
#define GL_COLOR_BUFFER_BIT 0x4000u
OSMesaContext OSMesaCreateContext(unsigned int format, OSMesaContext sharelist);
int OSMesaMakeCurrent(OSMesaContext ctx, void *buffer, unsigned int type, int width, int height);
void OSMesaDestroyContext(OSMesaContext ctx);
const unsigned char *glGetString(unsigned int name);
void glClearColor(float r, float g, float b, float a);
void glClear(unsigned int mask);
void glFinish(void);

int main(void) {
    const int W = 64, H = 64;
    unsigned char *buf = calloc(W * H * 4, 1);
    OSMesaContext ctx = OSMesaCreateContext(OSMESA_RGBA, NULL);
    if (!ctx) { printf("OSMesaCreateContext failed\n"); return 1; }
    printf("1 OSMesa context ok\n"); fflush(stdout);
    if (!OSMesaMakeCurrent(ctx, buf, GL_UNSIGNED_BYTE, W, H)) {
        printf("OSMesaMakeCurrent failed\n"); return 1;
    }
    printf("2 VENDOR=%s\n", glGetString(GL_VENDOR)); fflush(stdout);
    printf("3 RENDERER=%s\n", glGetString(GL_RENDERER)); fflush(stdout);
    printf("4 VERSION=%s\n", glGetString(GL_VERSION)); fflush(stdout);
    glClearColor(0.0f, 1.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glFinish();
    printf("5 px=%d,%d,%d,%d\n", buf[0], buf[1], buf[2], buf[3]);
    fflush(stdout);
    OSMesaDestroyContext(ctx);
    free(buf);
    return 0;
}
