/* SPDX-License-Identifier: Apache-2.0
 * guest 侧 libGL override：拦截 GL 函数，通过 vsock RPC 转发到 host ANGLE。
 * 用 LD_PRELOAD 注入，不改系统文件，兼容所有发行版。
 *
 * 核心函数集（可传到 host 执行的）；RPC 失败时 fallback 到本地 libGL。
 */
#define _GNU_SOURCE
#include "vfl_rpc_protocol.h"
#include "vfl_rpc_client.c"
#include <dlfcn.h>
#include <stdint.h>
#include <string.h>

/* GL 类型 */
typedef unsigned int GLenum;
typedef unsigned char GLboolean;
typedef unsigned int GLbitfield;
typedef void GLvoid;
typedef int GLint;
typedef unsigned int GLuint;
typedef float GLfloat;
typedef double GLdouble;
typedef int GLsizei;

/* 原始函数（RTLD_NEXT fallback） */
#define DEF_REAL(name, ret, args) static ret (*real_##name) args
DEF_REAL(glClearColor, void, (GLfloat, GLfloat, GLfloat, GLfloat));
DEF_REAL(glClear, void, (GLbitfield));
DEF_REAL(glViewport, void, (GLint, GLint, GLsizei, GLsizei));
DEF_REAL(glEnable, void, (GLenum));
DEF_REAL(glDisable, void, (GLenum));

static void init_real(void) {
    if (!real_glClearColor) real_glClearColor = dlsym(RTLD_NEXT, "glClearColor");
    if (!real_glClear) real_glClear = dlsym(RTLD_NEXT, "glClear");
    if (!real_glViewport) real_glViewport = dlsym(RTLD_NEXT, "glViewport");
    if (!real_glEnable) real_glEnable = dlsym(RTLD_NEXT, "glEnable");
    if (!real_glDisable) real_glDisable = dlsym(RTLD_NEXT, "glDisable");
}

void glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
    init_real();
    float p[4] = { r, g, b, a };
    if (vfl_rpc_call(VFL_GL_CLEAR_COLOR, p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glClearColor) real_glClearColor(r, g, b, a);
}
void glClear(GLbitfield mask) {
    init_real();
    uint32_t p = mask;
    if (vfl_rpc_call(VFL_GL_CLEAR, &p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glClear) real_glClear(mask);
}
void vfl_present_set_viewport(int x, int y, int w, int h);  /* vfl_present.c */
void glViewport(GLint x, GLint y, GLsizei w, GLsizei h) {
    init_real();
    vfl_present_set_viewport(x, y, w, h);  /* 喂尺寸给 swap 回贴 */
    int32_t p[4] = { x, y, w, h };
    if (vfl_rpc_call(VFL_GL_VIEWPORT, p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glViewport) real_glViewport(x, y, w, h);
}
void glEnable(GLenum cap) {
    init_real();
    uint32_t p = cap;
    if (vfl_rpc_call(VFL_GL_ENABLE, &p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glEnable) real_glEnable(cap);
}
void glDisable(GLenum cap) {
    init_real();
    uint32_t p = cap;
    if (vfl_rpc_call(VFL_GL_DISABLE, &p, sizeof(p), NULL, NULL) == 0) return;
    if (real_glDisable) real_glDisable(cap);
}

/* === glxgears 固定管线函数 === */
typedef double GLdouble;

static void (*real_glBegin)(GLenum);
static void (*real_glEnd)(void);
static void (*real_glMatrixMode)(GLenum);
static void (*real_glLoadIdentity)(void);
static void (*real_glPushMatrix)(void);
static void (*real_glPopMatrix)(void);
static void (*real_glRotatef)(GLfloat,GLfloat,GLfloat,GLfloat);
static void (*real_glTranslatef)(GLfloat,GLfloat,GLfloat);
static void (*real_glTranslated)(GLdouble,GLdouble,GLdouble);
static void (*real_glVertex3f)(GLfloat,GLfloat,GLfloat);
static void (*real_glNormal3f)(GLfloat,GLfloat,GLfloat);
static void (*real_glShadeModel)(GLenum);
static void (*real_glDrawBuffer)(GLenum);
static void (*real_glFrustum)(GLdouble,GLdouble,GLdouble,GLdouble,GLdouble,GLdouble);
static void (*real_glLightfv)(GLenum,GLenum,const GLfloat*);
static void (*real_glMaterialfv)(GLenum,GLenum,const GLfloat*);
static const unsigned char *(*real_glGetString)(GLenum);

#define INIT_REAL2(name) if(!real_##name) real_##name = dlsym(RTLD_NEXT, #name)
static void init_real2(void) {
    INIT_REAL2(glBegin); INIT_REAL2(glEnd); INIT_REAL2(glMatrixMode);
    INIT_REAL2(glLoadIdentity); INIT_REAL2(glPushMatrix); INIT_REAL2(glPopMatrix);
    INIT_REAL2(glRotatef); INIT_REAL2(glTranslatef); INIT_REAL2(glTranslated);
    INIT_REAL2(glVertex3f); INIT_REAL2(glNormal3f); INIT_REAL2(glShadeModel);
    INIT_REAL2(glDrawBuffer); INIT_REAL2(glFrustum); INIT_REAL2(glLightfv);
    INIT_REAL2(glMaterialfv); INIT_REAL2(glGetString);
}

#define GLFWD1(name, ptype, parg) \
    void name(ptype a) { init_real2(); uint32_t _p=(uint32_t)a; \
        if(vfl_rpc_call(name##_OP,&_p,4,NULL,NULL)==0) return; \
        if(real_##name) real_##name(a); }

/* 用显式函数避免宏拼接 opcode 麻烦 */
void glBegin(GLenum m) { init_real2(); uint32_t p=m; if(vfl_rpc_call(VFL_GL_BEGIN,&p,4,NULL,NULL)==0)return; if(real_glBegin)real_glBegin(m); }
void glEnd(void) { init_real2(); if(vfl_rpc_call(VFL_GL_END,NULL,0,NULL,NULL)==0)return; if(real_glEnd)real_glEnd(); }
void glMatrixMode(GLenum m) { init_real2(); uint32_t p=m; if(vfl_rpc_call(VFL_GL_MATRIX_MODE,&p,4,NULL,NULL)==0)return; if(real_glMatrixMode)real_glMatrixMode(m); }
void glLoadIdentity(void) { init_real2(); if(vfl_rpc_call(VFL_GL_LOAD_IDENTITY,NULL,0,NULL,NULL)==0)return; if(real_glLoadIdentity)real_glLoadIdentity(); }
void glPushMatrix(void) { init_real2(); if(vfl_rpc_call(VFL_GL_PUSH_MATRIX,NULL,0,NULL,NULL)==0)return; if(real_glPushMatrix)real_glPushMatrix(); }
void glPopMatrix(void) { init_real2(); if(vfl_rpc_call(VFL_GL_POP_MATRIX,NULL,0,NULL,NULL)==0)return; if(real_glPopMatrix)real_glPopMatrix(); }
void glRotatef(GLfloat a,GLfloat b,GLfloat c,GLfloat d){ init_real2(); float p[4]={a,b,c,d}; if(vfl_rpc_call(VFL_GL_ROTATEF,p,16,NULL,NULL)==0)return; if(real_glRotatef)real_glRotatef(a,b,c,d); }
void glTranslatef(GLfloat a,GLfloat b,GLfloat c){ init_real2(); float p[3]={a,b,c}; if(vfl_rpc_call(VFL_GL_TRANSLATEF,p,12,NULL,NULL)==0)return; if(real_glTranslatef)real_glTranslatef(a,b,c); }
void glTranslated(GLdouble a,GLdouble b,GLdouble c){ init_real2(); double p[3]={a,b,c}; if(vfl_rpc_call(VFL_GL_TRANSLATED,p,24,NULL,NULL)==0)return; if(real_glTranslated)real_glTranslated(a,b,c); }
void glVertex3f(GLfloat a,GLfloat b,GLfloat c){ init_real2(); float p[3]={a,b,c}; if(vfl_rpc_call(VFL_GL_VERTEX3F,p,12,NULL,NULL)==0)return; if(real_glVertex3f)real_glVertex3f(a,b,c); }
void glNormal3f(GLfloat a,GLfloat b,GLfloat c){ init_real2(); float p[3]={a,b,c}; if(vfl_rpc_call(VFL_GL_NORMAL3F,p,12,NULL,NULL)==0)return; if(real_glNormal3f)real_glNormal3f(a,b,c); }
void glShadeModel(GLenum m){ init_real2(); uint32_t p=m; if(vfl_rpc_call(VFL_GL_SHADE_MODEL,&p,4,NULL,NULL)==0)return; if(real_glShadeModel)real_glShadeModel(m); }
void glDrawBuffer(GLenum m){ init_real2(); uint32_t p=m; if(vfl_rpc_call(VFL_GL_DRAW_BUFFER,&p,4,NULL,NULL)==0)return; if(real_glDrawBuffer)real_glDrawBuffer(m); }
void glFrustum(GLdouble l,GLdouble r,GLdouble b,GLdouble t,GLdouble n,GLdouble f){ init_real2(); double p[6]={l,r,b,t,n,f}; if(vfl_rpc_call(VFL_GL_FRUSTUM,p,48,NULL,NULL)==0)return; if(real_glFrustum)real_glFrustum(l,r,b,t,n,f); }
void glLightfv(GLenum light,GLenum pname,const GLfloat*params){ init_real2(); uint8_t buf[20]; memcpy(buf,&light,4); memcpy(buf+4,&pname,4); memcpy(buf+8,params,12); if(vfl_rpc_call(VFL_GL_LIGHTFV,buf,20,NULL,NULL)==0)return; if(real_glLightfv)real_glLightfv(light,pname,params); }
void glMaterialfv(GLenum face,GLenum pname,const GLfloat*params){ init_real2(); uint8_t buf[20]; memcpy(buf,&face,4); memcpy(buf+4,&pname,4); memcpy(buf+8,params,12); if(vfl_rpc_call(VFL_GL_MATERIALFV,buf,20,NULL,NULL)==0)return; if(real_glMaterialfv)real_glMaterialfv(face,pname,params); }
const unsigned char *glGetString(GLenum name){ init_real2(); uint32_t p=name; static char buf[256]; uint32_t rlen=sizeof(buf); if(vfl_rpc_call(VFL_GL_GET_STRING,&p,4,buf,&rlen)==0 && rlen>0) return (const unsigned char*)buf; if(real_glGetString)return real_glGetString(name); return NULL; }
