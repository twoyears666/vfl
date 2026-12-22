/* Auto-generated GL guest stubs - DO NOT EDIT */
#include "gl_stub_runtime.h"
#include "gl_opcodes.h"

void glAccum(GLenum op, GLfloat value) {
    GL_STUB_ENTER(glAccum);
    GL_STUB_PARAM(op);
    GL_STUB_PARAM(value);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glAccum");
    if (real) real(op, value);
}

void glActiveTexture(GLenum texture) {
    GL_STUB_ENTER(glActiveTexture);
    GL_STUB_PARAM(texture);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glActiveTexture");
    if (real) real(texture);
}

void glAlphaFunc(GLenum func, GLfloat ref) {
    GL_STUB_ENTER(glAlphaFunc);
    GL_STUB_PARAM(func);
    GL_STUB_PARAM(ref);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glAlphaFunc");
    if (real) real(func, ref);
}

GLboolean glAreTexturesResident(GLsizei n, const GLuint * textures, GLboolean * residences) {
    GL_STUB_ENTER(glAreTexturesResident);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(textures, 0);
    GL_STUB_PARAM_PTR(residences, 0);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLsizei, const GLuint*, GLboolean*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glAreTexturesResident");
    return real ? real(n, textures, residences) : (GLboolean)0;
}

void glArrayElement(GLint i) {
    GL_STUB_ENTER(glArrayElement);
    GL_STUB_PARAM(i);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glArrayElement");
    if (real) real(i);
}

void glAttachShader(GLuint program, GLuint shader) {
    GL_STUB_ENTER(glAttachShader);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(shader);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glAttachShader");
    if (real) real(program, shader);
}

void glBegin(GLenum mode) {
    GL_STUB_ENTER(glBegin);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBegin");
    if (real) real(mode);
}

void glBeginConditionalRender(GLuint id, GLenum mode) {
    GL_STUB_ENTER(glBeginConditionalRender);
    GL_STUB_PARAM(id);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBeginConditionalRender");
    if (real) real(id, mode);
}

void glBeginQuery(GLenum target, GLuint id) {
    GL_STUB_ENTER(glBeginQuery);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(id);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBeginQuery");
    if (real) real(target, id);
}

void glBeginTransformFeedback(GLenum primitiveMode) {
    GL_STUB_ENTER(glBeginTransformFeedback);
    GL_STUB_PARAM(primitiveMode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBeginTransformFeedback");
    if (real) real(primitiveMode);
}

void glBindAttribLocation(GLuint program, GLuint index, const GLchar * name) {
    GL_STUB_ENTER(glBindAttribLocation);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(name, (name ? strlen((const char *)(name)) + 1 : 0));
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, const GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindAttribLocation");
    if (real) real(program, index, name);
}

void glBindBuffer(GLenum target, GLuint buffer) {
    GL_STUB_ENTER(glBindBuffer);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(buffer);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindBuffer");
    if (real) real(target, buffer);
}

void glBindBufferBase(GLenum target, GLuint index, GLuint buffer) {
    GL_STUB_ENTER(glBindBufferBase);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(buffer);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindBufferBase");
    if (real) real(target, index, buffer);
}

void glBindBufferRange(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size) {
    GL_STUB_ENTER(glBindBufferRange);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(buffer);
    GL_STUB_PARAM(offset);
    GL_STUB_PARAM(size);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint, GLuint, GLintptr, GLsizeiptr);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindBufferRange");
    if (real) real(target, index, buffer, offset, size);
}

void glBindFragDataLocation(GLuint program, GLuint color, const GLchar * name) {
    GL_STUB_ENTER(glBindFragDataLocation);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(color);
    GL_STUB_PARAM_PTR(name, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, const GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindFragDataLocation");
    if (real) real(program, color, name);
}

void glBindFramebuffer(GLenum target, GLuint framebuffer) {
    GL_STUB_ENTER(glBindFramebuffer);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(framebuffer);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindFramebuffer");
    if (real) real(target, framebuffer);
}

void glBindRenderbuffer(GLenum target, GLuint renderbuffer) {
    GL_STUB_ENTER(glBindRenderbuffer);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(renderbuffer);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindRenderbuffer");
    if (real) real(target, renderbuffer);
}

void glBindTexture(GLenum target, GLuint texture) {
    GL_STUB_ENTER(glBindTexture);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(texture);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindTexture");
    if (real) real(target, texture);
}

void glBindVertexArray(GLuint array) {
    GL_STUB_ENTER(glBindVertexArray);
    GL_STUB_PARAM(array);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBindVertexArray");
    if (real) real(array);
}

void glBitmap(GLsizei width, GLsizei height, GLfloat xorig, GLfloat yorig, GLfloat xmove, GLfloat ymove, const GLubyte * bitmap) {
    GL_STUB_ENTER(glBitmap);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(xorig);
    GL_STUB_PARAM(yorig);
    GL_STUB_PARAM(xmove);
    GL_STUB_PARAM(ymove);
    GL_STUB_PARAM_PTR(bitmap, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLsizei, GLfloat, GLfloat, GLfloat, GLfloat, const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBitmap");
    if (real) real(width, height, xorig, yorig, xmove, ymove, bitmap);
}

void glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
    GL_STUB_ENTER(glBlendColor);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBlendColor");
    if (real) real(red, green, blue, alpha);
}

void glBlendEquation(GLenum mode) {
    GL_STUB_ENTER(glBlendEquation);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBlendEquation");
    if (real) real(mode);
}

void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha) {
    GL_STUB_ENTER(glBlendEquationSeparate);
    GL_STUB_PARAM(modeRGB);
    GL_STUB_PARAM(modeAlpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBlendEquationSeparate");
    if (real) real(modeRGB, modeAlpha);
}

void glBlendFunc(GLenum sfactor, GLenum dfactor) {
    GL_STUB_ENTER(glBlendFunc);
    GL_STUB_PARAM(sfactor);
    GL_STUB_PARAM(dfactor);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBlendFunc");
    if (real) real(sfactor, dfactor);
}

void glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha) {
    GL_STUB_ENTER(glBlendFuncSeparate);
    GL_STUB_PARAM(sfactorRGB);
    GL_STUB_PARAM(dfactorRGB);
    GL_STUB_PARAM(sfactorAlpha);
    GL_STUB_PARAM(dfactorAlpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBlendFuncSeparate");
    if (real) real(sfactorRGB, dfactorRGB, sfactorAlpha, dfactorAlpha);
}

void glBlitFramebuffer(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter) {
    GL_STUB_ENTER(glBlitFramebuffer);
    GL_STUB_PARAM(srcX0);
    GL_STUB_PARAM(srcY0);
    GL_STUB_PARAM(srcX1);
    GL_STUB_PARAM(srcY1);
    GL_STUB_PARAM(dstX0);
    GL_STUB_PARAM(dstY0);
    GL_STUB_PARAM(dstX1);
    GL_STUB_PARAM(dstY1);
    GL_STUB_PARAM(mask);
    GL_STUB_PARAM(filter);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBlitFramebuffer");
    if (real) real(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
}

void glBufferData(GLenum target, GLsizeiptr size, const GLvoid * data, GLenum usage) {
    GL_STUB_ENTER(glBufferData);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM_PTR(data, size);
    GL_STUB_PARAM(usage);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizeiptr, const GLvoid*, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBufferData");
    if (real) real(target, size, data, usage);
}

void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid * data) {
    GL_STUB_ENTER(glBufferSubData);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(offset);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM_PTR(data, size);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLintptr, GLsizeiptr, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glBufferSubData");
    if (real) real(target, offset, size, data);
}

void glCallList(GLuint list) {
    GL_STUB_ENTER(glCallList);
    GL_STUB_PARAM(list);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCallList");
    if (real) real(list);
}

void glCallLists(GLsizei n, GLenum type, const GLvoid * lists) {
    GL_STUB_ENTER(glCallLists);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(lists, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCallLists");
    if (real) real(n, type, lists);
}

GLenum glCheckFramebufferStatus(GLenum target) {
    GL_STUB_ENTER(glCheckFramebufferStatus);
    GL_STUB_PARAM(target);
    GLenum _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLenum (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCheckFramebufferStatus");
    return real ? real(target) : (GLenum)0;
}

void glClampColor(GLenum target, GLenum clamp) {
    GL_STUB_ENTER(glClampColor);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(clamp);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClampColor");
    if (real) real(target, clamp);
}

void glClear(GLbitfield mask) {
    GL_STUB_ENTER(glClear);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLbitfield);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClear");
    if (real) real(mask);
}

void glClearAccum(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
    GL_STUB_ENTER(glClearAccum);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearAccum");
    if (real) real(red, green, blue, alpha);
}

void glClearBufferfi(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil) {
    GL_STUB_ENTER(glClearBufferfi);
    GL_STUB_PARAM(buffer);
    GL_STUB_PARAM(drawbuffer);
    GL_STUB_PARAM(depth);
    GL_STUB_PARAM(stencil);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLfloat, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearBufferfi");
    if (real) real(buffer, drawbuffer, depth, stencil);
}

void glClearBufferfv(GLenum buffer, GLint drawbuffer, const GLfloat * value) {
    GL_STUB_ENTER(glClearBufferfv);
    GL_STUB_PARAM(buffer);
    GL_STUB_PARAM(drawbuffer);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearBufferfv");
    if (real) real(buffer, drawbuffer, value);
}

void glClearBufferiv(GLenum buffer, GLint drawbuffer, const GLint * value) {
    GL_STUB_ENTER(glClearBufferiv);
    GL_STUB_PARAM(buffer);
    GL_STUB_PARAM(drawbuffer);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearBufferiv");
    if (real) real(buffer, drawbuffer, value);
}

void glClearBufferuiv(GLenum buffer, GLint drawbuffer, const GLuint * value) {
    GL_STUB_ENTER(glClearBufferuiv);
    GL_STUB_PARAM(buffer);
    GL_STUB_PARAM(drawbuffer);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearBufferuiv");
    if (real) real(buffer, drawbuffer, value);
}

void glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
    GL_STUB_ENTER(glClearColor);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearColor");
    if (real) real(red, green, blue, alpha);
}

void glClearDepth(GLdouble depth) {
    GL_STUB_ENTER(glClearDepth);
    GL_STUB_PARAM(depth);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearDepth");
    if (real) real(depth);
}

void glClearIndex(GLfloat c) {
    GL_STUB_ENTER(glClearIndex);
    GL_STUB_PARAM(c);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearIndex");
    if (real) real(c);
}

void glClearStencil(GLint s) {
    GL_STUB_ENTER(glClearStencil);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClearStencil");
    if (real) real(s);
}

void glClientActiveTexture(GLenum texture) {
    GL_STUB_ENTER(glClientActiveTexture);
    GL_STUB_PARAM(texture);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClientActiveTexture");
    if (real) real(texture);
}

GLenum glClientWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout) {
    GL_STUB_ENTER(glClientWaitSync);
    GL_STUB_PARAM(sync);
    GL_STUB_PARAM(flags);
    GL_STUB_PARAM(timeout);
    GLenum _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLenum (*_fn)(GLsync, GLbitfield, GLuint64);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClientWaitSync");
    return real ? real(sync, flags, timeout) : (GLenum)0;
}

