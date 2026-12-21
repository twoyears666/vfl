/* SPDX-License-Identifier: Apache-2.0
 * 最小 GL 类型定义（guest 侧编译用，避免依赖系统 GL 头文件版本差异）。
 */
#ifndef VFL_GL_TYPES_H
#define VFL_GL_TYPES_H
#include <stdint.h>
typedef unsigned int GLenum;
typedef unsigned char GLboolean;
typedef unsigned int GLbitfield;
typedef void GLvoid;
typedef signed char GLbyte;
typedef short GLshort;
typedef int GLint;
typedef int GLsizei;
typedef unsigned char GLubyte;
typedef unsigned short GLushort;
typedef unsigned int GLuint;
typedef float GLfloat;
typedef double GLdouble;
typedef float GLclampf;
typedef double GLclampd;
typedef intptr_t GLintptr;
typedef uintptr_t GLsizeiptr;
typedef char GLchar;
typedef uint64_t GLuint64;
typedef int64_t GLint64;
typedef void *GLeglImageOES;
typedef void *GLsync;
typedef void (*GLDEBUGPROC)(GLenum, GLenum, GLuint, GLenum, GLsizei, const GLchar *, const void *);
typedef int32_t GLfixed;
typedef int64_t GLint64EXT;
typedef uint64_t GLuint64EXT;
typedef uint16_t GLhalf;
typedef uint16_t GLhalfARB;
typedef uint16_t GLhalfNV;
typedef int GLGL;
/* XML 里有裸 GL 类型（MESA 扩展），映射为 int */
typedef int GL;
#endif