void glClipPlane(GLenum plane, const GLdouble * equation) {
    GL_STUB_ENTER(glClipPlane);
    GL_STUB_PARAM(plane);
    GL_STUB_PARAM_PTR(equation, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glClipPlane");
    if (real) real(plane, equation);
}

void glColor3b(GLbyte red, GLbyte green, GLbyte blue) {
    GL_STUB_ENTER(glColor3b);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLbyte, GLbyte, GLbyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3b");
    if (real) real(red, green, blue);
}

void glColor3bv(const GLbyte * v) {
    GL_STUB_ENTER(glColor3bv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLbyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3bv");
    if (real) real(v);
}

void glColor3d(GLdouble red, GLdouble green, GLdouble blue) {
    GL_STUB_ENTER(glColor3d);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3d");
    if (real) real(red, green, blue);
}

void glColor3dv(const GLdouble * v) {
    GL_STUB_ENTER(glColor3dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3dv");
    if (real) real(v);
}

void glColor3f(GLfloat red, GLfloat green, GLfloat blue) {
    GL_STUB_ENTER(glColor3f);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3f");
    if (real) real(red, green, blue);
}

void glColor3fv(const GLfloat * v) {
    GL_STUB_ENTER(glColor3fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3fv");
    if (real) real(v);
}

void glColor3i(GLint red, GLint green, GLint blue) {
    GL_STUB_ENTER(glColor3i);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3i");
    if (real) real(red, green, blue);
}

void glColor3iv(const GLint * v) {
    GL_STUB_ENTER(glColor3iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3iv");
    if (real) real(v);
}

void glColor3s(GLshort red, GLshort green, GLshort blue) {
    GL_STUB_ENTER(glColor3s);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3s");
    if (real) real(red, green, blue);
}

void glColor3sv(const GLshort * v) {
    GL_STUB_ENTER(glColor3sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3sv");
    if (real) real(v);
}

void glColor3ub(GLubyte red, GLubyte green, GLubyte blue) {
    GL_STUB_ENTER(glColor3ub);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLubyte, GLubyte, GLubyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3ub");
    if (real) real(red, green, blue);
}

void glColor3ubv(const GLubyte * v) {
    GL_STUB_ENTER(glColor3ubv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3ubv");
    if (real) real(v);
}

void glColor3ui(GLuint red, GLuint green, GLuint blue) {
    GL_STUB_ENTER(glColor3ui);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3ui");
    if (real) real(red, green, blue);
}

void glColor3uiv(const GLuint * v) {
    GL_STUB_ENTER(glColor3uiv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3uiv");
    if (real) real(v);
}

void glColor3us(GLushort red, GLushort green, GLushort blue) {
    GL_STUB_ENTER(glColor3us);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLushort, GLushort, GLushort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3us");
    if (real) real(red, green, blue);
}

void glColor3usv(const GLushort * v) {
    GL_STUB_ENTER(glColor3usv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLushort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor3usv");
    if (real) real(v);
}

void glColor4b(GLbyte red, GLbyte green, GLbyte blue, GLbyte alpha) {
    GL_STUB_ENTER(glColor4b);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLbyte, GLbyte, GLbyte, GLbyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4b");
    if (real) real(red, green, blue, alpha);
}

void glColor4bv(const GLbyte * v) {
    GL_STUB_ENTER(glColor4bv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLbyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4bv");
    if (real) real(v);
}

void glColor4d(GLdouble red, GLdouble green, GLdouble blue, GLdouble alpha) {
    GL_STUB_ENTER(glColor4d);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4d");
    if (real) real(red, green, blue, alpha);
}

void glColor4dv(const GLdouble * v) {
    GL_STUB_ENTER(glColor4dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4dv");
    if (real) real(v);
}

void glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
    GL_STUB_ENTER(glColor4f);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4f");
    if (real) real(red, green, blue, alpha);
}

void glColor4fv(const GLfloat * v) {
    GL_STUB_ENTER(glColor4fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4fv");
    if (real) real(v);
}

void glColor4i(GLint red, GLint green, GLint blue, GLint alpha) {
    GL_STUB_ENTER(glColor4i);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4i");
    if (real) real(red, green, blue, alpha);
}

void glColor4iv(const GLint * v) {
    GL_STUB_ENTER(glColor4iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4iv");
    if (real) real(v);
}

void glColor4s(GLshort red, GLshort green, GLshort blue, GLshort alpha) {
    GL_STUB_ENTER(glColor4s);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4s");
    if (real) real(red, green, blue, alpha);
}

void glColor4sv(const GLshort * v) {
    GL_STUB_ENTER(glColor4sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4sv");
    if (real) real(v);
}

void glColor4ub(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha) {
    GL_STUB_ENTER(glColor4ub);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLubyte, GLubyte, GLubyte, GLubyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4ub");
    if (real) real(red, green, blue, alpha);
}

void glColor4ubv(const GLubyte * v) {
    GL_STUB_ENTER(glColor4ubv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4ubv");
    if (real) real(v);
}

void glColor4ui(GLuint red, GLuint green, GLuint blue, GLuint alpha) {
    GL_STUB_ENTER(glColor4ui);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4ui");
    if (real) real(red, green, blue, alpha);
}

void glColor4uiv(const GLuint * v) {
    GL_STUB_ENTER(glColor4uiv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4uiv");
    if (real) real(v);
}

void glColor4us(GLushort red, GLushort green, GLushort blue, GLushort alpha) {
    GL_STUB_ENTER(glColor4us);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLushort, GLushort, GLushort, GLushort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4us");
    if (real) real(red, green, blue, alpha);
}

void glColor4usv(const GLushort * v) {
    GL_STUB_ENTER(glColor4usv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLushort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColor4usv");
    if (real) real(v);
}

void glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha) {
    GL_STUB_ENTER(glColorMask);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    GL_STUB_PARAM(alpha);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLboolean, GLboolean, GLboolean, GLboolean);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColorMask");
    if (real) real(red, green, blue, alpha);
}

void glColorMaski(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a) {
    GL_STUB_ENTER(glColorMaski);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(g);
    GL_STUB_PARAM(b);
    GL_STUB_PARAM(a);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLboolean, GLboolean, GLboolean, GLboolean);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColorMaski");
    if (real) real(index, r, g, b, a);
}

void glColorMaterial(GLenum face, GLenum mode) {
    GL_STUB_ENTER(glColorMaterial);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColorMaterial");
    if (real) real(face, mode);
}

void glColorPointer(GLint size, GLenum type, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glColorPointer);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glColorPointer");
    if (real) real(size, type, stride, pointer);
}

void glCompileShader(GLuint shader) {
    GL_STUB_ENTER(glCompileShader);
    GL_STUB_PARAM(shader);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCompileShader");
    if (real) real(shader);
}

void glCompressedTexImage1D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLint border, GLsizei imageSize, const GLvoid * data) {
    GL_STUB_ENTER(glCompressedTexImage1D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(border);
    GL_STUB_PARAM(imageSize);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLenum, GLsizei, GLint, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCompressedTexImage1D");
    if (real) real(target, level, internalformat, width, border, imageSize, data);
}

void glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const GLvoid * data) {
    GL_STUB_ENTER(glCompressedTexImage2D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(border);
    GL_STUB_PARAM(imageSize);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCompressedTexImage2D");
    if (real) real(target, level, internalformat, width, height, border, imageSize, data);
}

void glCompressedTexImage3D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const GLvoid * data) {
    GL_STUB_ENTER(glCompressedTexImage3D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(depth);
    GL_STUB_PARAM(border);
    GL_STUB_PARAM(imageSize);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLsizei, GLint, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCompressedTexImage3D");
    if (real) real(target, level, internalformat, width, height, depth, border, imageSize, data);
}

void glCompressedTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLsizei imageSize, const GLvoid * data) {
    GL_STUB_ENTER(glCompressedTexSubImage1D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(imageSize);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLsizei, GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCompressedTexSubImage1D");
    if (real) real(target, level, xoffset, width, format, imageSize, data);
}

void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const GLvoid * data) {
    GL_STUB_ENTER(glCompressedTexSubImage2D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(yoffset);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(imageSize);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCompressedTexSubImage2D");
    if (real) real(target, level, xoffset, yoffset, width, height, format, imageSize, data);
}

void glCompressedTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const GLvoid * data) {
    GL_STUB_ENTER(glCompressedTexSubImage3D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(yoffset);
    GL_STUB_PARAM(zoffset);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(depth);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(imageSize);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCompressedTexSubImage3D");
    if (real) real(target, level, xoffset, yoffset, zoffset, width, height, depth, format, imageSize, data);
}

void glCopyBufferSubData(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size) {
    GL_STUB_ENTER(glCopyBufferSubData);
    GL_STUB_PARAM(readTarget);
    GL_STUB_PARAM(writeTarget);
    GL_STUB_PARAM(readOffset);
    GL_STUB_PARAM(writeOffset);
    GL_STUB_PARAM(size);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLintptr, GLintptr, GLsizeiptr);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCopyBufferSubData");
    if (real) real(readTarget, writeTarget, readOffset, writeOffset, size);
}

void glCopyPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum type) {
    GL_STUB_ENTER(glCopyPixels);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(type);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLsizei, GLsizei, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCopyPixels");
    if (real) real(x, y, width, height, type);
}

void glCopyTexImage1D(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLint border) {
    GL_STUB_ENTER(glCopyTexImage1D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(border);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCopyTexImage1D");
    if (real) real(target, level, internalformat, x, y, width, border);
}

void glCopyTexImage2D(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border) {
    GL_STUB_ENTER(glCopyTexImage2D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(border);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLsizei, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCopyTexImage2D");
    if (real) real(target, level, internalformat, x, y, width, height, border);
}

void glCopyTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLint x, GLint y, GLsizei width) {
    GL_STUB_ENTER(glCopyTexSubImage1D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLint, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCopyTexSubImage1D");
    if (real) real(target, level, xoffset, x, y, width);
}

void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height) {
    GL_STUB_ENTER(glCopyTexSubImage2D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(yoffset);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCopyTexSubImage2D");
    if (real) real(target, level, xoffset, yoffset, x, y, width, height);
}

void glCopyTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height) {
    GL_STUB_ENTER(glCopyTexSubImage3D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(yoffset);
    GL_STUB_PARAM(zoffset);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCopyTexSubImage3D");
    if (real) real(target, level, xoffset, yoffset, zoffset, x, y, width, height);
}

GLuint glCreateProgram(void) {
    GL_STUB_ENTER(glCreateProgram);
    GLuint _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLuint (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCreateProgram");
    return real ? real() : (GLuint)0;
}

GLuint glCreateShader(GLenum type) {
    GL_STUB_ENTER(glCreateShader);
    GL_STUB_PARAM(type);
    GLuint _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLuint (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCreateShader");
    return real ? real(type) : (GLuint)0;
}

void glCullFace(GLenum mode) {
    GL_STUB_ENTER(glCullFace);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glCullFace");
    if (real) real(mode);
}

void glDeleteBuffers(GLsizei n, const GLuint * buffers) {
    GL_STUB_ENTER(glDeleteBuffers);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(buffers, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteBuffers");
    if (real) real(n, buffers);
}

void glDeleteFramebuffers(GLsizei n, const GLuint * framebuffers) {
    GL_STUB_ENTER(glDeleteFramebuffers);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(framebuffers, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteFramebuffers");
    if (real) real(n, framebuffers);
}

void glDeleteLists(GLuint list, GLsizei range) {
    GL_STUB_ENTER(glDeleteLists);
    GL_STUB_PARAM(list);
    GL_STUB_PARAM(range);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteLists");
    if (real) real(list, range);
}

void glDeleteProgram(GLuint program) {
    GL_STUB_ENTER(glDeleteProgram);
    GL_STUB_PARAM(program);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteProgram");
    if (real) real(program);
}

void glDeleteQueries(GLsizei n, const GLuint * ids) {
    GL_STUB_ENTER(glDeleteQueries);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(ids, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteQueries");
    if (real) real(n, ids);
}

void glDeleteRenderbuffers(GLsizei n, const GLuint * renderbuffers) {
    GL_STUB_ENTER(glDeleteRenderbuffers);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(renderbuffers, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteRenderbuffers");
    if (real) real(n, renderbuffers);
}

void glDeleteShader(GLuint shader) {
    GL_STUB_ENTER(glDeleteShader);
    GL_STUB_PARAM(shader);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteShader");
    if (real) real(shader);
}

void glDeleteSync(GLsync sync) {
    GL_STUB_ENTER(glDeleteSync);
    GL_STUB_PARAM(sync);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsync);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteSync");
    if (real) real(sync);
}

void glDeleteTextures(GLsizei n, const GLuint * textures) {
    GL_STUB_ENTER(glDeleteTextures);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(textures, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteTextures");
    if (real) real(n, textures);
}

void glDeleteVertexArrays(GLsizei n, const GLuint * arrays) {
    GL_STUB_ENTER(glDeleteVertexArrays);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(arrays, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDeleteVertexArrays");
    if (real) real(n, arrays);
}

void glDepthFunc(GLenum func) {
    GL_STUB_ENTER(glDepthFunc);
    GL_STUB_PARAM(func);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDepthFunc");
    if (real) real(func);
}

void glDepthMask(GLboolean flag) {
    GL_STUB_ENTER(glDepthMask);
    GL_STUB_PARAM(flag);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLboolean);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDepthMask");
    if (real) real(flag);
}

void glDepthRange(GLdouble n, GLdouble f) {
    GL_STUB_ENTER(glDepthRange);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM(f);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDepthRange");
    if (real) real(n, f);
}

void glDetachShader(GLuint program, GLuint shader) {
    GL_STUB_ENTER(glDetachShader);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(shader);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDetachShader");
    if (real) real(program, shader);
}

void glDisable(GLenum cap) {
    GL_STUB_ENTER(glDisable);
    GL_STUB_PARAM(cap);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDisable");
    if (real) real(cap);
}

void glDisableClientState(GLenum array) {
    GL_STUB_ENTER(glDisableClientState);
    GL_STUB_PARAM(array);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDisableClientState");
    if (real) real(array);
}

void glDisableVertexAttribArray(GLuint index) {
    GL_STUB_ENTER(glDisableVertexAttribArray);
    GL_STUB_PARAM(index);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDisableVertexAttribArray");
    if (real) real(index);
}

void glDisablei(GLenum target, GLuint index) {
    GL_STUB_ENTER(glDisablei);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(index);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDisablei");
    if (real) real(target, index);
}

void glDrawArrays(GLenum mode, GLint first, GLsizei count) {
    GL_STUB_ENTER(glDrawArrays);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(first);
    GL_STUB_PARAM(count);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawArrays");
    if (real) real(mode, first, count);
}

void glDrawArraysInstanced(GLenum mode, GLint first, GLsizei count, GLsizei instancecount) {
    GL_STUB_ENTER(glDrawArraysInstanced);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(first);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(instancecount);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLsizei, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawArraysInstanced");
    if (real) real(mode, first, count, instancecount);
}

void glDrawBuffer(GLenum buf) {
    GL_STUB_ENTER(glDrawBuffer);
    GL_STUB_PARAM(buf);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawBuffer");
    if (real) real(buf);
}

void glDrawBuffers(GLsizei n, const GLenum * bufs) {
    GL_STUB_ENTER(glDrawBuffers);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(bufs, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLenum*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawBuffers");
    if (real) real(n, bufs);
}

void glDrawElements(GLenum mode, GLsizei count, GLenum type, const GLvoid * indices) {
    GL_STUB_ENTER(glDrawElements);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(indices, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawElements");
    if (real) real(mode, count, type, indices);
}

void glDrawElementsBaseVertex(GLenum mode, GLsizei count, GLenum type, const GLvoid * indices, GLint basevertex) {
    GL_STUB_ENTER(glDrawElementsBaseVertex);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(indices, 0);
    GL_STUB_PARAM(basevertex);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, GLenum, const GLvoid*, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawElementsBaseVertex");
    if (real) real(mode, count, type, indices, basevertex);
}

void glDrawElementsInstanced(GLenum mode, GLsizei count, GLenum type, const GLvoid * indices, GLsizei instancecount) {
    GL_STUB_ENTER(glDrawElementsInstanced);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(indices, 0);
    GL_STUB_PARAM(instancecount);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, GLenum, const GLvoid*, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawElementsInstanced");
    if (real) real(mode, count, type, indices, instancecount);
}

void glDrawElementsInstancedBaseVertex(GLenum mode, GLsizei count, GLenum type, const GLvoid * indices, GLsizei instancecount, GLint basevertex) {
    GL_STUB_ENTER(glDrawElementsInstancedBaseVertex);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(indices, 0);
    GL_STUB_PARAM(instancecount);
    GL_STUB_PARAM(basevertex);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, GLenum, const GLvoid*, GLsizei, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawElementsInstancedBaseVertex");
    if (real) real(mode, count, type, indices, instancecount, basevertex);
}

void glDrawPixels(GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid * pixels) {
    GL_STUB_ENTER(glDrawPixels);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLsizei, GLenum, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawPixels");
    if (real) real(width, height, format, type, pixels);
}

void glDrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const GLvoid * indices) {
    GL_STUB_ENTER(glDrawRangeElements);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(start);
    GL_STUB_PARAM(end);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(indices, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint, GLuint, GLsizei, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawRangeElements");
    if (real) real(mode, start, end, count, type, indices);
}

void glDrawRangeElementsBaseVertex(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const GLvoid * indices, GLint basevertex) {
    GL_STUB_ENTER(glDrawRangeElementsBaseVertex);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(start);
    GL_STUB_PARAM(end);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(indices, 0);
    GL_STUB_PARAM(basevertex);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint, GLuint, GLsizei, GLenum, const GLvoid*, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glDrawRangeElementsBaseVertex");
    if (real) real(mode, start, end, count, type, indices, basevertex);
}

void glEdgeFlag(GLboolean flag) {
    GL_STUB_ENTER(glEdgeFlag);
    GL_STUB_PARAM(flag);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLboolean);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEdgeFlag");
    if (real) real(flag);
}

void glEdgeFlagPointer(GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glEdgeFlagPointer);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEdgeFlagPointer");
    if (real) real(stride, pointer);
}

void glEdgeFlagv(const GLboolean * flag) {
    GL_STUB_ENTER(glEdgeFlagv);
    GL_STUB_PARAM_PTR(flag, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLboolean*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEdgeFlagv");
    if (real) real(flag);
}

void glEnable(GLenum cap) {
    GL_STUB_ENTER(glEnable);
    GL_STUB_PARAM(cap);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEnable");
    if (real) real(cap);
}

void glEnableClientState(GLenum array) {
    GL_STUB_ENTER(glEnableClientState);
    GL_STUB_PARAM(array);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEnableClientState");
    if (real) real(array);
}

void glEnableVertexAttribArray(GLuint index) {
    GL_STUB_ENTER(glEnableVertexAttribArray);
    GL_STUB_PARAM(index);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEnableVertexAttribArray");
    if (real) real(index);
}

void glEnablei(GLenum target, GLuint index) {
    GL_STUB_ENTER(glEnablei);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(index);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEnablei");
    if (real) real(target, index);
}

void glEnd(void) {
    GL_STUB_ENTER(glEnd);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEnd");
    if (real) real();
}

void glEndConditionalRender(void) {
    GL_STUB_ENTER(glEndConditionalRender);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEndConditionalRender");
    if (real) real();
}

void glEndList(void) {
    GL_STUB_ENTER(glEndList);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEndList");
    if (real) real();
}

void glEndQuery(GLenum target) {
    GL_STUB_ENTER(glEndQuery);
    GL_STUB_PARAM(target);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEndQuery");
    if (real) real(target);
}

void glEndTransformFeedback(void) {
    GL_STUB_ENTER(glEndTransformFeedback);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEndTransformFeedback");
    if (real) real();
}

void glEvalCoord1d(GLdouble u) {
    GL_STUB_ENTER(glEvalCoord1d);
    GL_STUB_PARAM(u);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalCoord1d");
    if (real) real(u);
}

void glEvalCoord1dv(const GLdouble * u) {
    GL_STUB_ENTER(glEvalCoord1dv);
    GL_STUB_PARAM_PTR(u, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalCoord1dv");
    if (real) real(u);
}

void glEvalCoord1f(GLfloat u) {
    GL_STUB_ENTER(glEvalCoord1f);
    GL_STUB_PARAM(u);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalCoord1f");
    if (real) real(u);
}

void glEvalCoord1fv(const GLfloat * u) {
    GL_STUB_ENTER(glEvalCoord1fv);
    GL_STUB_PARAM_PTR(u, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalCoord1fv");
    if (real) real(u);
}

void glEvalCoord2d(GLdouble u, GLdouble v) {
    GL_STUB_ENTER(glEvalCoord2d);
    GL_STUB_PARAM(u);
    GL_STUB_PARAM(v);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalCoord2d");
    if (real) real(u, v);
}

void glEvalCoord2dv(const GLdouble * u) {
    GL_STUB_ENTER(glEvalCoord2dv);
    GL_STUB_PARAM_PTR(u, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalCoord2dv");
    if (real) real(u);
}

void glEvalCoord2f(GLfloat u, GLfloat v) {
    GL_STUB_ENTER(glEvalCoord2f);
    GL_STUB_PARAM(u);
    GL_STUB_PARAM(v);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalCoord2f");
    if (real) real(u, v);
}

void glEvalCoord2fv(const GLfloat * u) {
    GL_STUB_ENTER(glEvalCoord2fv);
    GL_STUB_PARAM_PTR(u, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalCoord2fv");
    if (real) real(u);
}

void glEvalMesh1(GLenum mode, GLint i1, GLint i2) {
    GL_STUB_ENTER(glEvalMesh1);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(i1);
    GL_STUB_PARAM(i2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalMesh1");
    if (real) real(mode, i1, i2);
}

void glEvalMesh2(GLenum mode, GLint i1, GLint i2, GLint j1, GLint j2) {
    GL_STUB_ENTER(glEvalMesh2);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM(i1);
    GL_STUB_PARAM(i2);
    GL_STUB_PARAM(j1);
    GL_STUB_PARAM(j2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalMesh2");
    if (real) real(mode, i1, i2, j1, j2);
}

void glEvalPoint1(GLint i) {
    GL_STUB_ENTER(glEvalPoint1);
    GL_STUB_PARAM(i);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalPoint1");
    if (real) real(i);
}

void glEvalPoint2(GLint i, GLint j) {
    GL_STUB_ENTER(glEvalPoint2);
    GL_STUB_PARAM(i);
    GL_STUB_PARAM(j);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glEvalPoint2");
    if (real) real(i, j);
}

void glFeedbackBuffer(GLsizei size, GLenum type, GLfloat * buffer) {
    GL_STUB_ENTER(glFeedbackBuffer);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(buffer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFeedbackBuffer");
    if (real) real(size, type, buffer);
}

GLsync glFenceSync(GLenum condition, GLbitfield flags) {
    GL_STUB_ENTER(glFenceSync);
    GL_STUB_PARAM(condition);
    GL_STUB_PARAM(flags);
    GLsync _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLsync (*_fn)(GLenum, GLbitfield);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFenceSync");
    return real ? real(condition, flags) : (GLsync)0;
}

void glFinish(void) {
    GL_STUB_ENTER(glFinish);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFinish");
    if (real) real();
}

void glFlush(void) {
    GL_STUB_ENTER(glFlush);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFlush");
    if (real) real();
}

void glFlushMappedBufferRange(GLenum target, GLintptr offset, GLsizeiptr length) {
    GL_STUB_ENTER(glFlushMappedBufferRange);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(offset);
    GL_STUB_PARAM(length);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLintptr, GLsizeiptr);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFlushMappedBufferRange");
    if (real) real(target, offset, length);
}

void glFogCoordPointer(GLenum type, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glFogCoordPointer);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogCoordPointer");
    if (real) real(type, stride, pointer);
}

void glFogCoordd(GLdouble coord) {
    GL_STUB_ENTER(glFogCoordd);
    GL_STUB_PARAM(coord);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogCoordd");
    if (real) real(coord);
}

void glFogCoorddv(const GLdouble * coord) {
    GL_STUB_ENTER(glFogCoorddv);
    GL_STUB_PARAM_PTR(coord, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogCoorddv");
    if (real) real(coord);
}

void glFogCoordf(GLfloat coord) {
    GL_STUB_ENTER(glFogCoordf);
    GL_STUB_PARAM(coord);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogCoordf");
    if (real) real(coord);
}

void glFogCoordfv(const GLfloat * coord) {
    GL_STUB_ENTER(glFogCoordfv);
    GL_STUB_PARAM_PTR(coord, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogCoordfv");
    if (real) real(coord);
}

void glFogf(GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glFogf);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogf");
    if (real) real(pname, param);
}

void glFogfv(GLenum pname, const GLfloat * params) {
    GL_STUB_ENTER(glFogfv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 16);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogfv");
    if (real) real(pname, params);
}

void glFogi(GLenum pname, GLint param) {
    GL_STUB_ENTER(glFogi);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogi");
    if (real) real(pname, param);
}

void glFogiv(GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glFogiv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFogiv");
    if (real) real(pname, params);
}

void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer) {
    GL_STUB_ENTER(glFramebufferRenderbuffer);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(attachment);
    GL_STUB_PARAM(renderbuffertarget);
    GL_STUB_PARAM(renderbuffer);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFramebufferRenderbuffer");
    if (real) real(target, attachment, renderbuffertarget, renderbuffer);
}

void glFramebufferTexture(GLenum target, GLenum attachment, GLuint texture, GLint level) {
    GL_STUB_ENTER(glFramebufferTexture);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(attachment);
    GL_STUB_PARAM(texture);
    GL_STUB_PARAM(level);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLuint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFramebufferTexture");
    if (real) real(target, attachment, texture, level);
}

void glFramebufferTexture1D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level) {
    GL_STUB_ENTER(glFramebufferTexture1D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(attachment);
    GL_STUB_PARAM(textarget);
    GL_STUB_PARAM(texture);
    GL_STUB_PARAM(level);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLenum, GLuint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFramebufferTexture1D");
    if (real) real(target, attachment, textarget, texture, level);
}

void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level) {
    GL_STUB_ENTER(glFramebufferTexture2D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(attachment);
    GL_STUB_PARAM(textarget);
    GL_STUB_PARAM(texture);
    GL_STUB_PARAM(level);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLenum, GLuint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFramebufferTexture2D");
    if (real) real(target, attachment, textarget, texture, level);
}

void glFramebufferTexture3D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset) {
    GL_STUB_ENTER(glFramebufferTexture3D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(attachment);
    GL_STUB_PARAM(textarget);
    GL_STUB_PARAM(texture);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(zoffset);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLenum, GLuint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFramebufferTexture3D");
    if (real) real(target, attachment, textarget, texture, level, zoffset);
}

void glFramebufferTextureLayer(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer) {
    GL_STUB_ENTER(glFramebufferTextureLayer);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(attachment);
    GL_STUB_PARAM(texture);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(layer);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLuint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFramebufferTextureLayer");
    if (real) real(target, attachment, texture, level, layer);
}

void glFrontFace(GLenum mode) {
    GL_STUB_ENTER(glFrontFace);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFrontFace");
    if (real) real(mode);
}

void glFrustum(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar) {
    GL_STUB_ENTER(glFrustum);
    GL_STUB_PARAM(left);
    GL_STUB_PARAM(right);
    GL_STUB_PARAM(bottom);
    GL_STUB_PARAM(top);
    GL_STUB_PARAM(zNear);
    GL_STUB_PARAM(zFar);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glFrustum");
    if (real) real(left, right, bottom, top, zNear, zFar);
}

void glGenBuffers(GLsizei n, GLuint * buffers) {
    GL_STUB_ENTER(glGenBuffers);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(buffers, n*4);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGenBuffers");
    if (real) real(n, buffers);
}

void glGenFramebuffers(GLsizei n, GLuint * framebuffers) {
    GL_STUB_ENTER(glGenFramebuffers);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(framebuffers, n*4);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGenFramebuffers");
    if (real) real(n, framebuffers);
}

GLuint glGenLists(GLsizei range) {
    GL_STUB_ENTER(glGenLists);
    GL_STUB_PARAM(range);
    GLuint _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLuint (*_fn)(GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGenLists");
    return real ? real(range) : (GLuint)0;
}

void glGenQueries(GLsizei n, GLuint * ids) {
    GL_STUB_ENTER(glGenQueries);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(ids, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGenQueries");
    if (real) real(n, ids);
}

void glGenRenderbuffers(GLsizei n, GLuint * renderbuffers) {
    GL_STUB_ENTER(glGenRenderbuffers);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(renderbuffers, n*4);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGenRenderbuffers");
    if (real) real(n, renderbuffers);
}

void glGenTextures(GLsizei n, GLuint * textures) {
    GL_STUB_ENTER(glGenTextures);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(textures, n*4);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGenTextures");
    if (real) real(n, textures);
}

void glGenVertexArrays(GLsizei n, GLuint * arrays) {
    GL_STUB_ENTER(glGenVertexArrays);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(arrays, n*4);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGenVertexArrays");
    if (real) real(n, arrays);
}

void glGenerateMipmap(GLenum target) {
    GL_STUB_ENTER(glGenerateMipmap);
    GL_STUB_PARAM(target);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGenerateMipmap");
    if (real) real(target);
}

void glGetActiveAttrib(GLuint program, GLuint index, GLsizei bufSize, GLsizei * length, GLint * size, GLenum * type, GLchar * name) {
    GL_STUB_ENTER(glGetActiveAttrib);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(bufSize);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(size, 0);
    GL_STUB_PARAM_PTR(type, 0);
    GL_STUB_PARAM_PTR(name, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLsizei, GLsizei*, GLint*, GLenum*, GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetActiveAttrib");
    if (real) real(program, index, bufSize, length, size, type, name);
}

void glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize, GLsizei * length, GLint * size, GLenum * type, GLchar * name) {
    GL_STUB_ENTER(glGetActiveUniform);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(bufSize);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(size, 0);
    GL_STUB_PARAM_PTR(type, 0);
    GL_STUB_PARAM_PTR(name, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLsizei, GLsizei*, GLint*, GLenum*, GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetActiveUniform");
    if (real) real(program, index, bufSize, length, size, type, name);
}

void glGetActiveUniformBlockName(GLuint program, GLuint uniformBlockIndex, GLsizei bufSize, GLsizei * length, GLchar * uniformBlockName) {
    GL_STUB_ENTER(glGetActiveUniformBlockName);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(uniformBlockIndex);
    GL_STUB_PARAM(bufSize);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(uniformBlockName, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLsizei, GLsizei*, GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetActiveUniformBlockName");
    if (real) real(program, uniformBlockIndex, bufSize, length, uniformBlockName);
}

void glGetActiveUniformBlockiv(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetActiveUniformBlockiv);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(uniformBlockIndex);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetActiveUniformBlockiv");
    if (real) real(program, uniformBlockIndex, pname, params);
}

void glGetActiveUniformName(GLuint program, GLuint uniformIndex, GLsizei bufSize, GLsizei * length, GLchar * uniformName) {
    GL_STUB_ENTER(glGetActiveUniformName);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(uniformIndex);
    GL_STUB_PARAM(bufSize);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(uniformName, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLsizei, GLsizei*, GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetActiveUniformName");
    if (real) real(program, uniformIndex, bufSize, length, uniformName);
}

void glGetActiveUniformsiv(GLuint program, GLsizei uniformCount, const GLuint * uniformIndices, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetActiveUniformsiv);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(uniformCount);
    GL_STUB_PARAM_PTR(uniformIndices, 0);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei, const GLuint*, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetActiveUniformsiv");
    if (real) real(program, uniformCount, uniformIndices, pname, params);
}

void glGetAttachedShaders(GLuint program, GLsizei maxCount, GLsizei * count, GLuint * shaders) {
    GL_STUB_ENTER(glGetAttachedShaders);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(maxCount);
    GL_STUB_PARAM_PTR(count, 0);
    GL_STUB_PARAM_PTR(shaders, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei, GLsizei*, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetAttachedShaders");
    if (real) real(program, maxCount, count, shaders);
}

GLint glGetAttribLocation(GLuint program, const GLchar * name) {
    GL_STUB_ENTER(glGetAttribLocation);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM_PTR(name, (name ? strlen((const char *)(name)) + 1 : 0));
    GLint _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLint (*_fn)(GLuint, const GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetAttribLocation");
    return real ? real(program, name) : (GLint)0;
}

void glGetBooleani_v(GLenum target, GLuint index, GLboolean * data) {
    GL_STUB_ENTER(glGetBooleani_v);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint, GLboolean*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetBooleani_v");
    if (real) real(target, index, data);
}

void glGetBooleanv(GLenum pname, GLboolean * data) {
    GL_STUB_ENTER(glGetBooleanv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(data, 1);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLboolean*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetBooleanv");
    if (real) real(pname, data);
}

void glGetBufferParameteri64v(GLenum target, GLenum pname, GLint64 * params) {
    GL_STUB_ENTER(glGetBufferParameteri64v);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint64*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetBufferParameteri64v");
    if (real) real(target, pname, params);
}

void glGetBufferParameteriv(GLenum target, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetBufferParameteriv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetBufferParameteriv");
    if (real) real(target, pname, params);
}

void glGetBufferPointerv(GLenum target, GLenum pname, GLvoid ** params) {
    GL_STUB_ENTER(glGetBufferPointerv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLvoid**);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetBufferPointerv");
    if (real) real(target, pname, params);
}

void glGetBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, GLvoid * data) {
    GL_STUB_ENTER(glGetBufferSubData);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(offset);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLintptr, GLsizeiptr, GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetBufferSubData");
    if (real) real(target, offset, size, data);
}

void glGetClipPlane(GLenum plane, GLdouble * equation) {
    GL_STUB_ENTER(glGetClipPlane);
    GL_STUB_PARAM(plane);
    GL_STUB_PARAM_PTR(equation, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetClipPlane");
    if (real) real(plane, equation);
}

void glGetCompressedTexImage(GLenum target, GLint level, GLvoid * img) {
    GL_STUB_ENTER(glGetCompressedTexImage);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM_PTR(img, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetCompressedTexImage");
    if (real) real(target, level, img);
}

void glGetDoublev(GLenum pname, GLdouble * data) {
    GL_STUB_ENTER(glGetDoublev);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(data, 8);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetDoublev");
    if (real) real(pname, data);
}

GLenum glGetError(void) {
    GL_STUB_ENTER(glGetError);
    GLenum _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLenum (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetError");
    return real ? real() : (GLenum)0;
}

void glGetFloatv(GLenum pname, GLfloat * data) {
    GL_STUB_ENTER(glGetFloatv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(data, 4);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetFloatv");
    if (real) real(pname, data);
}

GLint glGetFragDataLocation(GLuint program, const GLchar * name) {
    GL_STUB_ENTER(glGetFragDataLocation);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM_PTR(name, 0);
    GLint _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLint (*_fn)(GLuint, const GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetFragDataLocation");
    return real ? real(program, name) : (GLint)0;
}

void glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetFramebufferAttachmentParameteriv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(attachment);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetFramebufferAttachmentParameteriv");
    if (real) real(target, attachment, pname, params);
}

void glGetInteger64i_v(GLenum target, GLuint index, GLint64 * data) {
    GL_STUB_ENTER(glGetInteger64i_v);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint, GLint64*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetInteger64i_v");
    if (real) real(target, index, data);
}

void glGetInteger64v(GLenum pname, GLint64 * data) {
    GL_STUB_ENTER(glGetInteger64v);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint64*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetInteger64v");
    if (real) real(pname, data);
}

void glGetIntegeri_v(GLenum target, GLuint index, GLint * data) {
    GL_STUB_ENTER(glGetIntegeri_v);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(data, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetIntegeri_v");
    if (real) real(target, index, data);
}

void glGetIntegerv(GLenum pname, GLint * data) {
    GL_STUB_ENTER(glGetIntegerv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(data, 4);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetIntegerv");
    if (real) real(pname, data);
}

void glGetLightfv(GLenum light, GLenum pname, GLfloat * params) {
    GL_STUB_ENTER(glGetLightfv);
    GL_STUB_PARAM(light);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetLightfv");
    if (real) real(light, pname, params);
}

void glGetLightiv(GLenum light, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetLightiv);
    GL_STUB_PARAM(light);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetLightiv");
    if (real) real(light, pname, params);
}

void glGetMapdv(GLenum target, GLenum query, GLdouble * v) {
    GL_STUB_ENTER(glGetMapdv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(query);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetMapdv");
    if (real) real(target, query, v);
}

void glGetMapfv(GLenum target, GLenum query, GLfloat * v) {
    GL_STUB_ENTER(glGetMapfv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(query);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetMapfv");
    if (real) real(target, query, v);
}

void glGetMapiv(GLenum target, GLenum query, GLint * v) {
    GL_STUB_ENTER(glGetMapiv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(query);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetMapiv");
    if (real) real(target, query, v);
}

void glGetMaterialfv(GLenum face, GLenum pname, GLfloat * params) {
    GL_STUB_ENTER(glGetMaterialfv);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetMaterialfv");
    if (real) real(face, pname, params);
}

void glGetMaterialiv(GLenum face, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetMaterialiv);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetMaterialiv");
    if (real) real(face, pname, params);
}

void glGetMultisamplefv(GLenum pname, GLuint index, GLfloat * val) {
    GL_STUB_ENTER(glGetMultisamplefv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(val, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetMultisamplefv");
    if (real) real(pname, index, val);
}

void glGetPixelMapfv(GLenum map, GLfloat * values) {
    GL_STUB_ENTER(glGetPixelMapfv);
    GL_STUB_PARAM(map);
    GL_STUB_PARAM_PTR(values, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetPixelMapfv");
    if (real) real(map, values);
}

void glGetPixelMapuiv(GLenum map, GLuint * values) {
    GL_STUB_ENTER(glGetPixelMapuiv);
    GL_STUB_PARAM(map);
    GL_STUB_PARAM_PTR(values, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetPixelMapuiv");
    if (real) real(map, values);
}

void glGetPixelMapusv(GLenum map, GLushort * values) {
    GL_STUB_ENTER(glGetPixelMapusv);
    GL_STUB_PARAM(map);
    GL_STUB_PARAM_PTR(values, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLushort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetPixelMapusv");
    if (real) real(map, values);
}

void glGetPointerv(GLenum pname, GLvoid ** params) {
    GL_STUB_ENTER(glGetPointerv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLvoid**);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetPointerv");
    if (real) real(pname, params);
}

void glGetPolygonStipple(GLubyte * mask) {
    GL_STUB_ENTER(glGetPolygonStipple);
    GL_STUB_PARAM_PTR(mask, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetPolygonStipple");
    if (real) real(mask);
}

void glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei * length, GLchar * infoLog) {
    GL_STUB_ENTER(glGetProgramInfoLog);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(bufSize);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(infoLog, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei, GLsizei*, GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetProgramInfoLog");
    if (real) real(program, bufSize, length, infoLog);
}

void glGetProgramiv(GLuint program, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetProgramiv);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetProgramiv");
    if (real) real(program, pname, params);
}

void glGetQueryObjectiv(GLuint id, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetQueryObjectiv);
    GL_STUB_PARAM(id);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetQueryObjectiv");
    if (real) real(id, pname, params);
}

void glGetQueryObjectuiv(GLuint id, GLenum pname, GLuint * params) {
    GL_STUB_ENTER(glGetQueryObjectuiv);
    GL_STUB_PARAM(id);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetQueryObjectuiv");
    if (real) real(id, pname, params);
}

void glGetQueryiv(GLenum target, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetQueryiv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetQueryiv");
    if (real) real(target, pname, params);
}

void glGetRenderbufferParameteriv(GLenum target, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetRenderbufferParameteriv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetRenderbufferParameteriv");
    if (real) real(target, pname, params);
}

void glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei * length, GLchar * infoLog) {
    GL_STUB_ENTER(glGetShaderInfoLog);
    GL_STUB_PARAM(shader);
    GL_STUB_PARAM(bufSize);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(infoLog, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei, GLsizei*, GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetShaderInfoLog");
    if (real) real(shader, bufSize, length, infoLog);
}

void glGetShaderSource(GLuint shader, GLsizei bufSize, GLsizei * length, GLchar * source) {
    GL_STUB_ENTER(glGetShaderSource);
    GL_STUB_PARAM(shader);
    GL_STUB_PARAM(bufSize);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(source, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei, GLsizei*, GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetShaderSource");
    if (real) real(shader, bufSize, length, source);
}

void glGetShaderiv(GLuint shader, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetShaderiv);
    GL_STUB_PARAM(shader);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetShaderiv");
    if (real) real(shader, pname, params);
}

GLubyte glGetString(GLenum name) {
    GL_STUB_ENTER(glGetString);
    GL_STUB_PARAM(name);
    GLubyte _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLubyte (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetString");
    return real ? real(name) : (GLubyte)0;
}

GLubyte glGetStringi(GLenum name, GLuint index) {
    GL_STUB_ENTER(glGetStringi);
    GL_STUB_PARAM(name);
    GL_STUB_PARAM(index);
    GLubyte _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLubyte (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetStringi");
    return real ? real(name, index) : (GLubyte)0;
}

void glGetSynciv(GLsync sync, GLenum pname, GLsizei count, GLsizei * length, GLint * values) {
    GL_STUB_ENTER(glGetSynciv);
    GL_STUB_PARAM(sync);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(values, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsync, GLenum, GLsizei, GLsizei*, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetSynciv");
    if (real) real(sync, pname, count, length, values);
}

void glGetTexEnvfv(GLenum target, GLenum pname, GLfloat * params) {
    GL_STUB_ENTER(glGetTexEnvfv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexEnvfv");
    if (real) real(target, pname, params);
}

void glGetTexEnviv(GLenum target, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetTexEnviv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexEnviv");
    if (real) real(target, pname, params);
}

void glGetTexGendv(GLenum coord, GLenum pname, GLdouble * params) {
    GL_STUB_ENTER(glGetTexGendv);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexGendv");
    if (real) real(coord, pname, params);
}

void glGetTexGenfv(GLenum coord, GLenum pname, GLfloat * params) {
    GL_STUB_ENTER(glGetTexGenfv);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexGenfv");
    if (real) real(coord, pname, params);
}

void glGetTexGeniv(GLenum coord, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetTexGeniv);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexGeniv");
    if (real) real(coord, pname, params);
}

void glGetTexImage(GLenum target, GLint level, GLenum format, GLenum type, GLvoid * pixels) {
    GL_STUB_ENTER(glGetTexImage);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLenum, GLenum, GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexImage");
    if (real) real(target, level, format, type, pixels);
}

void glGetTexLevelParameterfv(GLenum target, GLint level, GLenum pname, GLfloat * params) {
    GL_STUB_ENTER(glGetTexLevelParameterfv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexLevelParameterfv");
    if (real) real(target, level, pname, params);
}

void glGetTexLevelParameteriv(GLenum target, GLint level, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetTexLevelParameteriv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexLevelParameteriv");
    if (real) real(target, level, pname, params);
}

void glGetTexParameterIiv(GLenum target, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetTexParameterIiv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexParameterIiv");
    if (real) real(target, pname, params);
}

void glGetTexParameterIuiv(GLenum target, GLenum pname, GLuint * params) {
    GL_STUB_ENTER(glGetTexParameterIuiv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexParameterIuiv");
    if (real) real(target, pname, params);
}

void glGetTexParameterfv(GLenum target, GLenum pname, GLfloat * params) {
    GL_STUB_ENTER(glGetTexParameterfv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexParameterfv");
    if (real) real(target, pname, params);
}

void glGetTexParameteriv(GLenum target, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetTexParameteriv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTexParameteriv");
    if (real) real(target, pname, params);
}

void glGetTransformFeedbackVarying(GLuint program, GLuint index, GLsizei bufSize, GLsizei * length, GLsizei * size, GLenum * type, GLchar * name) {
    GL_STUB_ENTER(glGetTransformFeedbackVarying);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(bufSize);
    GL_STUB_PARAM_PTR(length, 0);
    GL_STUB_PARAM_PTR(size, 0);
    GL_STUB_PARAM_PTR(type, 0);
    GL_STUB_PARAM_PTR(name, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLsizei, GLsizei*, GLsizei*, GLenum*, GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetTransformFeedbackVarying");
    if (real) real(program, index, bufSize, length, size, type, name);
}

GLuint glGetUniformBlockIndex(GLuint program, const GLchar * uniformBlockName) {
    GL_STUB_ENTER(glGetUniformBlockIndex);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM_PTR(uniformBlockName, 0);
    GLuint _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLuint (*_fn)(GLuint, const GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetUniformBlockIndex");
    return real ? real(program, uniformBlockName) : (GLuint)0;
}

void glGetUniformIndices(GLuint program, GLsizei uniformCount, const GLchar ** uniformNames, GLuint * uniformIndices) {
    GL_STUB_ENTER(glGetUniformIndices);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(uniformCount);
    GL_STUB_PARAM_PTR(uniformNames, 0);
    GL_STUB_PARAM_PTR(uniformIndices, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei, const GLchar**, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetUniformIndices");
    if (real) real(program, uniformCount, uniformNames, uniformIndices);
}

GLint glGetUniformLocation(GLuint program, const GLchar * name) {
    GL_STUB_ENTER(glGetUniformLocation);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM_PTR(name, (name ? strlen((const char *)(name)) + 1 : 0));
    GLint _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLint (*_fn)(GLuint, const GLchar*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetUniformLocation");
    return real ? real(program, name) : (GLint)0;
}

void glGetUniformfv(GLuint program, GLint location, GLfloat * params) {
    GL_STUB_ENTER(glGetUniformfv);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetUniformfv");
    if (real) real(program, location, params);
}

void glGetUniformiv(GLuint program, GLint location, GLint * params) {
    GL_STUB_ENTER(glGetUniformiv);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetUniformiv");
    if (real) real(program, location, params);
}

void glGetUniformuiv(GLuint program, GLint location, GLuint * params) {
    GL_STUB_ENTER(glGetUniformuiv);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetUniformuiv");
    if (real) real(program, location, params);
}

void glGetVertexAttribIiv(GLuint index, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetVertexAttribIiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetVertexAttribIiv");
    if (real) real(index, pname, params);
}

void glGetVertexAttribIuiv(GLuint index, GLenum pname, GLuint * params) {
    GL_STUB_ENTER(glGetVertexAttribIuiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetVertexAttribIuiv");
    if (real) real(index, pname, params);
}

void glGetVertexAttribPointerv(GLuint index, GLenum pname, GLvoid ** pointer) {
    GL_STUB_ENTER(glGetVertexAttribPointerv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLvoid**);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetVertexAttribPointerv");
    if (real) real(index, pname, pointer);
}

void glGetVertexAttribdv(GLuint index, GLenum pname, GLdouble * params) {
    GL_STUB_ENTER(glGetVertexAttribdv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetVertexAttribdv");
    if (real) real(index, pname, params);
}

void glGetVertexAttribfv(GLuint index, GLenum pname, GLfloat * params) {
    GL_STUB_ENTER(glGetVertexAttribfv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetVertexAttribfv");
    if (real) real(index, pname, params);
}

void glGetVertexAttribiv(GLuint index, GLenum pname, GLint * params) {
    GL_STUB_ENTER(glGetVertexAttribiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum, GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glGetVertexAttribiv");
    if (real) real(index, pname, params);
}

void glHint(GLenum target, GLenum mode) {
    GL_STUB_ENTER(glHint);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glHint");
    if (real) real(target, mode);
}

void glIndexMask(GLuint mask) {
    GL_STUB_ENTER(glIndexMask);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexMask");
    if (real) real(mask);
}

void glIndexPointer(GLenum type, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glIndexPointer);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexPointer");
    if (real) real(type, stride, pointer);
}

void glIndexd(GLdouble c) {
    GL_STUB_ENTER(glIndexd);
    GL_STUB_PARAM(c);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexd");
    if (real) real(c);
}

void glIndexdv(const GLdouble * c) {
    GL_STUB_ENTER(glIndexdv);
    GL_STUB_PARAM_PTR(c, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexdv");
    if (real) real(c);
}

void glIndexf(GLfloat c) {
    GL_STUB_ENTER(glIndexf);
    GL_STUB_PARAM(c);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexf");
    if (real) real(c);
}

void glIndexfv(const GLfloat * c) {
    GL_STUB_ENTER(glIndexfv);
    GL_STUB_PARAM_PTR(c, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexfv");
    if (real) real(c);
}

void glIndexi(GLint c) {
    GL_STUB_ENTER(glIndexi);
    GL_STUB_PARAM(c);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexi");
    if (real) real(c);
}

void glIndexiv(const GLint * c) {
    GL_STUB_ENTER(glIndexiv);
    GL_STUB_PARAM_PTR(c, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexiv");
    if (real) real(c);
}

void glIndexs(GLshort c) {
    GL_STUB_ENTER(glIndexs);
    GL_STUB_PARAM(c);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexs");
    if (real) real(c);
}

void glIndexsv(const GLshort * c) {
    GL_STUB_ENTER(glIndexsv);
    GL_STUB_PARAM_PTR(c, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexsv");
    if (real) real(c);
}

void glIndexub(GLubyte c) {
    GL_STUB_ENTER(glIndexub);
    GL_STUB_PARAM(c);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLubyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexub");
    if (real) real(c);
}

void glIndexubv(const GLubyte * c) {
    GL_STUB_ENTER(glIndexubv);
    GL_STUB_PARAM_PTR(c, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIndexubv");
    if (real) real(c);
}

void glInitNames(void) {
    GL_STUB_ENTER(glInitNames);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glInitNames");
    if (real) real();
}

void glInterleavedArrays(GLenum format, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glInterleavedArrays);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glInterleavedArrays");
    if (real) real(format, stride, pointer);
}

GLboolean glIsBuffer(GLuint buffer) {
    GL_STUB_ENTER(glIsBuffer);
    GL_STUB_PARAM(buffer);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsBuffer");
    return real ? real(buffer) : (GLboolean)0;
}

GLboolean glIsEnabled(GLenum cap) {
    GL_STUB_ENTER(glIsEnabled);
    GL_STUB_PARAM(cap);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsEnabled");
    return real ? real(cap) : (GLboolean)0;
}

GLboolean glIsEnabledi(GLenum target, GLuint index) {
    GL_STUB_ENTER(glIsEnabledi);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(index);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsEnabledi");
    return real ? real(target, index) : (GLboolean)0;
}

GLboolean glIsFramebuffer(GLuint framebuffer) {
    GL_STUB_ENTER(glIsFramebuffer);
    GL_STUB_PARAM(framebuffer);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsFramebuffer");
    return real ? real(framebuffer) : (GLboolean)0;
}

GLboolean glIsList(GLuint list) {
    GL_STUB_ENTER(glIsList);
    GL_STUB_PARAM(list);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsList");
    return real ? real(list) : (GLboolean)0;
}

GLboolean glIsProgram(GLuint program) {
    GL_STUB_ENTER(glIsProgram);
    GL_STUB_PARAM(program);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsProgram");
    return real ? real(program) : (GLboolean)0;
}

GLboolean glIsQuery(GLuint id) {
    GL_STUB_ENTER(glIsQuery);
    GL_STUB_PARAM(id);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsQuery");
    return real ? real(id) : (GLboolean)0;
}

GLboolean glIsRenderbuffer(GLuint renderbuffer) {
    GL_STUB_ENTER(glIsRenderbuffer);
    GL_STUB_PARAM(renderbuffer);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsRenderbuffer");
    return real ? real(renderbuffer) : (GLboolean)0;
}

GLboolean glIsShader(GLuint shader) {
    GL_STUB_ENTER(glIsShader);
    GL_STUB_PARAM(shader);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsShader");
    return real ? real(shader) : (GLboolean)0;
}

GLboolean glIsSync(GLsync sync) {
    GL_STUB_ENTER(glIsSync);
    GL_STUB_PARAM(sync);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLsync);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsSync");
    return real ? real(sync) : (GLboolean)0;
}

GLboolean glIsTexture(GLuint texture) {
    GL_STUB_ENTER(glIsTexture);
    GL_STUB_PARAM(texture);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsTexture");
    return real ? real(texture) : (GLboolean)0;
}

GLboolean glIsVertexArray(GLuint array) {
    GL_STUB_ENTER(glIsVertexArray);
    GL_STUB_PARAM(array);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glIsVertexArray");
    return real ? real(array) : (GLboolean)0;
}

void glLightModelf(GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glLightModelf);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLightModelf");
    if (real) real(pname, param);
}

void glLightModelfv(GLenum pname, const GLfloat * params) {
    GL_STUB_ENTER(glLightModelfv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 16);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLightModelfv");
    if (real) real(pname, params);
}

void glLightModeli(GLenum pname, GLint param) {
    GL_STUB_ENTER(glLightModeli);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLightModeli");
    if (real) real(pname, param);
}

void glLightModeliv(GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glLightModeliv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLightModeliv");
    if (real) real(pname, params);
}

void glLightf(GLenum light, GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glLightf);
    GL_STUB_PARAM(light);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLightf");
    if (real) real(light, pname, param);
}

void glLightfv(GLenum light, GLenum pname, const GLfloat * params) {
    GL_STUB_ENTER(glLightfv);
    GL_STUB_PARAM(light);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 16);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLightfv");
    if (real) real(light, pname, params);
}

void glLighti(GLenum light, GLenum pname, GLint param) {
    GL_STUB_ENTER(glLighti);
    GL_STUB_PARAM(light);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLighti");
    if (real) real(light, pname, param);
}

void glLightiv(GLenum light, GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glLightiv);
    GL_STUB_PARAM(light);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLightiv");
    if (real) real(light, pname, params);
}

void glLineStipple(GLint factor, GLushort pattern) {
    GL_STUB_ENTER(glLineStipple);
    GL_STUB_PARAM(factor);
    GL_STUB_PARAM(pattern);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLushort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLineStipple");
    if (real) real(factor, pattern);
}

void glLineWidth(GLfloat width) {
    GL_STUB_ENTER(glLineWidth);
    GL_STUB_PARAM(width);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLineWidth");
    if (real) real(width);
}

void glLinkProgram(GLuint program) {
    GL_STUB_ENTER(glLinkProgram);
    GL_STUB_PARAM(program);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLinkProgram");
    if (real) real(program);
}

void glListBase(GLuint base) {
    GL_STUB_ENTER(glListBase);
    GL_STUB_PARAM(base);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glListBase");
    if (real) real(base);
}

void glLoadIdentity(void) {
    GL_STUB_ENTER(glLoadIdentity);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLoadIdentity");
    if (real) real();
}

void glLoadMatrixd(const GLdouble * m) {
    GL_STUB_ENTER(glLoadMatrixd);
    GL_STUB_PARAM_PTR(m, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLoadMatrixd");
    if (real) real(m);
}

void glLoadMatrixf(const GLfloat * m) {
    GL_STUB_ENTER(glLoadMatrixf);
    GL_STUB_PARAM_PTR(m, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLoadMatrixf");
    if (real) real(m);
}

void glLoadName(GLuint name) {
    GL_STUB_ENTER(glLoadName);
    GL_STUB_PARAM(name);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLoadName");
    if (real) real(name);
}

void glLoadTransposeMatrixd(const GLdouble * m) {
    GL_STUB_ENTER(glLoadTransposeMatrixd);
    GL_STUB_PARAM_PTR(m, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLoadTransposeMatrixd");
    if (real) real(m);
}

void glLoadTransposeMatrixf(const GLfloat * m) {
    GL_STUB_ENTER(glLoadTransposeMatrixf);
    GL_STUB_PARAM_PTR(m, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLoadTransposeMatrixf");
    if (real) real(m);
}

void glLogicOp(GLenum opcode) {
    GL_STUB_ENTER(glLogicOp);
    GL_STUB_PARAM(opcode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glLogicOp");
    if (real) real(opcode);
}

void glMap1d(GLenum target, GLdouble u1, GLdouble u2, GLint stride, GLint order, const GLdouble * points) {
    GL_STUB_ENTER(glMap1d);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(u1);
    GL_STUB_PARAM(u2);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM(order);
    GL_STUB_PARAM_PTR(points, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLdouble, GLdouble, GLint, GLint, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMap1d");
    if (real) real(target, u1, u2, stride, order, points);
}

void glMap1f(GLenum target, GLfloat u1, GLfloat u2, GLint stride, GLint order, const GLfloat * points) {
    GL_STUB_ENTER(glMap1f);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(u1);
    GL_STUB_PARAM(u2);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM(order);
    GL_STUB_PARAM_PTR(points, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat, GLfloat, GLint, GLint, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMap1f");
    if (real) real(target, u1, u2, stride, order, points);
}

void glMap2d(GLenum target, GLdouble u1, GLdouble u2, GLint ustride, GLint uorder, GLdouble v1, GLdouble v2, GLint vstride, GLint vorder, const GLdouble * points) {
    GL_STUB_ENTER(glMap2d);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(u1);
    GL_STUB_PARAM(u2);
    GL_STUB_PARAM(ustride);
    GL_STUB_PARAM(uorder);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    GL_STUB_PARAM(vstride);
    GL_STUB_PARAM(vorder);
    GL_STUB_PARAM_PTR(points, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLdouble, GLdouble, GLint, GLint, GLdouble, GLdouble, GLint, GLint, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMap2d");
    if (real) real(target, u1, u2, ustride, uorder, v1, v2, vstride, vorder, points);
}

void glMap2f(GLenum target, GLfloat u1, GLfloat u2, GLint ustride, GLint uorder, GLfloat v1, GLfloat v2, GLint vstride, GLint vorder, const GLfloat * points) {
    GL_STUB_ENTER(glMap2f);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(u1);
    GL_STUB_PARAM(u2);
    GL_STUB_PARAM(ustride);
    GL_STUB_PARAM(uorder);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    GL_STUB_PARAM(vstride);
    GL_STUB_PARAM(vorder);
    GL_STUB_PARAM_PTR(points, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat, GLfloat, GLint, GLint, GLfloat, GLfloat, GLint, GLint, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMap2f");
    if (real) real(target, u1, u2, ustride, uorder, v1, v2, vstride, vorder, points);
}

void glMapBuffer(GLenum target, GLenum access) {
    GL_STUB_ENTER(glMapBuffer);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(access);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMapBuffer");
    if (real) real(target, access);
}

void glMapBufferRange(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access) {
    GL_STUB_ENTER(glMapBufferRange);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(offset);
    GL_STUB_PARAM(length);
    GL_STUB_PARAM(access);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLintptr, GLsizeiptr, GLbitfield);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMapBufferRange");
    if (real) real(target, offset, length, access);
}

void glMapGrid1d(GLint un, GLdouble u1, GLdouble u2) {
    GL_STUB_ENTER(glMapGrid1d);
    GL_STUB_PARAM(un);
    GL_STUB_PARAM(u1);
    GL_STUB_PARAM(u2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMapGrid1d");
    if (real) real(un, u1, u2);
}

void glMapGrid1f(GLint un, GLfloat u1, GLfloat u2) {
    GL_STUB_ENTER(glMapGrid1f);
    GL_STUB_PARAM(un);
    GL_STUB_PARAM(u1);
    GL_STUB_PARAM(u2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMapGrid1f");
    if (real) real(un, u1, u2);
}

void glMapGrid2d(GLint un, GLdouble u1, GLdouble u2, GLint vn, GLdouble v1, GLdouble v2) {
    GL_STUB_ENTER(glMapGrid2d);
    GL_STUB_PARAM(un);
    GL_STUB_PARAM(u1);
    GL_STUB_PARAM(u2);
    GL_STUB_PARAM(vn);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLdouble, GLdouble, GLint, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMapGrid2d");
    if (real) real(un, u1, u2, vn, v1, v2);
}

void glMapGrid2f(GLint un, GLfloat u1, GLfloat u2, GLint vn, GLfloat v1, GLfloat v2) {
    GL_STUB_ENTER(glMapGrid2f);
    GL_STUB_PARAM(un);
    GL_STUB_PARAM(u1);
    GL_STUB_PARAM(u2);
    GL_STUB_PARAM(vn);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLfloat, GLfloat, GLint, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMapGrid2f");
    if (real) real(un, u1, u2, vn, v1, v2);
}

void glMaterialf(GLenum face, GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glMaterialf);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMaterialf");
    if (real) real(face, pname, param);
}

void glMaterialfv(GLenum face, GLenum pname, const GLfloat * params) {
    GL_STUB_ENTER(glMaterialfv);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 16);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMaterialfv");
    if (real) real(face, pname, params);
}

void glMateriali(GLenum face, GLenum pname, GLint param) {
    GL_STUB_ENTER(glMateriali);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMateriali");
    if (real) real(face, pname, param);
}

void glMaterialiv(GLenum face, GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glMaterialiv);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMaterialiv");
    if (real) real(face, pname, params);
}

void glMatrixMode(GLenum mode) {
    GL_STUB_ENTER(glMatrixMode);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMatrixMode");
    if (real) real(mode);
}

void glMultMatrixd(const GLdouble * m) {
    GL_STUB_ENTER(glMultMatrixd);
    GL_STUB_PARAM_PTR(m, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultMatrixd");
    if (real) real(m);
}

void glMultMatrixf(const GLfloat * m) {
    GL_STUB_ENTER(glMultMatrixf);
    GL_STUB_PARAM_PTR(m, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultMatrixf");
    if (real) real(m);
}

void glMultTransposeMatrixd(const GLdouble * m) {
    GL_STUB_ENTER(glMultTransposeMatrixd);
    GL_STUB_PARAM_PTR(m, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultTransposeMatrixd");
    if (real) real(m);
}

void glMultTransposeMatrixf(const GLfloat * m) {
    GL_STUB_ENTER(glMultTransposeMatrixf);
    GL_STUB_PARAM_PTR(m, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultTransposeMatrixf");
    if (real) real(m);
}

void glMultiDrawArrays(GLenum mode, const GLint * first, const GLsizei * count, GLsizei drawcount) {
    GL_STUB_ENTER(glMultiDrawArrays);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM_PTR(first, 0);
    GL_STUB_PARAM_PTR(count, 0);
    GL_STUB_PARAM(drawcount);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLint*, const GLsizei*, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiDrawArrays");
    if (real) real(mode, first, count, drawcount);
}

void glMultiDrawElements(GLenum mode, const GLsizei * count, GLenum type, const GLvoid ** indices, GLsizei drawcount) {
    GL_STUB_ENTER(glMultiDrawElements);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM_PTR(count, 0);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(indices, 0);
    GL_STUB_PARAM(drawcount);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLsizei*, GLenum, const GLvoid**, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiDrawElements");
    if (real) real(mode, count, type, indices, drawcount);
}

void glMultiDrawElementsBaseVertex(GLenum mode, const GLsizei * count, GLenum type, const GLvoid ** indices, GLsizei drawcount, const GLint * basevertex) {
    GL_STUB_ENTER(glMultiDrawElementsBaseVertex);
    GL_STUB_PARAM(mode);
    GL_STUB_PARAM_PTR(count, 0);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(indices, 0);
    GL_STUB_PARAM(drawcount);
    GL_STUB_PARAM_PTR(basevertex, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLsizei*, GLenum, const GLvoid**, GLsizei, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiDrawElementsBaseVertex");
    if (real) real(mode, count, type, indices, drawcount, basevertex);
}

void glMultiTexCoord1d(GLenum target, GLdouble s) {
    GL_STUB_ENTER(glMultiTexCoord1d);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord1d");
    if (real) real(target, s);
}

void glMultiTexCoord1dv(GLenum target, const GLdouble * v) {
    GL_STUB_ENTER(glMultiTexCoord1dv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord1dv");
    if (real) real(target, v);
}

void glMultiTexCoord1f(GLenum target, GLfloat s) {
    GL_STUB_ENTER(glMultiTexCoord1f);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord1f");
    if (real) real(target, s);
}

void glMultiTexCoord1fv(GLenum target, const GLfloat * v) {
    GL_STUB_ENTER(glMultiTexCoord1fv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord1fv");
    if (real) real(target, v);
}

void glMultiTexCoord1i(GLenum target, GLint s) {
    GL_STUB_ENTER(glMultiTexCoord1i);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord1i");
    if (real) real(target, s);
}

void glMultiTexCoord1iv(GLenum target, const GLint * v) {
    GL_STUB_ENTER(glMultiTexCoord1iv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord1iv");
    if (real) real(target, v);
}

void glMultiTexCoord1s(GLenum target, GLshort s) {
    GL_STUB_ENTER(glMultiTexCoord1s);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord1s");
    if (real) real(target, s);
}

void glMultiTexCoord1sv(GLenum target, const GLshort * v) {
    GL_STUB_ENTER(glMultiTexCoord1sv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord1sv");
    if (real) real(target, v);
}

void glMultiTexCoord2d(GLenum target, GLdouble s, GLdouble t) {
    GL_STUB_ENTER(glMultiTexCoord2d);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord2d");
    if (real) real(target, s, t);
}

void glMultiTexCoord2dv(GLenum target, const GLdouble * v) {
    GL_STUB_ENTER(glMultiTexCoord2dv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord2dv");
    if (real) real(target, v);
}

void glMultiTexCoord2f(GLenum target, GLfloat s, GLfloat t) {
    GL_STUB_ENTER(glMultiTexCoord2f);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord2f");
    if (real) real(target, s, t);
}

void glMultiTexCoord2fv(GLenum target, const GLfloat * v) {
    GL_STUB_ENTER(glMultiTexCoord2fv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord2fv");
    if (real) real(target, v);
}

void glMultiTexCoord2i(GLenum target, GLint s, GLint t) {
    GL_STUB_ENTER(glMultiTexCoord2i);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord2i");
    if (real) real(target, s, t);
}

void glMultiTexCoord2iv(GLenum target, const GLint * v) {
    GL_STUB_ENTER(glMultiTexCoord2iv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord2iv");
    if (real) real(target, v);
}

void glMultiTexCoord2s(GLenum target, GLshort s, GLshort t) {
    GL_STUB_ENTER(glMultiTexCoord2s);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord2s");
    if (real) real(target, s, t);
}

void glMultiTexCoord2sv(GLenum target, const GLshort * v) {
    GL_STUB_ENTER(glMultiTexCoord2sv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord2sv");
    if (real) real(target, v);
}

void glMultiTexCoord3d(GLenum target, GLdouble s, GLdouble t, GLdouble r) {
    GL_STUB_ENTER(glMultiTexCoord3d);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord3d");
    if (real) real(target, s, t, r);
}

void glMultiTexCoord3dv(GLenum target, const GLdouble * v) {
    GL_STUB_ENTER(glMultiTexCoord3dv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord3dv");
    if (real) real(target, v);
}

void glMultiTexCoord3f(GLenum target, GLfloat s, GLfloat t, GLfloat r) {
    GL_STUB_ENTER(glMultiTexCoord3f);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord3f");
    if (real) real(target, s, t, r);
}

void glMultiTexCoord3fv(GLenum target, const GLfloat * v) {
    GL_STUB_ENTER(glMultiTexCoord3fv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord3fv");
    if (real) real(target, v);
}

void glMultiTexCoord3i(GLenum target, GLint s, GLint t, GLint r) {
    GL_STUB_ENTER(glMultiTexCoord3i);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord3i");
    if (real) real(target, s, t, r);
}

void glMultiTexCoord3iv(GLenum target, const GLint * v) {
    GL_STUB_ENTER(glMultiTexCoord3iv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord3iv");
    if (real) real(target, v);
}

void glMultiTexCoord3s(GLenum target, GLshort s, GLshort t, GLshort r) {
    GL_STUB_ENTER(glMultiTexCoord3s);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord3s");
    if (real) real(target, s, t, r);
}

void glMultiTexCoord3sv(GLenum target, const GLshort * v) {
    GL_STUB_ENTER(glMultiTexCoord3sv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord3sv");
    if (real) real(target, v);
}

void glMultiTexCoord4d(GLenum target, GLdouble s, GLdouble t, GLdouble r, GLdouble q) {
    GL_STUB_ENTER(glMultiTexCoord4d);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(q);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord4d");
    if (real) real(target, s, t, r, q);
}

void glMultiTexCoord4dv(GLenum target, const GLdouble * v) {
    GL_STUB_ENTER(glMultiTexCoord4dv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord4dv");
    if (real) real(target, v);
}

void glMultiTexCoord4f(GLenum target, GLfloat s, GLfloat t, GLfloat r, GLfloat q) {
    GL_STUB_ENTER(glMultiTexCoord4f);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(q);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord4f");
    if (real) real(target, s, t, r, q);
}

void glMultiTexCoord4fv(GLenum target, const GLfloat * v) {
    GL_STUB_ENTER(glMultiTexCoord4fv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord4fv");
    if (real) real(target, v);
}

void glMultiTexCoord4i(GLenum target, GLint s, GLint t, GLint r, GLint q) {
    GL_STUB_ENTER(glMultiTexCoord4i);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(q);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord4i");
    if (real) real(target, s, t, r, q);
}

void glMultiTexCoord4iv(GLenum target, const GLint * v) {
    GL_STUB_ENTER(glMultiTexCoord4iv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord4iv");
    if (real) real(target, v);
}

void glMultiTexCoord4s(GLenum target, GLshort s, GLshort t, GLshort r, GLshort q) {
    GL_STUB_ENTER(glMultiTexCoord4s);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(q);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLshort, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord4s");
    if (real) real(target, s, t, r, q);
}

void glMultiTexCoord4sv(GLenum target, const GLshort * v) {
    GL_STUB_ENTER(glMultiTexCoord4sv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glMultiTexCoord4sv");
    if (real) real(target, v);
}

void glNewList(GLuint list, GLenum mode) {
    GL_STUB_ENTER(glNewList);
    GL_STUB_PARAM(list);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNewList");
    if (real) real(list, mode);
}

void glNormal3b(GLbyte nx, GLbyte ny, GLbyte nz) {
    GL_STUB_ENTER(glNormal3b);
    GL_STUB_PARAM(nx);
    GL_STUB_PARAM(ny);
    GL_STUB_PARAM(nz);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLbyte, GLbyte, GLbyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3b");
    if (real) real(nx, ny, nz);
}

void glNormal3bv(const GLbyte * v) {
    GL_STUB_ENTER(glNormal3bv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLbyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3bv");
    if (real) real(v);
}

void glNormal3d(GLdouble nx, GLdouble ny, GLdouble nz) {
    GL_STUB_ENTER(glNormal3d);
    GL_STUB_PARAM(nx);
    GL_STUB_PARAM(ny);
    GL_STUB_PARAM(nz);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3d");
    if (real) real(nx, ny, nz);
}

void glNormal3dv(const GLdouble * v) {
    GL_STUB_ENTER(glNormal3dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3dv");
    if (real) real(v);
}

void glNormal3f(GLfloat nx, GLfloat ny, GLfloat nz) {
    GL_STUB_ENTER(glNormal3f);
    GL_STUB_PARAM(nx);
    GL_STUB_PARAM(ny);
    GL_STUB_PARAM(nz);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3f");
    if (real) real(nx, ny, nz);
}

void glNormal3fv(const GLfloat * v) {
    GL_STUB_ENTER(glNormal3fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3fv");
    if (real) real(v);
}

void glNormal3i(GLint nx, GLint ny, GLint nz) {
    GL_STUB_ENTER(glNormal3i);
    GL_STUB_PARAM(nx);
    GL_STUB_PARAM(ny);
    GL_STUB_PARAM(nz);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3i");
    if (real) real(nx, ny, nz);
}

void glNormal3iv(const GLint * v) {
    GL_STUB_ENTER(glNormal3iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3iv");
    if (real) real(v);
}

void glNormal3s(GLshort nx, GLshort ny, GLshort nz) {
    GL_STUB_ENTER(glNormal3s);
    GL_STUB_PARAM(nx);
    GL_STUB_PARAM(ny);
    GL_STUB_PARAM(nz);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3s");
    if (real) real(nx, ny, nz);
}

void glNormal3sv(const GLshort * v) {
    GL_STUB_ENTER(glNormal3sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormal3sv");
    if (real) real(v);
}

void glNormalPointer(GLenum type, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glNormalPointer);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glNormalPointer");
    if (real) real(type, stride, pointer);
}

void glOrtho(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar) {
    GL_STUB_ENTER(glOrtho);
    GL_STUB_PARAM(left);
    GL_STUB_PARAM(right);
    GL_STUB_PARAM(bottom);
    GL_STUB_PARAM(top);
    GL_STUB_PARAM(zNear);
    GL_STUB_PARAM(zFar);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glOrtho");
    if (real) real(left, right, bottom, top, zNear, zFar);
}

void glPassThrough(GLfloat token) {
    GL_STUB_ENTER(glPassThrough);
    GL_STUB_PARAM(token);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPassThrough");
    if (real) real(token);
}

void glPixelMapfv(GLenum map, GLsizei mapsize, const GLfloat * values) {
    GL_STUB_ENTER(glPixelMapfv);
    GL_STUB_PARAM(map);
    GL_STUB_PARAM(mapsize);
    GL_STUB_PARAM_PTR(values, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPixelMapfv");
    if (real) real(map, mapsize, values);
}

void glPixelMapuiv(GLenum map, GLsizei mapsize, const GLuint * values) {
    GL_STUB_ENTER(glPixelMapuiv);
    GL_STUB_PARAM(map);
    GL_STUB_PARAM(mapsize);
    GL_STUB_PARAM_PTR(values, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPixelMapuiv");
    if (real) real(map, mapsize, values);
}

void glPixelMapusv(GLenum map, GLsizei mapsize, const GLushort * values) {
    GL_STUB_ENTER(glPixelMapusv);
    GL_STUB_PARAM(map);
    GL_STUB_PARAM(mapsize);
    GL_STUB_PARAM_PTR(values, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, const GLushort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPixelMapusv");
    if (real) real(map, mapsize, values);
}

void glPixelStoref(GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glPixelStoref);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPixelStoref");
    if (real) real(pname, param);
}

void glPixelStorei(GLenum pname, GLint param) {
    GL_STUB_ENTER(glPixelStorei);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPixelStorei");
    if (real) real(pname, param);
}

void glPixelTransferf(GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glPixelTransferf);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPixelTransferf");
    if (real) real(pname, param);
}

void glPixelTransferi(GLenum pname, GLint param) {
    GL_STUB_ENTER(glPixelTransferi);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPixelTransferi");
    if (real) real(pname, param);
}

void glPixelZoom(GLfloat xfactor, GLfloat yfactor) {
    GL_STUB_ENTER(glPixelZoom);
    GL_STUB_PARAM(xfactor);
    GL_STUB_PARAM(yfactor);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPixelZoom");
    if (real) real(xfactor, yfactor);
}

void glPointParameterf(GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glPointParameterf);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPointParameterf");
    if (real) real(pname, param);
}

void glPointParameterfv(GLenum pname, const GLfloat * params) {
    GL_STUB_ENTER(glPointParameterfv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPointParameterfv");
    if (real) real(pname, params);
}

void glPointParameteri(GLenum pname, GLint param) {
    GL_STUB_ENTER(glPointParameteri);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPointParameteri");
    if (real) real(pname, param);
}

void glPointParameteriv(GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glPointParameteriv);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPointParameteriv");
    if (real) real(pname, params);
}

void glPointSize(GLfloat size) {
    GL_STUB_ENTER(glPointSize);
    GL_STUB_PARAM(size);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPointSize");
    if (real) real(size);
}

void glPolygonMode(GLenum face, GLenum mode) {
    GL_STUB_ENTER(glPolygonMode);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPolygonMode");
    if (real) real(face, mode);
}

void glPolygonOffset(GLfloat factor, GLfloat units) {
    GL_STUB_ENTER(glPolygonOffset);
    GL_STUB_PARAM(factor);
    GL_STUB_PARAM(units);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPolygonOffset");
    if (real) real(factor, units);
}

void glPolygonStipple(const GLubyte * mask) {
    GL_STUB_ENTER(glPolygonStipple);
    GL_STUB_PARAM_PTR(mask, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPolygonStipple");
    if (real) real(mask);
}

void glPopAttrib(void) {
    GL_STUB_ENTER(glPopAttrib);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPopAttrib");
    if (real) real();
}

void glPopClientAttrib(void) {
    GL_STUB_ENTER(glPopClientAttrib);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPopClientAttrib");
    if (real) real();
}

void glPopMatrix(void) {
    GL_STUB_ENTER(glPopMatrix);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPopMatrix");
    if (real) real();
}

void glPopName(void) {
    GL_STUB_ENTER(glPopName);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPopName");
    if (real) real();
}

void glPrimitiveRestartIndex(GLuint index) {
    GL_STUB_ENTER(glPrimitiveRestartIndex);
    GL_STUB_PARAM(index);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPrimitiveRestartIndex");
    if (real) real(index);
}

void glPrioritizeTextures(GLsizei n, const GLuint * textures, const GLfloat * priorities) {
    GL_STUB_ENTER(glPrioritizeTextures);
    GL_STUB_PARAM(n);
    GL_STUB_PARAM_PTR(textures, 0);
    GL_STUB_PARAM_PTR(priorities, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, const GLuint*, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPrioritizeTextures");
    if (real) real(n, textures, priorities);
}

void glProvokingVertex(GLenum mode) {
    GL_STUB_ENTER(glProvokingVertex);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glProvokingVertex");
    if (real) real(mode);
}

void glPushAttrib(GLbitfield mask) {
    GL_STUB_ENTER(glPushAttrib);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLbitfield);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPushAttrib");
    if (real) real(mask);
}

void glPushClientAttrib(GLbitfield mask) {
    GL_STUB_ENTER(glPushClientAttrib);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLbitfield);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPushClientAttrib");
    if (real) real(mask);
}

void glPushMatrix(void) {
    GL_STUB_ENTER(glPushMatrix);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(void);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPushMatrix");
    if (real) real();
}

void glPushName(GLuint name) {
    GL_STUB_ENTER(glPushName);
    GL_STUB_PARAM(name);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glPushName");
    if (real) real(name);
}

void glRasterPos2d(GLdouble x, GLdouble y) {
    GL_STUB_ENTER(glRasterPos2d);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos2d");
    if (real) real(x, y);
}

void glRasterPos2dv(const GLdouble * v) {
    GL_STUB_ENTER(glRasterPos2dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos2dv");
    if (real) real(v);
}

void glRasterPos2f(GLfloat x, GLfloat y) {
    GL_STUB_ENTER(glRasterPos2f);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos2f");
    if (real) real(x, y);
}

void glRasterPos2fv(const GLfloat * v) {
    GL_STUB_ENTER(glRasterPos2fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos2fv");
    if (real) real(v);
}

void glRasterPos2i(GLint x, GLint y) {
    GL_STUB_ENTER(glRasterPos2i);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos2i");
    if (real) real(x, y);
}

void glRasterPos2iv(const GLint * v) {
    GL_STUB_ENTER(glRasterPos2iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos2iv");
    if (real) real(v);
}

void glRasterPos2s(GLshort x, GLshort y) {
    GL_STUB_ENTER(glRasterPos2s);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos2s");
    if (real) real(x, y);
}

void glRasterPos2sv(const GLshort * v) {
    GL_STUB_ENTER(glRasterPos2sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos2sv");
    if (real) real(v);
}

void glRasterPos3d(GLdouble x, GLdouble y, GLdouble z) {
    GL_STUB_ENTER(glRasterPos3d);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos3d");
    if (real) real(x, y, z);
}

void glRasterPos3dv(const GLdouble * v) {
    GL_STUB_ENTER(glRasterPos3dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos3dv");
    if (real) real(v);
}

void glRasterPos3f(GLfloat x, GLfloat y, GLfloat z) {
    GL_STUB_ENTER(glRasterPos3f);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos3f");
    if (real) real(x, y, z);
}

void glRasterPos3fv(const GLfloat * v) {
    GL_STUB_ENTER(glRasterPos3fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos3fv");
    if (real) real(v);
}

void glRasterPos3i(GLint x, GLint y, GLint z) {
    GL_STUB_ENTER(glRasterPos3i);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos3i");
    if (real) real(x, y, z);
}

void glRasterPos3iv(const GLint * v) {
    GL_STUB_ENTER(glRasterPos3iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos3iv");
    if (real) real(v);
}

void glRasterPos3s(GLshort x, GLshort y, GLshort z) {
    GL_STUB_ENTER(glRasterPos3s);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos3s");
    if (real) real(x, y, z);
}

void glRasterPos3sv(const GLshort * v) {
    GL_STUB_ENTER(glRasterPos3sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos3sv");
    if (real) real(v);
}

void glRasterPos4d(GLdouble x, GLdouble y, GLdouble z, GLdouble w) {
    GL_STUB_ENTER(glRasterPos4d);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos4d");
    if (real) real(x, y, z, w);
}

void glRasterPos4dv(const GLdouble * v) {
    GL_STUB_ENTER(glRasterPos4dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos4dv");
    if (real) real(v);
}

void glRasterPos4f(GLfloat x, GLfloat y, GLfloat z, GLfloat w) {
    GL_STUB_ENTER(glRasterPos4f);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos4f");
    if (real) real(x, y, z, w);
}

void glRasterPos4fv(const GLfloat * v) {
    GL_STUB_ENTER(glRasterPos4fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos4fv");
    if (real) real(v);
}

void glRasterPos4i(GLint x, GLint y, GLint z, GLint w) {
    GL_STUB_ENTER(glRasterPos4i);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos4i");
    if (real) real(x, y, z, w);
}

void glRasterPos4iv(const GLint * v) {
    GL_STUB_ENTER(glRasterPos4iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos4iv");
    if (real) real(v);
}

void glRasterPos4s(GLshort x, GLshort y, GLshort z, GLshort w) {
    GL_STUB_ENTER(glRasterPos4s);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos4s");
    if (real) real(x, y, z, w);
}

void glRasterPos4sv(const GLshort * v) {
    GL_STUB_ENTER(glRasterPos4sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRasterPos4sv");
    if (real) real(v);
}

void glReadBuffer(GLenum src) {
    GL_STUB_ENTER(glReadBuffer);
    GL_STUB_PARAM(src);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glReadBuffer");
    if (real) real(src);
}

void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLvoid * pixels) {
    GL_STUB_ENTER(glReadPixels);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glReadPixels");
    if (real) real(x, y, width, height, format, type, pixels);
}

void glRectd(GLdouble x1, GLdouble y1, GLdouble x2, GLdouble y2) {
    GL_STUB_ENTER(glRectd);
    GL_STUB_PARAM(x1);
    GL_STUB_PARAM(y1);
    GL_STUB_PARAM(x2);
    GL_STUB_PARAM(y2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRectd");
    if (real) real(x1, y1, x2, y2);
}

void glRectdv(const GLdouble * v1, const GLdouble * v2) {
    GL_STUB_ENTER(glRectdv);
    GL_STUB_PARAM_PTR(v1, 0);
    GL_STUB_PARAM_PTR(v2, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRectdv");
    if (real) real(v1, v2);
}

void glRectf(GLfloat x1, GLfloat y1, GLfloat x2, GLfloat y2) {
    GL_STUB_ENTER(glRectf);
    GL_STUB_PARAM(x1);
    GL_STUB_PARAM(y1);
    GL_STUB_PARAM(x2);
    GL_STUB_PARAM(y2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRectf");
    if (real) real(x1, y1, x2, y2);
}

void glRectfv(const GLfloat * v1, const GLfloat * v2) {
    GL_STUB_ENTER(glRectfv);
    GL_STUB_PARAM_PTR(v1, 0);
    GL_STUB_PARAM_PTR(v2, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRectfv");
    if (real) real(v1, v2);
}

void glRecti(GLint x1, GLint y1, GLint x2, GLint y2) {
    GL_STUB_ENTER(glRecti);
    GL_STUB_PARAM(x1);
    GL_STUB_PARAM(y1);
    GL_STUB_PARAM(x2);
    GL_STUB_PARAM(y2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRecti");
    if (real) real(x1, y1, x2, y2);
}

void glRectiv(const GLint * v1, const GLint * v2) {
    GL_STUB_ENTER(glRectiv);
    GL_STUB_PARAM_PTR(v1, 0);
    GL_STUB_PARAM_PTR(v2, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRectiv");
    if (real) real(v1, v2);
}

void glRects(GLshort x1, GLshort y1, GLshort x2, GLshort y2) {
    GL_STUB_ENTER(glRects);
    GL_STUB_PARAM(x1);
    GL_STUB_PARAM(y1);
    GL_STUB_PARAM(x2);
    GL_STUB_PARAM(y2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRects");
    if (real) real(x1, y1, x2, y2);
}

void glRectsv(const GLshort * v1, const GLshort * v2) {
    GL_STUB_ENTER(glRectsv);
    GL_STUB_PARAM_PTR(v1, 0);
    GL_STUB_PARAM_PTR(v2, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRectsv");
    if (real) real(v1, v2);
}

GLint glRenderMode(GLenum mode) {
    GL_STUB_ENTER(glRenderMode);
    GL_STUB_PARAM(mode);
    GLint _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLint (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRenderMode");
    return real ? real(mode) : (GLint)0;
}

void glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height) {
    GL_STUB_ENTER(glRenderbufferStorage);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLsizei, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRenderbufferStorage");
    if (real) real(target, internalformat, width, height);
}

void glRenderbufferStorageMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height) {
    GL_STUB_ENTER(glRenderbufferStorageMultisample);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(samples);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, GLenum, GLsizei, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRenderbufferStorageMultisample");
    if (real) real(target, samples, internalformat, width, height);
}

void glRotated(GLdouble angle, GLdouble x, GLdouble y, GLdouble z) {
    GL_STUB_ENTER(glRotated);
    GL_STUB_PARAM(angle);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRotated");
    if (real) real(angle, x, y, z);
}

void glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z) {
    GL_STUB_ENTER(glRotatef);
    GL_STUB_PARAM(angle);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glRotatef");
    if (real) real(angle, x, y, z);
}

void glSampleCoverage(GLfloat value, GLboolean invert) {
    GL_STUB_ENTER(glSampleCoverage);
    GL_STUB_PARAM(value);
    GL_STUB_PARAM(invert);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLboolean);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSampleCoverage");
    if (real) real(value, invert);
}

void glSampleMaski(GLuint maskNumber, GLbitfield mask) {
    GL_STUB_ENTER(glSampleMaski);
    GL_STUB_PARAM(maskNumber);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLbitfield);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSampleMaski");
    if (real) real(maskNumber, mask);
}

void glScaled(GLdouble x, GLdouble y, GLdouble z) {
    GL_STUB_ENTER(glScaled);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glScaled");
    if (real) real(x, y, z);
}

void glScalef(GLfloat x, GLfloat y, GLfloat z) {
    GL_STUB_ENTER(glScalef);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glScalef");
    if (real) real(x, y, z);
}

void glScissor(GLint x, GLint y, GLsizei width, GLsizei height) {
    GL_STUB_ENTER(glScissor);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLsizei, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glScissor");
    if (real) real(x, y, width, height);
}

void glSecondaryColor3b(GLbyte red, GLbyte green, GLbyte blue) {
    GL_STUB_ENTER(glSecondaryColor3b);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLbyte, GLbyte, GLbyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3b");
    if (real) real(red, green, blue);
}

void glSecondaryColor3bv(const GLbyte * v) {
    GL_STUB_ENTER(glSecondaryColor3bv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLbyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3bv");
    if (real) real(v);
}

void glSecondaryColor3d(GLdouble red, GLdouble green, GLdouble blue) {
    GL_STUB_ENTER(glSecondaryColor3d);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3d");
    if (real) real(red, green, blue);
}

void glSecondaryColor3dv(const GLdouble * v) {
    GL_STUB_ENTER(glSecondaryColor3dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3dv");
    if (real) real(v);
}

void glSecondaryColor3f(GLfloat red, GLfloat green, GLfloat blue) {
    GL_STUB_ENTER(glSecondaryColor3f);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3f");
    if (real) real(red, green, blue);
}

void glSecondaryColor3fv(const GLfloat * v) {
    GL_STUB_ENTER(glSecondaryColor3fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3fv");
    if (real) real(v);
}

void glSecondaryColor3i(GLint red, GLint green, GLint blue) {
    GL_STUB_ENTER(glSecondaryColor3i);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3i");
    if (real) real(red, green, blue);
}

void glSecondaryColor3iv(const GLint * v) {
    GL_STUB_ENTER(glSecondaryColor3iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3iv");
    if (real) real(v);
}

void glSecondaryColor3s(GLshort red, GLshort green, GLshort blue) {
    GL_STUB_ENTER(glSecondaryColor3s);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3s");
    if (real) real(red, green, blue);
}

void glSecondaryColor3sv(const GLshort * v) {
    GL_STUB_ENTER(glSecondaryColor3sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3sv");
    if (real) real(v);
}

void glSecondaryColor3ub(GLubyte red, GLubyte green, GLubyte blue) {
    GL_STUB_ENTER(glSecondaryColor3ub);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLubyte, GLubyte, GLubyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3ub");
    if (real) real(red, green, blue);
}

void glSecondaryColor3ubv(const GLubyte * v) {
    GL_STUB_ENTER(glSecondaryColor3ubv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3ubv");
    if (real) real(v);
}

void glSecondaryColor3ui(GLuint red, GLuint green, GLuint blue) {
    GL_STUB_ENTER(glSecondaryColor3ui);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3ui");
    if (real) real(red, green, blue);
}

void glSecondaryColor3uiv(const GLuint * v) {
    GL_STUB_ENTER(glSecondaryColor3uiv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3uiv");
    if (real) real(v);
}

void glSecondaryColor3us(GLushort red, GLushort green, GLushort blue) {
    GL_STUB_ENTER(glSecondaryColor3us);
    GL_STUB_PARAM(red);
    GL_STUB_PARAM(green);
    GL_STUB_PARAM(blue);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLushort, GLushort, GLushort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3us");
    if (real) real(red, green, blue);
}

void glSecondaryColor3usv(const GLushort * v) {
    GL_STUB_ENTER(glSecondaryColor3usv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLushort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColor3usv");
    if (real) real(v);
}

void glSecondaryColorPointer(GLint size, GLenum type, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glSecondaryColorPointer);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSecondaryColorPointer");
    if (real) real(size, type, stride, pointer);
}

void glSelectBuffer(GLsizei size, GLuint * buffer) {
    GL_STUB_ENTER(glSelectBuffer);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM_PTR(buffer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsizei, GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glSelectBuffer");
    if (real) real(size, buffer);
}

void glShadeModel(GLenum mode) {
    GL_STUB_ENTER(glShadeModel);
    GL_STUB_PARAM(mode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glShadeModel");
    if (real) real(mode);
}

void glShaderSource(GLuint shader, GLsizei count, const GLchar ** string, const GLint * length) {
    GL_STUB_ENTER(glShaderSource);
    GL_STUB_PARAM(shader);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(string, 0);
    GL_STUB_PARAM_PTR(length, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei, const GLchar**, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glShaderSource");
    if (real) real(shader, count, string, length);
}

void glStencilFunc(GLenum func, GLint ref, GLuint mask) {
    GL_STUB_ENTER(glStencilFunc);
    GL_STUB_PARAM(func);
    GL_STUB_PARAM(ref);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glStencilFunc");
    if (real) real(func, ref, mask);
}

void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask) {
    GL_STUB_ENTER(glStencilFuncSeparate);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(func);
    GL_STUB_PARAM(ref);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glStencilFuncSeparate");
    if (real) real(face, func, ref, mask);
}

void glStencilMask(GLuint mask) {
    GL_STUB_ENTER(glStencilMask);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glStencilMask");
    if (real) real(mask);
}

void glStencilMaskSeparate(GLenum face, GLuint mask) {
    GL_STUB_ENTER(glStencilMaskSeparate);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(mask);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glStencilMaskSeparate");
    if (real) real(face, mask);
}

void glStencilOp(GLenum fail, GLenum zfail, GLenum zpass) {
    GL_STUB_ENTER(glStencilOp);
    GL_STUB_PARAM(fail);
    GL_STUB_PARAM(zfail);
    GL_STUB_PARAM(zpass);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glStencilOp");
    if (real) real(fail, zfail, zpass);
}

void glStencilOpSeparate(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass) {
    GL_STUB_ENTER(glStencilOpSeparate);
    GL_STUB_PARAM(face);
    GL_STUB_PARAM(sfail);
    GL_STUB_PARAM(dpfail);
    GL_STUB_PARAM(dppass);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLenum, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glStencilOpSeparate");
    if (real) real(face, sfail, dpfail, dppass);
}

void glTexBuffer(GLenum target, GLenum internalformat, GLuint buffer) {
    GL_STUB_ENTER(glTexBuffer);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(buffer);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexBuffer");
    if (real) real(target, internalformat, buffer);
}

void glTexCoord1d(GLdouble s) {
    GL_STUB_ENTER(glTexCoord1d);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord1d");
    if (real) real(s);
}

void glTexCoord1dv(const GLdouble * v) {
    GL_STUB_ENTER(glTexCoord1dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord1dv");
    if (real) real(v);
}

void glTexCoord1f(GLfloat s) {
    GL_STUB_ENTER(glTexCoord1f);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord1f");
    if (real) real(s);
}

void glTexCoord1fv(const GLfloat * v) {
    GL_STUB_ENTER(glTexCoord1fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord1fv");
    if (real) real(v);
}

void glTexCoord1i(GLint s) {
    GL_STUB_ENTER(glTexCoord1i);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord1i");
    if (real) real(s);
}

void glTexCoord1iv(const GLint * v) {
    GL_STUB_ENTER(glTexCoord1iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord1iv");
    if (real) real(v);
}

void glTexCoord1s(GLshort s) {
    GL_STUB_ENTER(glTexCoord1s);
    GL_STUB_PARAM(s);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord1s");
    if (real) real(s);
}

void glTexCoord1sv(const GLshort * v) {
    GL_STUB_ENTER(glTexCoord1sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord1sv");
    if (real) real(v);
}

void glTexCoord2d(GLdouble s, GLdouble t) {
    GL_STUB_ENTER(glTexCoord2d);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord2d");
    if (real) real(s, t);
}

void glTexCoord2dv(const GLdouble * v) {
    GL_STUB_ENTER(glTexCoord2dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord2dv");
    if (real) real(v);
}

void glTexCoord2f(GLfloat s, GLfloat t) {
    GL_STUB_ENTER(glTexCoord2f);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord2f");
    if (real) real(s, t);
}

void glTexCoord2fv(const GLfloat * v) {
    GL_STUB_ENTER(glTexCoord2fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord2fv");
    if (real) real(v);
}

void glTexCoord2i(GLint s, GLint t) {
    GL_STUB_ENTER(glTexCoord2i);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord2i");
    if (real) real(s, t);
}

void glTexCoord2iv(const GLint * v) {
    GL_STUB_ENTER(glTexCoord2iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord2iv");
    if (real) real(v);
}

void glTexCoord2s(GLshort s, GLshort t) {
    GL_STUB_ENTER(glTexCoord2s);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord2s");
    if (real) real(s, t);
}

void glTexCoord2sv(const GLshort * v) {
    GL_STUB_ENTER(glTexCoord2sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord2sv");
    if (real) real(v);
}

void glTexCoord3d(GLdouble s, GLdouble t, GLdouble r) {
    GL_STUB_ENTER(glTexCoord3d);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord3d");
    if (real) real(s, t, r);
}

void glTexCoord3dv(const GLdouble * v) {
    GL_STUB_ENTER(glTexCoord3dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord3dv");
    if (real) real(v);
}

void glTexCoord3f(GLfloat s, GLfloat t, GLfloat r) {
    GL_STUB_ENTER(glTexCoord3f);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord3f");
    if (real) real(s, t, r);
}

void glTexCoord3fv(const GLfloat * v) {
    GL_STUB_ENTER(glTexCoord3fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord3fv");
    if (real) real(v);
}

void glTexCoord3i(GLint s, GLint t, GLint r) {
    GL_STUB_ENTER(glTexCoord3i);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord3i");
    if (real) real(s, t, r);
}

void glTexCoord3iv(const GLint * v) {
    GL_STUB_ENTER(glTexCoord3iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord3iv");
    if (real) real(v);
}

void glTexCoord3s(GLshort s, GLshort t, GLshort r) {
    GL_STUB_ENTER(glTexCoord3s);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord3s");
    if (real) real(s, t, r);
}

void glTexCoord3sv(const GLshort * v) {
    GL_STUB_ENTER(glTexCoord3sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord3sv");
    if (real) real(v);
}

void glTexCoord4d(GLdouble s, GLdouble t, GLdouble r, GLdouble q) {
    GL_STUB_ENTER(glTexCoord4d);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(q);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord4d");
    if (real) real(s, t, r, q);
}

void glTexCoord4dv(const GLdouble * v) {
    GL_STUB_ENTER(glTexCoord4dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord4dv");
    if (real) real(v);
}

void glTexCoord4f(GLfloat s, GLfloat t, GLfloat r, GLfloat q) {
    GL_STUB_ENTER(glTexCoord4f);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(q);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord4f");
    if (real) real(s, t, r, q);
}

void glTexCoord4fv(const GLfloat * v) {
    GL_STUB_ENTER(glTexCoord4fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord4fv");
    if (real) real(v);
}

void glTexCoord4i(GLint s, GLint t, GLint r, GLint q) {
    GL_STUB_ENTER(glTexCoord4i);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(q);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord4i");
    if (real) real(s, t, r, q);
}

void glTexCoord4iv(const GLint * v) {
    GL_STUB_ENTER(glTexCoord4iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord4iv");
    if (real) real(v);
}

void glTexCoord4s(GLshort s, GLshort t, GLshort r, GLshort q) {
    GL_STUB_ENTER(glTexCoord4s);
    GL_STUB_PARAM(s);
    GL_STUB_PARAM(t);
    GL_STUB_PARAM(r);
    GL_STUB_PARAM(q);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord4s");
    if (real) real(s, t, r, q);
}

void glTexCoord4sv(const GLshort * v) {
    GL_STUB_ENTER(glTexCoord4sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoord4sv");
    if (real) real(v);
}

void glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glTexCoordPointer);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexCoordPointer");
    if (real) real(size, type, stride, pointer);
}

void glTexEnvf(GLenum target, GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glTexEnvf);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexEnvf");
    if (real) real(target, pname, param);
}

void glTexEnvfv(GLenum target, GLenum pname, const GLfloat * params) {
    GL_STUB_ENTER(glTexEnvfv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexEnvfv");
    if (real) real(target, pname, params);
}

void glTexEnvi(GLenum target, GLenum pname, GLint param) {
    GL_STUB_ENTER(glTexEnvi);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexEnvi");
    if (real) real(target, pname, param);
}

void glTexEnviv(GLenum target, GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glTexEnviv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexEnviv");
    if (real) real(target, pname, params);
}

void glTexGend(GLenum coord, GLenum pname, GLdouble param) {
    GL_STUB_ENTER(glTexGend);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexGend");
    if (real) real(coord, pname, param);
}

void glTexGendv(GLenum coord, GLenum pname, const GLdouble * params) {
    GL_STUB_ENTER(glTexGendv);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexGendv");
    if (real) real(coord, pname, params);
}

void glTexGenf(GLenum coord, GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glTexGenf);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexGenf");
    if (real) real(coord, pname, param);
}

void glTexGenfv(GLenum coord, GLenum pname, const GLfloat * params) {
    GL_STUB_ENTER(glTexGenfv);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexGenfv");
    if (real) real(coord, pname, params);
}

void glTexGeni(GLenum coord, GLenum pname, GLint param) {
    GL_STUB_ENTER(glTexGeni);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexGeni");
    if (real) real(coord, pname, param);
}

void glTexGeniv(GLenum coord, GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glTexGeniv);
    GL_STUB_PARAM(coord);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexGeniv");
    if (real) real(coord, pname, params);
}

void glTexImage1D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLint border, GLenum format, GLenum type, const GLvoid * pixels) {
    GL_STUB_ENTER(glTexImage1D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(border);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLsizei, GLint, GLenum, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexImage1D");
    if (real) real(target, level, internalformat, width, border, format, type, pixels);
}

void glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const GLvoid * pixels) {
    GL_STUB_ENTER(glTexImage2D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(border);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexImage2D");
    if (real) real(target, level, internalformat, width, height, border, format, type, pixels);
}

void glTexImage2DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations) {
    GL_STUB_ENTER(glTexImage2DMultisample);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(samples);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(fixedsamplelocations);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLboolean);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexImage2DMultisample");
    if (real) real(target, samples, internalformat, width, height, fixedsamplelocations);
}

void glTexImage3D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const GLvoid * pixels) {
    GL_STUB_ENTER(glTexImage3D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(depth);
    GL_STUB_PARAM(border);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLsizei, GLsizei, GLsizei, GLint, GLenum, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexImage3D");
    if (real) real(target, level, internalformat, width, height, depth, border, format, type, pixels);
}

void glTexImage3DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations) {
    GL_STUB_ENTER(glTexImage3DMultisample);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(samples);
    GL_STUB_PARAM(internalformat);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(depth);
    GL_STUB_PARAM(fixedsamplelocations);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLsizei, GLboolean);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexImage3DMultisample");
    if (real) real(target, samples, internalformat, width, height, depth, fixedsamplelocations);
}

void glTexParameterIiv(GLenum target, GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glTexParameterIiv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexParameterIiv");
    if (real) real(target, pname, params);
}

void glTexParameterIuiv(GLenum target, GLenum pname, const GLuint * params) {
    GL_STUB_ENTER(glTexParameterIuiv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexParameterIuiv");
    if (real) real(target, pname, params);
}

void glTexParameterf(GLenum target, GLenum pname, GLfloat param) {
    GL_STUB_ENTER(glTexParameterf);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexParameterf");
    if (real) real(target, pname, param);
}

void glTexParameterfv(GLenum target, GLenum pname, const GLfloat * params) {
    GL_STUB_ENTER(glTexParameterfv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 16);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexParameterfv");
    if (real) real(target, pname, params);
}

void glTexParameteri(GLenum target, GLenum pname, GLint param) {
    GL_STUB_ENTER(glTexParameteri);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM(param);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexParameteri");
    if (real) real(target, pname, param);
}

void glTexParameteriv(GLenum target, GLenum pname, const GLint * params) {
    GL_STUB_ENTER(glTexParameteriv);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(pname);
    GL_STUB_PARAM_PTR(params, 16);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLenum, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexParameteriv");
    if (real) real(target, pname, params);
}

void glTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLenum type, const GLvoid * pixels) {
    GL_STUB_ENTER(glTexSubImage1D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLsizei, GLenum, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexSubImage1D");
    if (real) real(target, level, xoffset, width, format, type, pixels);
}

void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid * pixels) {
    GL_STUB_ENTER(glTexSubImage2D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(yoffset);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexSubImage2D");
    if (real) real(target, level, xoffset, yoffset, width, height, format, type, pixels);
}

void glTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const GLvoid * pixels) {
    GL_STUB_ENTER(glTexSubImage3D);
    GL_STUB_PARAM(target);
    GL_STUB_PARAM(level);
    GL_STUB_PARAM(xoffset);
    GL_STUB_PARAM(yoffset);
    GL_STUB_PARAM(zoffset);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    GL_STUB_PARAM(depth);
    GL_STUB_PARAM(format);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM_PTR(pixels, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLenum, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTexSubImage3D");
    if (real) real(target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, pixels);
}

void glTransformFeedbackVaryings(GLuint program, GLsizei count, const GLchar ** varyings, GLenum bufferMode) {
    GL_STUB_ENTER(glTransformFeedbackVaryings);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(varyings, 0);
    GL_STUB_PARAM(bufferMode);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLsizei, const GLchar**, GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTransformFeedbackVaryings");
    if (real) real(program, count, varyings, bufferMode);
}

void glTranslated(GLdouble x, GLdouble y, GLdouble z) {
    GL_STUB_ENTER(glTranslated);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTranslated");
    if (real) real(x, y, z);
}

void glTranslatef(GLfloat x, GLfloat y, GLfloat z) {
    GL_STUB_ENTER(glTranslatef);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glTranslatef");
    if (real) real(x, y, z);
}

void glUniform1f(GLint location, GLfloat v0) {
    GL_STUB_ENTER(glUniform1f);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform1f");
    if (real) real(location, v0);
}

void glUniform1fv(GLint location, GLsizei count, const GLfloat * value) {
    GL_STUB_ENTER(glUniform1fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform1fv");
    if (real) real(location, count, value);
}

void glUniform1i(GLint location, GLint v0) {
    GL_STUB_ENTER(glUniform1i);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform1i");
    if (real) real(location, v0);
}

void glUniform1iv(GLint location, GLsizei count, const GLint * value) {
    GL_STUB_ENTER(glUniform1iv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform1iv");
    if (real) real(location, count, value);
}

void glUniform1ui(GLint location, GLuint v0) {
    GL_STUB_ENTER(glUniform1ui);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform1ui");
    if (real) real(location, v0);
}

void glUniform1uiv(GLint location, GLsizei count, const GLuint * value) {
    GL_STUB_ENTER(glUniform1uiv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform1uiv");
    if (real) real(location, count, value);
}

void glUniform2f(GLint location, GLfloat v0, GLfloat v1) {
    GL_STUB_ENTER(glUniform2f);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform2f");
    if (real) real(location, v0, v1);
}

void glUniform2fv(GLint location, GLsizei count, const GLfloat * value) {
    GL_STUB_ENTER(glUniform2fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform2fv");
    if (real) real(location, count, value);
}

void glUniform2i(GLint location, GLint v0, GLint v1) {
    GL_STUB_ENTER(glUniform2i);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform2i");
    if (real) real(location, v0, v1);
}

void glUniform2iv(GLint location, GLsizei count, const GLint * value) {
    GL_STUB_ENTER(glUniform2iv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform2iv");
    if (real) real(location, count, value);
}

void glUniform2ui(GLint location, GLuint v0, GLuint v1) {
    GL_STUB_ENTER(glUniform2ui);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform2ui");
    if (real) real(location, v0, v1);
}

void glUniform2uiv(GLint location, GLsizei count, const GLuint * value) {
    GL_STUB_ENTER(glUniform2uiv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform2uiv");
    if (real) real(location, count, value);
}

void glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2) {
    GL_STUB_ENTER(glUniform3f);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform3f");
    if (real) real(location, v0, v1, v2);
}

void glUniform3fv(GLint location, GLsizei count, const GLfloat * value) {
    GL_STUB_ENTER(glUniform3fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform3fv");
    if (real) real(location, count, value);
}

void glUniform3i(GLint location, GLint v0, GLint v1, GLint v2) {
    GL_STUB_ENTER(glUniform3i);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform3i");
    if (real) real(location, v0, v1, v2);
}

void glUniform3iv(GLint location, GLsizei count, const GLint * value) {
    GL_STUB_ENTER(glUniform3iv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform3iv");
    if (real) real(location, count, value);
}

void glUniform3ui(GLint location, GLuint v0, GLuint v1, GLuint v2) {
    GL_STUB_ENTER(glUniform3ui);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform3ui");
    if (real) real(location, v0, v1, v2);
}

void glUniform3uiv(GLint location, GLsizei count, const GLuint * value) {
    GL_STUB_ENTER(glUniform3uiv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform3uiv");
    if (real) real(location, count, value);
}

void glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3) {
    GL_STUB_ENTER(glUniform4f);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    GL_STUB_PARAM(v3);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform4f");
    if (real) real(location, v0, v1, v2, v3);
}

void glUniform4fv(GLint location, GLsizei count, const GLfloat * value) {
    GL_STUB_ENTER(glUniform4fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform4fv");
    if (real) real(location, count, value);
}

void glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3) {
    GL_STUB_ENTER(glUniform4i);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    GL_STUB_PARAM(v3);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform4i");
    if (real) real(location, v0, v1, v2, v3);
}

void glUniform4iv(GLint location, GLsizei count, const GLint * value) {
    GL_STUB_ENTER(glUniform4iv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform4iv");
    if (real) real(location, count, value);
}

void glUniform4ui(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3) {
    GL_STUB_ENTER(glUniform4ui);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(v0);
    GL_STUB_PARAM(v1);
    GL_STUB_PARAM(v2);
    GL_STUB_PARAM(v3);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLuint, GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform4ui");
    if (real) real(location, v0, v1, v2, v3);
}

void glUniform4uiv(GLint location, GLsizei count, const GLuint * value) {
    GL_STUB_ENTER(glUniform4uiv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniform4uiv");
    if (real) real(location, count, value);
}

void glUniformBlockBinding(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding) {
    GL_STUB_ENTER(glUniformBlockBinding);
    GL_STUB_PARAM(program);
    GL_STUB_PARAM(uniformBlockIndex);
    GL_STUB_PARAM(uniformBlockBinding);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformBlockBinding");
    if (real) real(program, uniformBlockIndex, uniformBlockBinding);
}

void glUniformMatrix2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix2fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix2fv");
    if (real) real(location, count, transpose, value);
}

void glUniformMatrix2x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix2x3fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix2x3fv");
    if (real) real(location, count, transpose, value);
}

void glUniformMatrix2x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix2x4fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix2x4fv");
    if (real) real(location, count, transpose, value);
}

void glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix3fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix3fv");
    if (real) real(location, count, transpose, value);
}

void glUniformMatrix3x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix3x2fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix3x2fv");
    if (real) real(location, count, transpose, value);
}

void glUniformMatrix3x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix3x4fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix3x4fv");
    if (real) real(location, count, transpose, value);
}

void glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix4fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix4fv");
    if (real) real(location, count, transpose, value);
}

void glUniformMatrix4x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix4x2fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix4x2fv");
    if (real) real(location, count, transpose, value);
}

void glUniformMatrix4x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value) {
    GL_STUB_ENTER(glUniformMatrix4x3fv);
    GL_STUB_PARAM(location);
    GL_STUB_PARAM(count);
    GL_STUB_PARAM(transpose);
    GL_STUB_PARAM_PTR(value, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLsizei, GLboolean, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUniformMatrix4x3fv");
    if (real) real(location, count, transpose, value);
}

GLboolean glUnmapBuffer(GLenum target) {
    GL_STUB_ENTER(glUnmapBuffer);
    GL_STUB_PARAM(target);
    GLboolean _rv; uint32_t _rl = sizeof(_rv);
    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;
    typedef GLboolean (*_fn)(GLenum);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUnmapBuffer");
    return real ? real(target) : (GLboolean)0;
}

void glUseProgram(GLuint program) {
    GL_STUB_ENTER(glUseProgram);
    GL_STUB_PARAM(program);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glUseProgram");
    if (real) real(program);
}

void glValidateProgram(GLuint program) {
    GL_STUB_ENTER(glValidateProgram);
    GL_STUB_PARAM(program);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glValidateProgram");
    if (real) real(program);
}

void glVertex2d(GLdouble x, GLdouble y) {
    GL_STUB_ENTER(glVertex2d);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex2d");
    if (real) real(x, y);
}

void glVertex2dv(const GLdouble * v) {
    GL_STUB_ENTER(glVertex2dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex2dv");
    if (real) real(v);
}

void glVertex2f(GLfloat x, GLfloat y) {
    GL_STUB_ENTER(glVertex2f);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex2f");
    if (real) real(x, y);
}

void glVertex2fv(const GLfloat * v) {
    GL_STUB_ENTER(glVertex2fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex2fv");
    if (real) real(v);
}

void glVertex2i(GLint x, GLint y) {
    GL_STUB_ENTER(glVertex2i);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex2i");
    if (real) real(x, y);
}

void glVertex2iv(const GLint * v) {
    GL_STUB_ENTER(glVertex2iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex2iv");
    if (real) real(v);
}

void glVertex2s(GLshort x, GLshort y) {
    GL_STUB_ENTER(glVertex2s);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex2s");
    if (real) real(x, y);
}

void glVertex2sv(const GLshort * v) {
    GL_STUB_ENTER(glVertex2sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex2sv");
    if (real) real(v);
}

void glVertex3d(GLdouble x, GLdouble y, GLdouble z) {
    GL_STUB_ENTER(glVertex3d);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex3d");
    if (real) real(x, y, z);
}

void glVertex3dv(const GLdouble * v) {
    GL_STUB_ENTER(glVertex3dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex3dv");
    if (real) real(v);
}

void glVertex3f(GLfloat x, GLfloat y, GLfloat z) {
    GL_STUB_ENTER(glVertex3f);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex3f");
    if (real) real(x, y, z);
}

void glVertex3fv(const GLfloat * v) {
    GL_STUB_ENTER(glVertex3fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex3fv");
    if (real) real(v);
}

void glVertex3i(GLint x, GLint y, GLint z) {
    GL_STUB_ENTER(glVertex3i);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex3i");
    if (real) real(x, y, z);
}

void glVertex3iv(const GLint * v) {
    GL_STUB_ENTER(glVertex3iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex3iv");
    if (real) real(v);
}

void glVertex3s(GLshort x, GLshort y, GLshort z) {
    GL_STUB_ENTER(glVertex3s);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex3s");
    if (real) real(x, y, z);
}

void glVertex3sv(const GLshort * v) {
    GL_STUB_ENTER(glVertex3sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex3sv");
    if (real) real(v);
}

void glVertex4d(GLdouble x, GLdouble y, GLdouble z, GLdouble w) {
    GL_STUB_ENTER(glVertex4d);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex4d");
    if (real) real(x, y, z, w);
}

void glVertex4dv(const GLdouble * v) {
    GL_STUB_ENTER(glVertex4dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex4dv");
    if (real) real(v);
}

void glVertex4f(GLfloat x, GLfloat y, GLfloat z, GLfloat w) {
    GL_STUB_ENTER(glVertex4f);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex4f");
    if (real) real(x, y, z, w);
}

void glVertex4fv(const GLfloat * v) {
    GL_STUB_ENTER(glVertex4fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex4fv");
    if (real) real(v);
}

void glVertex4i(GLint x, GLint y, GLint z, GLint w) {
    GL_STUB_ENTER(glVertex4i);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex4i");
    if (real) real(x, y, z, w);
}

void glVertex4iv(const GLint * v) {
    GL_STUB_ENTER(glVertex4iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex4iv");
    if (real) real(v);
}

void glVertex4s(GLshort x, GLshort y, GLshort z, GLshort w) {
    GL_STUB_ENTER(glVertex4s);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex4s");
    if (real) real(x, y, z, w);
}

void glVertex4sv(const GLshort * v) {
    GL_STUB_ENTER(glVertex4sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertex4sv");
    if (real) real(v);
}

void glVertexAttrib1d(GLuint index, GLdouble x) {
    GL_STUB_ENTER(glVertexAttrib1d);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib1d");
    if (real) real(index, x);
}

void glVertexAttrib1dv(GLuint index, const GLdouble * v) {
    GL_STUB_ENTER(glVertexAttrib1dv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib1dv");
    if (real) real(index, v);
}

void glVertexAttrib1f(GLuint index, GLfloat x) {
    GL_STUB_ENTER(glVertexAttrib1f);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib1f");
    if (real) real(index, x);
}

void glVertexAttrib1fv(GLuint index, const GLfloat * v) {
    GL_STUB_ENTER(glVertexAttrib1fv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib1fv");
    if (real) real(index, v);
}

void glVertexAttrib1s(GLuint index, GLshort x) {
    GL_STUB_ENTER(glVertexAttrib1s);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib1s");
    if (real) real(index, x);
}

void glVertexAttrib1sv(GLuint index, const GLshort * v) {
    GL_STUB_ENTER(glVertexAttrib1sv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib1sv");
    if (real) real(index, v);
}

void glVertexAttrib2d(GLuint index, GLdouble x, GLdouble y) {
    GL_STUB_ENTER(glVertexAttrib2d);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib2d");
    if (real) real(index, x, y);
}

void glVertexAttrib2dv(GLuint index, const GLdouble * v) {
    GL_STUB_ENTER(glVertexAttrib2dv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib2dv");
    if (real) real(index, v);
}

void glVertexAttrib2f(GLuint index, GLfloat x, GLfloat y) {
    GL_STUB_ENTER(glVertexAttrib2f);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib2f");
    if (real) real(index, x, y);
}

void glVertexAttrib2fv(GLuint index, const GLfloat * v) {
    GL_STUB_ENTER(glVertexAttrib2fv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib2fv");
    if (real) real(index, v);
}

void glVertexAttrib2s(GLuint index, GLshort x, GLshort y) {
    GL_STUB_ENTER(glVertexAttrib2s);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib2s");
    if (real) real(index, x, y);
}

void glVertexAttrib2sv(GLuint index, const GLshort * v) {
    GL_STUB_ENTER(glVertexAttrib2sv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib2sv");
    if (real) real(index, v);
}

void glVertexAttrib3d(GLuint index, GLdouble x, GLdouble y, GLdouble z) {
    GL_STUB_ENTER(glVertexAttrib3d);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib3d");
    if (real) real(index, x, y, z);
}

void glVertexAttrib3dv(GLuint index, const GLdouble * v) {
    GL_STUB_ENTER(glVertexAttrib3dv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib3dv");
    if (real) real(index, v);
}

void glVertexAttrib3f(GLuint index, GLfloat x, GLfloat y, GLfloat z) {
    GL_STUB_ENTER(glVertexAttrib3f);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib3f");
    if (real) real(index, x, y, z);
}

void glVertexAttrib3fv(GLuint index, const GLfloat * v) {
    GL_STUB_ENTER(glVertexAttrib3fv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib3fv");
    if (real) real(index, v);
}

void glVertexAttrib3s(GLuint index, GLshort x, GLshort y, GLshort z) {
    GL_STUB_ENTER(glVertexAttrib3s);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib3s");
    if (real) real(index, x, y, z);
}

void glVertexAttrib3sv(GLuint index, const GLshort * v) {
    GL_STUB_ENTER(glVertexAttrib3sv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib3sv");
    if (real) real(index, v);
}

void glVertexAttrib4Nbv(GLuint index, const GLbyte * v) {
    GL_STUB_ENTER(glVertexAttrib4Nbv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLbyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4Nbv");
    if (real) real(index, v);
}

void glVertexAttrib4Niv(GLuint index, const GLint * v) {
    GL_STUB_ENTER(glVertexAttrib4Niv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4Niv");
    if (real) real(index, v);
}

void glVertexAttrib4Nsv(GLuint index, const GLshort * v) {
    GL_STUB_ENTER(glVertexAttrib4Nsv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4Nsv");
    if (real) real(index, v);
}

void glVertexAttrib4Nub(GLuint index, GLubyte x, GLubyte y, GLubyte z, GLubyte w) {
    GL_STUB_ENTER(glVertexAttrib4Nub);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLubyte, GLubyte, GLubyte, GLubyte);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4Nub");
    if (real) real(index, x, y, z, w);
}

void glVertexAttrib4Nubv(GLuint index, const GLubyte * v) {
    GL_STUB_ENTER(glVertexAttrib4Nubv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4Nubv");
    if (real) real(index, v);
}

void glVertexAttrib4Nuiv(GLuint index, const GLuint * v) {
    GL_STUB_ENTER(glVertexAttrib4Nuiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4Nuiv");
    if (real) real(index, v);
}

void glVertexAttrib4Nusv(GLuint index, const GLushort * v) {
    GL_STUB_ENTER(glVertexAttrib4Nusv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLushort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4Nusv");
    if (real) real(index, v);
}

void glVertexAttrib4bv(GLuint index, const GLbyte * v) {
    GL_STUB_ENTER(glVertexAttrib4bv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLbyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4bv");
    if (real) real(index, v);
}

void glVertexAttrib4d(GLuint index, GLdouble x, GLdouble y, GLdouble z, GLdouble w) {
    GL_STUB_ENTER(glVertexAttrib4d);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLdouble, GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4d");
    if (real) real(index, x, y, z, w);
}

void glVertexAttrib4dv(GLuint index, const GLdouble * v) {
    GL_STUB_ENTER(glVertexAttrib4dv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4dv");
    if (real) real(index, v);
}

void glVertexAttrib4f(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w) {
    GL_STUB_ENTER(glVertexAttrib4f);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLfloat, GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4f");
    if (real) real(index, x, y, z, w);
}

void glVertexAttrib4fv(GLuint index, const GLfloat * v) {
    GL_STUB_ENTER(glVertexAttrib4fv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4fv");
    if (real) real(index, v);
}

void glVertexAttrib4iv(GLuint index, const GLint * v) {
    GL_STUB_ENTER(glVertexAttrib4iv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4iv");
    if (real) real(index, v);
}

void glVertexAttrib4s(GLuint index, GLshort x, GLshort y, GLshort z, GLshort w) {
    GL_STUB_ENTER(glVertexAttrib4s);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLshort, GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4s");
    if (real) real(index, x, y, z, w);
}

void glVertexAttrib4sv(GLuint index, const GLshort * v) {
    GL_STUB_ENTER(glVertexAttrib4sv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4sv");
    if (real) real(index, v);
}

void glVertexAttrib4ubv(GLuint index, const GLubyte * v) {
    GL_STUB_ENTER(glVertexAttrib4ubv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4ubv");
    if (real) real(index, v);
}

void glVertexAttrib4uiv(GLuint index, const GLuint * v) {
    GL_STUB_ENTER(glVertexAttrib4uiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4uiv");
    if (real) real(index, v);
}

void glVertexAttrib4usv(GLuint index, const GLushort * v) {
    GL_STUB_ENTER(glVertexAttrib4usv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLushort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttrib4usv");
    if (real) real(index, v);
}

void glVertexAttribI1i(GLuint index, GLint x) {
    GL_STUB_ENTER(glVertexAttribI1i);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI1i");
    if (real) real(index, x);
}

void glVertexAttribI1iv(GLuint index, const GLint * v) {
    GL_STUB_ENTER(glVertexAttribI1iv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI1iv");
    if (real) real(index, v);
}

void glVertexAttribI1ui(GLuint index, GLuint x) {
    GL_STUB_ENTER(glVertexAttribI1ui);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI1ui");
    if (real) real(index, x);
}

void glVertexAttribI1uiv(GLuint index, const GLuint * v) {
    GL_STUB_ENTER(glVertexAttribI1uiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI1uiv");
    if (real) real(index, v);
}

void glVertexAttribI2i(GLuint index, GLint x, GLint y) {
    GL_STUB_ENTER(glVertexAttribI2i);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI2i");
    if (real) real(index, x, y);
}

void glVertexAttribI2iv(GLuint index, const GLint * v) {
    GL_STUB_ENTER(glVertexAttribI2iv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI2iv");
    if (real) real(index, v);
}

void glVertexAttribI2ui(GLuint index, GLuint x, GLuint y) {
    GL_STUB_ENTER(glVertexAttribI2ui);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI2ui");
    if (real) real(index, x, y);
}

void glVertexAttribI2uiv(GLuint index, const GLuint * v) {
    GL_STUB_ENTER(glVertexAttribI2uiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI2uiv");
    if (real) real(index, v);
}

void glVertexAttribI3i(GLuint index, GLint x, GLint y, GLint z) {
    GL_STUB_ENTER(glVertexAttribI3i);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI3i");
    if (real) real(index, x, y, z);
}

void glVertexAttribI3iv(GLuint index, const GLint * v) {
    GL_STUB_ENTER(glVertexAttribI3iv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI3iv");
    if (real) real(index, v);
}

void glVertexAttribI3ui(GLuint index, GLuint x, GLuint y, GLuint z) {
    GL_STUB_ENTER(glVertexAttribI3ui);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI3ui");
    if (real) real(index, x, y, z);
}

void glVertexAttribI3uiv(GLuint index, const GLuint * v) {
    GL_STUB_ENTER(glVertexAttribI3uiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI3uiv");
    if (real) real(index, v);
}

void glVertexAttribI4bv(GLuint index, const GLbyte * v) {
    GL_STUB_ENTER(glVertexAttribI4bv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLbyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI4bv");
    if (real) real(index, v);
}

void glVertexAttribI4i(GLuint index, GLint x, GLint y, GLint z, GLint w) {
    GL_STUB_ENTER(glVertexAttribI4i);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint, GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI4i");
    if (real) real(index, x, y, z, w);
}

void glVertexAttribI4iv(GLuint index, const GLint * v) {
    GL_STUB_ENTER(glVertexAttribI4iv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI4iv");
    if (real) real(index, v);
}

void glVertexAttribI4sv(GLuint index, const GLshort * v) {
    GL_STUB_ENTER(glVertexAttribI4sv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI4sv");
    if (real) real(index, v);
}

void glVertexAttribI4ubv(GLuint index, const GLubyte * v) {
    GL_STUB_ENTER(glVertexAttribI4ubv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLubyte*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI4ubv");
    if (real) real(index, v);
}

void glVertexAttribI4ui(GLuint index, GLuint x, GLuint y, GLuint z, GLuint w) {
    GL_STUB_ENTER(glVertexAttribI4ui);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    GL_STUB_PARAM(w);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLuint, GLuint, GLuint, GLuint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI4ui");
    if (real) real(index, x, y, z, w);
}

void glVertexAttribI4uiv(GLuint index, const GLuint * v) {
    GL_STUB_ENTER(glVertexAttribI4uiv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLuint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI4uiv");
    if (real) real(index, v);
}

void glVertexAttribI4usv(GLuint index, const GLushort * v) {
    GL_STUB_ENTER(glVertexAttribI4usv);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, const GLushort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribI4usv");
    if (real) real(index, v);
}

void glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glVertexAttribIPointer);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint, GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribIPointer");
    if (real) real(index, size, type, stride, pointer);
}

void glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glVertexAttribPointer);
    GL_STUB_PARAM(index);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(normalized);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLuint, GLint, GLenum, GLboolean, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexAttribPointer");
    if (real) real(index, size, type, normalized, stride, pointer);
}

void glVertexPointer(GLint size, GLenum type, GLsizei stride, const GLvoid * pointer) {
    GL_STUB_ENTER(glVertexPointer);
    GL_STUB_PARAM(size);
    GL_STUB_PARAM(type);
    GL_STUB_PARAM(stride);
    GL_STUB_PARAM_PTR(pointer, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLenum, GLsizei, const GLvoid*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glVertexPointer");
    if (real) real(size, type, stride, pointer);
}

void glViewport(GLint x, GLint y, GLsizei width, GLsizei height) {
    extern void vfl_present_set_viewport(int, int, int, int);
    vfl_present_set_viewport(x, y, width, height);
    GL_STUB_ENTER(glViewport);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(width);
    GL_STUB_PARAM(height);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLsizei, GLsizei);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glViewport");
    if (real) real(x, y, width, height);
}

void glWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout) {
    GL_STUB_ENTER(glWaitSync);
    GL_STUB_PARAM(sync);
    GL_STUB_PARAM(flags);
    GL_STUB_PARAM(timeout);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLsync, GLbitfield, GLuint64);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWaitSync");
    if (real) real(sync, flags, timeout);
}

void glWindowPos2d(GLdouble x, GLdouble y) {
    GL_STUB_ENTER(glWindowPos2d);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos2d");
    if (real) real(x, y);
}

void glWindowPos2dv(const GLdouble * v) {
    GL_STUB_ENTER(glWindowPos2dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos2dv");
    if (real) real(v);
}

void glWindowPos2f(GLfloat x, GLfloat y) {
    GL_STUB_ENTER(glWindowPos2f);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos2f");
    if (real) real(x, y);
}

void glWindowPos2fv(const GLfloat * v) {
    GL_STUB_ENTER(glWindowPos2fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos2fv");
    if (real) real(v);
}

void glWindowPos2i(GLint x, GLint y) {
    GL_STUB_ENTER(glWindowPos2i);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos2i");
    if (real) real(x, y);
}

void glWindowPos2iv(const GLint * v) {
    GL_STUB_ENTER(glWindowPos2iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos2iv");
    if (real) real(v);
}

void glWindowPos2s(GLshort x, GLshort y) {
    GL_STUB_ENTER(glWindowPos2s);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos2s");
    if (real) real(x, y);
}

void glWindowPos2sv(const GLshort * v) {
    GL_STUB_ENTER(glWindowPos2sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos2sv");
    if (real) real(v);
}

void glWindowPos3d(GLdouble x, GLdouble y, GLdouble z) {
    GL_STUB_ENTER(glWindowPos3d);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLdouble, GLdouble, GLdouble);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos3d");
    if (real) real(x, y, z);
}

void glWindowPos3dv(const GLdouble * v) {
    GL_STUB_ENTER(glWindowPos3dv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLdouble*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos3dv");
    if (real) real(v);
}

void glWindowPos3f(GLfloat x, GLfloat y, GLfloat z) {
    GL_STUB_ENTER(glWindowPos3f);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLfloat, GLfloat, GLfloat);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos3f");
    if (real) real(x, y, z);
}

void glWindowPos3fv(const GLfloat * v) {
    GL_STUB_ENTER(glWindowPos3fv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLfloat*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos3fv");
    if (real) real(v);
}

void glWindowPos3i(GLint x, GLint y, GLint z) {
    GL_STUB_ENTER(glWindowPos3i);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLint, GLint, GLint);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos3i");
    if (real) real(x, y, z);
}

void glWindowPos3iv(const GLint * v) {
    GL_STUB_ENTER(glWindowPos3iv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLint*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos3iv");
    if (real) real(v);
}

void glWindowPos3s(GLshort x, GLshort y, GLshort z) {
    GL_STUB_ENTER(glWindowPos3s);
    GL_STUB_PARAM(x);
    GL_STUB_PARAM(y);
    GL_STUB_PARAM(z);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(GLshort, GLshort, GLshort);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos3s");
    if (real) real(x, y, z);
}

void glWindowPos3sv(const GLshort * v) {
    GL_STUB_ENTER(glWindowPos3sv);
    GL_STUB_PARAM_PTR(v, 0);
    if (GL_STUB_RPC() == 0) return;
    typedef void (*_fn)(const GLshort*);
    static _fn real = NULL;
    if (!real) real = (_fn)dlsym(RTLD_NEXT, "glWindowPos3sv");
    if (real) real(v);
}

