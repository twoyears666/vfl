/* Auto-generated host GL dispatch - DO NOT EDIT */
#include "VFLGLDispatch.h"

/* glAccum */
static void (*fn_glAccum)(GLenum, GLfloat);
static void disp_glAccum(VFLStubReader *rd) {
    if (!fn_glAccum) fn_glAccum = (void(*)(GLenum, GLfloat))VFLGLLookup("glAccum");
    GLenum op;
    VFL_READ_SCALAR(rd, &op, sizeof(op));
    GLfloat value;
    VFL_READ_SCALAR(rd, &value, sizeof(value));
    if (fn_glAccum) fn_glAccum(op, value);
}

/* glActiveTexture */
static void (*fn_glActiveTexture)(GLenum);
static void disp_glActiveTexture(VFLStubReader *rd) {
    if (!fn_glActiveTexture) fn_glActiveTexture = (void(*)(GLenum))VFLGLLookup("glActiveTexture");
    GLenum texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    if (fn_glActiveTexture) fn_glActiveTexture(texture);
}

/* glAlphaFunc */
static void (*fn_glAlphaFunc)(GLenum, GLfloat);
static void disp_glAlphaFunc(VFLStubReader *rd) {
    if (!fn_glAlphaFunc) fn_glAlphaFunc = (void(*)(GLenum, GLfloat))VFLGLLookup("glAlphaFunc");
    GLenum func;
    VFL_READ_SCALAR(rd, &func, sizeof(func));
    GLfloat ref;
    VFL_READ_SCALAR(rd, &ref, sizeof(ref));
    if (fn_glAlphaFunc) fn_glAlphaFunc(func, ref);
}

/* glAreTexturesResident */
static GLboolean (*fn_glAreTexturesResident)(GLsizei, GLuint*, GLboolean*);
static void disp_glAreTexturesResident(VFLStubReader *rd) {
    if (!fn_glAreTexturesResident) fn_glAreTexturesResident = (GLboolean(*)(GLsizei, GLuint*, GLboolean*))VFLGLLookup("glAreTexturesResident");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *textures = NULL;
    VFL_READ_PTR(rd, (void**)&textures);
    GLboolean *residences = NULL;
    VFL_READ_PTR(rd, (void**)&residences);
    if (fn_glAreTexturesResident) { GLboolean _r = fn_glAreTexturesResident(n, textures, residences); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glArrayElement */
static void (*fn_glArrayElement)(GLint);
static void disp_glArrayElement(VFLStubReader *rd) {
    if (!fn_glArrayElement) fn_glArrayElement = (void(*)(GLint))VFLGLLookup("glArrayElement");
    GLint i;
    VFL_READ_SCALAR(rd, &i, sizeof(i));
    if (fn_glArrayElement) fn_glArrayElement(i);
}

/* glAttachShader */
static void (*fn_glAttachShader)(GLuint, GLuint);
static void disp_glAttachShader(VFLStubReader *rd) {
    if (!fn_glAttachShader) fn_glAttachShader = (void(*)(GLuint, GLuint))VFLGLLookup("glAttachShader");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    if (fn_glAttachShader) fn_glAttachShader(program, shader);
}

/* glBegin */
static void (*fn_glBegin)(GLenum);
static void disp_glBegin(VFLStubReader *rd) {
    if (!fn_glBegin) fn_glBegin = (void(*)(GLenum))VFLGLLookup("glBegin");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glBegin) fn_glBegin(mode);
}

/* glBeginConditionalRender */
static void (*fn_glBeginConditionalRender)(GLuint, GLenum);
static void disp_glBeginConditionalRender(VFLStubReader *rd) {
    if (!fn_glBeginConditionalRender) fn_glBeginConditionalRender = (void(*)(GLuint, GLenum))VFLGLLookup("glBeginConditionalRender");
    GLuint id;
    VFL_READ_SCALAR(rd, &id, sizeof(id));
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glBeginConditionalRender) fn_glBeginConditionalRender(id, mode);
}

/* glBeginQuery */
static void (*fn_glBeginQuery)(GLenum, GLuint);
static void disp_glBeginQuery(VFLStubReader *rd) {
    if (!fn_glBeginQuery) fn_glBeginQuery = (void(*)(GLenum, GLuint))VFLGLLookup("glBeginQuery");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint id;
    VFL_READ_SCALAR(rd, &id, sizeof(id));
    if (fn_glBeginQuery) fn_glBeginQuery(target, id);
}

/* glBeginTransformFeedback */
static void (*fn_glBeginTransformFeedback)(GLenum);
static void disp_glBeginTransformFeedback(VFLStubReader *rd) {
    if (!fn_glBeginTransformFeedback) fn_glBeginTransformFeedback = (void(*)(GLenum))VFLGLLookup("glBeginTransformFeedback");
    GLenum primitiveMode;
    VFL_READ_SCALAR(rd, &primitiveMode, sizeof(primitiveMode));
    if (fn_glBeginTransformFeedback) fn_glBeginTransformFeedback(primitiveMode);
}

/* glBindAttribLocation */
static void (*fn_glBindAttribLocation)(GLuint, GLuint, GLchar*);
static void disp_glBindAttribLocation(VFLStubReader *rd) {
    if (!fn_glBindAttribLocation) fn_glBindAttribLocation = (void(*)(GLuint, GLuint, GLchar*))VFLGLLookup("glBindAttribLocation");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLchar *name = NULL;
    VFL_READ_PTR(rd, (void**)&name);
    if (fn_glBindAttribLocation) fn_glBindAttribLocation(program, index, name);
}

/* glBindBuffer */
static void (*fn_glBindBuffer)(GLenum, GLuint);
static void disp_glBindBuffer(VFLStubReader *rd) {
    if (!fn_glBindBuffer) fn_glBindBuffer = (void(*)(GLenum, GLuint))VFLGLLookup("glBindBuffer");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    if (fn_glBindBuffer) fn_glBindBuffer(target, buffer);
}

/* glBindBufferBase */
static void (*fn_glBindBufferBase)(GLenum, GLuint, GLuint);
static void disp_glBindBufferBase(VFLStubReader *rd) {
    if (!fn_glBindBufferBase) fn_glBindBufferBase = (void(*)(GLenum, GLuint, GLuint))VFLGLLookup("glBindBufferBase");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    if (fn_glBindBufferBase) fn_glBindBufferBase(target, index, buffer);
}

/* glBindBufferRange */
static void (*fn_glBindBufferRange)(GLenum, GLuint, GLuint, GLintptr, GLsizeiptr);
static void disp_glBindBufferRange(VFLStubReader *rd) {
    if (!fn_glBindBufferRange) fn_glBindBufferRange = (void(*)(GLenum, GLuint, GLuint, GLintptr, GLsizeiptr))VFLGLLookup("glBindBufferRange");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    GLintptr offset;
    VFL_READ_SCALAR(rd, &offset, sizeof(offset));
    GLsizeiptr size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    if (fn_glBindBufferRange) fn_glBindBufferRange(target, index, buffer, offset, size);
}

/* glBindFragDataLocation */
static void (*fn_glBindFragDataLocation)(GLuint, GLuint, GLchar*);
static void disp_glBindFragDataLocation(VFLStubReader *rd) {
    if (!fn_glBindFragDataLocation) fn_glBindFragDataLocation = (void(*)(GLuint, GLuint, GLchar*))VFLGLLookup("glBindFragDataLocation");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint color;
    VFL_READ_SCALAR(rd, &color, sizeof(color));
    GLchar *name = NULL;
    VFL_READ_PTR(rd, (void**)&name);
    if (fn_glBindFragDataLocation) fn_glBindFragDataLocation(program, color, name);
}

/* glBindFramebuffer */
static void (*fn_glBindFramebuffer)(GLenum, GLuint);
static void disp_glBindFramebuffer(VFLStubReader *rd) {
    if (!fn_glBindFramebuffer) fn_glBindFramebuffer = (void(*)(GLenum, GLuint))VFLGLLookup("glBindFramebuffer");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint framebuffer;
    VFL_READ_SCALAR(rd, &framebuffer, sizeof(framebuffer));
    if (fn_glBindFramebuffer) fn_glBindFramebuffer(target, framebuffer);
}

/* glBindRenderbuffer */
static void (*fn_glBindRenderbuffer)(GLenum, GLuint);
static void disp_glBindRenderbuffer(VFLStubReader *rd) {
    if (!fn_glBindRenderbuffer) fn_glBindRenderbuffer = (void(*)(GLenum, GLuint))VFLGLLookup("glBindRenderbuffer");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint renderbuffer;
    VFL_READ_SCALAR(rd, &renderbuffer, sizeof(renderbuffer));
    if (fn_glBindRenderbuffer) fn_glBindRenderbuffer(target, renderbuffer);
}

/* glBindTexture */
static void (*fn_glBindTexture)(GLenum, GLuint);
static void disp_glBindTexture(VFLStubReader *rd) {
    if (!fn_glBindTexture) fn_glBindTexture = (void(*)(GLenum, GLuint))VFLGLLookup("glBindTexture");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    if (fn_glBindTexture) fn_glBindTexture(target, texture);
}

/* glBindVertexArray */
static void (*fn_glBindVertexArray)(GLuint);
static void disp_glBindVertexArray(VFLStubReader *rd) {
    if (!fn_glBindVertexArray) fn_glBindVertexArray = (void(*)(GLuint))VFLGLLookup("glBindVertexArray");
    GLuint array;
    VFL_READ_SCALAR(rd, &array, sizeof(array));
    if (fn_glBindVertexArray) fn_glBindVertexArray(array);
}

/* glBitmap */
static void (*fn_glBitmap)(GLsizei, GLsizei, GLfloat, GLfloat, GLfloat, GLfloat, GLubyte*);
static void disp_glBitmap(VFLStubReader *rd) {
    if (!fn_glBitmap) fn_glBitmap = (void(*)(GLsizei, GLsizei, GLfloat, GLfloat, GLfloat, GLfloat, GLubyte*))VFLGLLookup("glBitmap");
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLfloat xorig;
    VFL_READ_SCALAR(rd, &xorig, sizeof(xorig));
    GLfloat yorig;
    VFL_READ_SCALAR(rd, &yorig, sizeof(yorig));
    GLfloat xmove;
    VFL_READ_SCALAR(rd, &xmove, sizeof(xmove));
    GLfloat ymove;
    VFL_READ_SCALAR(rd, &ymove, sizeof(ymove));
    GLubyte *bitmap = NULL;
    VFL_READ_PTR(rd, (void**)&bitmap);
    if (fn_glBitmap) fn_glBitmap(width, height, xorig, yorig, xmove, ymove, bitmap);
}

/* glBlendColor */
static void (*fn_glBlendColor)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glBlendColor(VFLStubReader *rd) {
    if (!fn_glBlendColor) fn_glBlendColor = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glBlendColor");
    GLfloat red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLfloat green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLfloat blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLfloat alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glBlendColor) fn_glBlendColor(red, green, blue, alpha);
}

/* glBlendEquation */
static void (*fn_glBlendEquation)(GLenum);
static void disp_glBlendEquation(VFLStubReader *rd) {
    if (!fn_glBlendEquation) fn_glBlendEquation = (void(*)(GLenum))VFLGLLookup("glBlendEquation");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glBlendEquation) fn_glBlendEquation(mode);
}

/* glBlendEquationSeparate */
static void (*fn_glBlendEquationSeparate)(GLenum, GLenum);
static void disp_glBlendEquationSeparate(VFLStubReader *rd) {
    if (!fn_glBlendEquationSeparate) fn_glBlendEquationSeparate = (void(*)(GLenum, GLenum))VFLGLLookup("glBlendEquationSeparate");
    GLenum modeRGB;
    VFL_READ_SCALAR(rd, &modeRGB, sizeof(modeRGB));
    GLenum modeAlpha;
    VFL_READ_SCALAR(rd, &modeAlpha, sizeof(modeAlpha));
    if (fn_glBlendEquationSeparate) fn_glBlendEquationSeparate(modeRGB, modeAlpha);
}

/* glBlendFunc */
static void (*fn_glBlendFunc)(GLenum, GLenum);
static void disp_glBlendFunc(VFLStubReader *rd) {
    if (!fn_glBlendFunc) fn_glBlendFunc = (void(*)(GLenum, GLenum))VFLGLLookup("glBlendFunc");
    GLenum sfactor;
    VFL_READ_SCALAR(rd, &sfactor, sizeof(sfactor));
    GLenum dfactor;
    VFL_READ_SCALAR(rd, &dfactor, sizeof(dfactor));
    if (fn_glBlendFunc) fn_glBlendFunc(sfactor, dfactor);
}

/* glBlendFuncSeparate */
static void (*fn_glBlendFuncSeparate)(GLenum, GLenum, GLenum, GLenum);
static void disp_glBlendFuncSeparate(VFLStubReader *rd) {
    if (!fn_glBlendFuncSeparate) fn_glBlendFuncSeparate = (void(*)(GLenum, GLenum, GLenum, GLenum))VFLGLLookup("glBlendFuncSeparate");
    GLenum sfactorRGB;
    VFL_READ_SCALAR(rd, &sfactorRGB, sizeof(sfactorRGB));
    GLenum dfactorRGB;
    VFL_READ_SCALAR(rd, &dfactorRGB, sizeof(dfactorRGB));
    GLenum sfactorAlpha;
    VFL_READ_SCALAR(rd, &sfactorAlpha, sizeof(sfactorAlpha));
    GLenum dfactorAlpha;
    VFL_READ_SCALAR(rd, &dfactorAlpha, sizeof(dfactorAlpha));
    if (fn_glBlendFuncSeparate) fn_glBlendFuncSeparate(sfactorRGB, dfactorRGB, sfactorAlpha, dfactorAlpha);
}

/* glBlitFramebuffer */
static void (*fn_glBlitFramebuffer)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum);
static void disp_glBlitFramebuffer(VFLStubReader *rd) {
    if (!fn_glBlitFramebuffer) fn_glBlitFramebuffer = (void(*)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum))VFLGLLookup("glBlitFramebuffer");
    GLint srcX0;
    VFL_READ_SCALAR(rd, &srcX0, sizeof(srcX0));
    GLint srcY0;
    VFL_READ_SCALAR(rd, &srcY0, sizeof(srcY0));
    GLint srcX1;
    VFL_READ_SCALAR(rd, &srcX1, sizeof(srcX1));
    GLint srcY1;
    VFL_READ_SCALAR(rd, &srcY1, sizeof(srcY1));
    GLint dstX0;
    VFL_READ_SCALAR(rd, &dstX0, sizeof(dstX0));
    GLint dstY0;
    VFL_READ_SCALAR(rd, &dstY0, sizeof(dstY0));
    GLint dstX1;
    VFL_READ_SCALAR(rd, &dstX1, sizeof(dstX1));
    GLint dstY1;
    VFL_READ_SCALAR(rd, &dstY1, sizeof(dstY1));
    GLbitfield mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    GLenum filter;
    VFL_READ_SCALAR(rd, &filter, sizeof(filter));
    if (fn_glBlitFramebuffer) fn_glBlitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
}

/* glBufferData */
static void (*fn_glBufferData)(GLenum, GLsizeiptr, GLvoid*, GLenum);
static void disp_glBufferData(VFLStubReader *rd) {
    if (!fn_glBufferData) fn_glBufferData = (void(*)(GLenum, GLsizeiptr, GLvoid*, GLenum))VFLGLLookup("glBufferData");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLsizeiptr size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    GLenum usage;
    VFL_READ_SCALAR(rd, &usage, sizeof(usage));
    if (fn_glBufferData) fn_glBufferData(target, size, data, usage);
}

/* glBufferSubData */
static void (*fn_glBufferSubData)(GLenum, GLintptr, GLsizeiptr, GLvoid*);
static void disp_glBufferSubData(VFLStubReader *rd) {
    if (!fn_glBufferSubData) fn_glBufferSubData = (void(*)(GLenum, GLintptr, GLsizeiptr, GLvoid*))VFLGLLookup("glBufferSubData");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLintptr offset;
    VFL_READ_SCALAR(rd, &offset, sizeof(offset));
    GLsizeiptr size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glBufferSubData) fn_glBufferSubData(target, offset, size, data);
}

/* glCallList */
static void (*fn_glCallList)(GLuint);
static void disp_glCallList(VFLStubReader *rd) {
    if (!fn_glCallList) fn_glCallList = (void(*)(GLuint))VFLGLLookup("glCallList");
    GLuint list;
    VFL_READ_SCALAR(rd, &list, sizeof(list));
    if (fn_glCallList) fn_glCallList(list);
}

/* glCallLists */
static void (*fn_glCallLists)(GLsizei, GLenum, GLvoid*);
static void disp_glCallLists(VFLStubReader *rd) {
    if (!fn_glCallLists) fn_glCallLists = (void(*)(GLsizei, GLenum, GLvoid*))VFLGLLookup("glCallLists");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *lists = NULL;
    VFL_READ_PTR(rd, (void**)&lists);
    if (fn_glCallLists) fn_glCallLists(n, type, lists);
}

/* glCheckFramebufferStatus */
static GLenum (*fn_glCheckFramebufferStatus)(GLenum);
static void disp_glCheckFramebufferStatus(VFLStubReader *rd) {
    if (!fn_glCheckFramebufferStatus) fn_glCheckFramebufferStatus = (GLenum(*)(GLenum))VFLGLLookup("glCheckFramebufferStatus");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    if (fn_glCheckFramebufferStatus) { GLenum _r = fn_glCheckFramebufferStatus(target); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glClampColor */
static void (*fn_glClampColor)(GLenum, GLenum);
static void disp_glClampColor(VFLStubReader *rd) {
    if (!fn_glClampColor) fn_glClampColor = (void(*)(GLenum, GLenum))VFLGLLookup("glClampColor");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum clamp;
    VFL_READ_SCALAR(rd, &clamp, sizeof(clamp));
    if (fn_glClampColor) fn_glClampColor(target, clamp);
}

/* glClear */
static void (*fn_glClear)(GLbitfield);
static void disp_glClear(VFLStubReader *rd) {
    if (!fn_glClear) fn_glClear = (void(*)(GLbitfield))VFLGLLookup("glClear");
    GLbitfield mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glClear) fn_glClear(mask);
}

/* glClearAccum */
static void (*fn_glClearAccum)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glClearAccum(VFLStubReader *rd) {
    if (!fn_glClearAccum) fn_glClearAccum = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glClearAccum");
    GLfloat red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLfloat green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLfloat blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLfloat alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glClearAccum) fn_glClearAccum(red, green, blue, alpha);
}

/* glClearBufferfi */
static void (*fn_glClearBufferfi)(GLenum, GLint, GLfloat, GLint);
static void disp_glClearBufferfi(VFLStubReader *rd) {
    if (!fn_glClearBufferfi) fn_glClearBufferfi = (void(*)(GLenum, GLint, GLfloat, GLint))VFLGLLookup("glClearBufferfi");
    GLenum buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    GLint drawbuffer;
    VFL_READ_SCALAR(rd, &drawbuffer, sizeof(drawbuffer));
    GLfloat depth;
    VFL_READ_SCALAR(rd, &depth, sizeof(depth));
    GLint stencil;
    VFL_READ_SCALAR(rd, &stencil, sizeof(stencil));
    if (fn_glClearBufferfi) fn_glClearBufferfi(buffer, drawbuffer, depth, stencil);
}

/* glClearBufferfv */
static void (*fn_glClearBufferfv)(GLenum, GLint, GLfloat*);
static void disp_glClearBufferfv(VFLStubReader *rd) {
    if (!fn_glClearBufferfv) fn_glClearBufferfv = (void(*)(GLenum, GLint, GLfloat*))VFLGLLookup("glClearBufferfv");
    GLenum buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    GLint drawbuffer;
    VFL_READ_SCALAR(rd, &drawbuffer, sizeof(drawbuffer));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glClearBufferfv) fn_glClearBufferfv(buffer, drawbuffer, value);
}

/* glClearBufferiv */
static void (*fn_glClearBufferiv)(GLenum, GLint, GLint*);
static void disp_glClearBufferiv(VFLStubReader *rd) {
    if (!fn_glClearBufferiv) fn_glClearBufferiv = (void(*)(GLenum, GLint, GLint*))VFLGLLookup("glClearBufferiv");
    GLenum buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    GLint drawbuffer;
    VFL_READ_SCALAR(rd, &drawbuffer, sizeof(drawbuffer));
    GLint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glClearBufferiv) fn_glClearBufferiv(buffer, drawbuffer, value);
}

/* glClearBufferuiv */
static void (*fn_glClearBufferuiv)(GLenum, GLint, GLuint*);
static void disp_glClearBufferuiv(VFLStubReader *rd) {
    if (!fn_glClearBufferuiv) fn_glClearBufferuiv = (void(*)(GLenum, GLint, GLuint*))VFLGLLookup("glClearBufferuiv");
    GLenum buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    GLint drawbuffer;
    VFL_READ_SCALAR(rd, &drawbuffer, sizeof(drawbuffer));
    GLuint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glClearBufferuiv) fn_glClearBufferuiv(buffer, drawbuffer, value);
}

/* glClearColor */
static void (*fn_glClearColor)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glClearColor(VFLStubReader *rd) {
    if (!fn_glClearColor) fn_glClearColor = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glClearColor");
    GLfloat red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLfloat green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLfloat blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLfloat alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glClearColor) fn_glClearColor(red, green, blue, alpha);
}

/* glClearDepth */
static void (*fn_glClearDepth)(GLdouble);
static void disp_glClearDepth(VFLStubReader *rd) {
    if (!fn_glClearDepth) fn_glClearDepth = (void(*)(GLdouble))VFLGLLookup("glClearDepth");
    GLdouble depth;
    VFL_READ_SCALAR(rd, &depth, sizeof(depth));
    if (fn_glClearDepth) fn_glClearDepth(depth);
}

/* glClearIndex */
static void (*fn_glClearIndex)(GLfloat);
static void disp_glClearIndex(VFLStubReader *rd) {
    if (!fn_glClearIndex) fn_glClearIndex = (void(*)(GLfloat))VFLGLLookup("glClearIndex");
    GLfloat c;
    VFL_READ_SCALAR(rd, &c, sizeof(c));
    if (fn_glClearIndex) fn_glClearIndex(c);
}

/* glClearStencil */
static void (*fn_glClearStencil)(GLint);
static void disp_glClearStencil(VFLStubReader *rd) {
    if (!fn_glClearStencil) fn_glClearStencil = (void(*)(GLint))VFLGLLookup("glClearStencil");
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glClearStencil) fn_glClearStencil(s);
}

/* glClientActiveTexture */
static void (*fn_glClientActiveTexture)(GLenum);
static void disp_glClientActiveTexture(VFLStubReader *rd) {
    if (!fn_glClientActiveTexture) fn_glClientActiveTexture = (void(*)(GLenum))VFLGLLookup("glClientActiveTexture");
    GLenum texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    if (fn_glClientActiveTexture) fn_glClientActiveTexture(texture);
}

/* glClientWaitSync */
static GLenum (*fn_glClientWaitSync)(GLsync, GLbitfield, GLuint64);
static void disp_glClientWaitSync(VFLStubReader *rd) {
    if (!fn_glClientWaitSync) fn_glClientWaitSync = (GLenum(*)(GLsync, GLbitfield, GLuint64))VFLGLLookup("glClientWaitSync");
    GLsync sync;
    VFL_READ_SCALAR(rd, &sync, sizeof(sync));
    GLbitfield flags;
    VFL_READ_SCALAR(rd, &flags, sizeof(flags));
    GLuint64 timeout;
    VFL_READ_SCALAR(rd, &timeout, sizeof(timeout));
    if (fn_glClientWaitSync) { GLenum _r = fn_glClientWaitSync(sync, flags, timeout); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glClipPlane */
static void (*fn_glClipPlane)(GLenum, GLdouble*);
static void disp_glClipPlane(VFLStubReader *rd) {
    if (!fn_glClipPlane) fn_glClipPlane = (void(*)(GLenum, GLdouble*))VFLGLLookup("glClipPlane");
    GLenum plane;
    VFL_READ_SCALAR(rd, &plane, sizeof(plane));
    GLdouble *equation = NULL;
    VFL_READ_PTR(rd, (void**)&equation);
    if (fn_glClipPlane) fn_glClipPlane(plane, equation);
}

/* glColor3b */
static void (*fn_glColor3b)(GLbyte, GLbyte, GLbyte);
static void disp_glColor3b(VFLStubReader *rd) {
    if (!fn_glColor3b) fn_glColor3b = (void(*)(GLbyte, GLbyte, GLbyte))VFLGLLookup("glColor3b");
    GLbyte red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLbyte green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLbyte blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glColor3b) fn_glColor3b(red, green, blue);
}

/* glColor3bv */
static void (*fn_glColor3bv)(GLbyte*);
static void disp_glColor3bv(VFLStubReader *rd) {
    if (!fn_glColor3bv) fn_glColor3bv = (void(*)(GLbyte*))VFLGLLookup("glColor3bv");
    GLbyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor3bv) fn_glColor3bv(v);
}

/* glColor3d */
static void (*fn_glColor3d)(GLdouble, GLdouble, GLdouble);
static void disp_glColor3d(VFLStubReader *rd) {
    if (!fn_glColor3d) fn_glColor3d = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glColor3d");
    GLdouble red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLdouble green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLdouble blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glColor3d) fn_glColor3d(red, green, blue);
}

/* glColor3dv */
static void (*fn_glColor3dv)(GLdouble*);
static void disp_glColor3dv(VFLStubReader *rd) {
    if (!fn_glColor3dv) fn_glColor3dv = (void(*)(GLdouble*))VFLGLLookup("glColor3dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor3dv) fn_glColor3dv(v);
}

/* glColor3f */
static void (*fn_glColor3f)(GLfloat, GLfloat, GLfloat);
static void disp_glColor3f(VFLStubReader *rd) {
    if (!fn_glColor3f) fn_glColor3f = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glColor3f");
    GLfloat red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLfloat green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLfloat blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glColor3f) fn_glColor3f(red, green, blue);
}

/* glColor3fv */
static void (*fn_glColor3fv)(GLfloat*);
static void disp_glColor3fv(VFLStubReader *rd) {
    if (!fn_glColor3fv) fn_glColor3fv = (void(*)(GLfloat*))VFLGLLookup("glColor3fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor3fv) fn_glColor3fv(v);
}

/* glColor3i */
static void (*fn_glColor3i)(GLint, GLint, GLint);
static void disp_glColor3i(VFLStubReader *rd) {
    if (!fn_glColor3i) fn_glColor3i = (void(*)(GLint, GLint, GLint))VFLGLLookup("glColor3i");
    GLint red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLint green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLint blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glColor3i) fn_glColor3i(red, green, blue);
}

/* glColor3iv */
static void (*fn_glColor3iv)(GLint*);
static void disp_glColor3iv(VFLStubReader *rd) {
    if (!fn_glColor3iv) fn_glColor3iv = (void(*)(GLint*))VFLGLLookup("glColor3iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor3iv) fn_glColor3iv(v);
}

/* glColor3s */
static void (*fn_glColor3s)(GLshort, GLshort, GLshort);
static void disp_glColor3s(VFLStubReader *rd) {
    if (!fn_glColor3s) fn_glColor3s = (void(*)(GLshort, GLshort, GLshort))VFLGLLookup("glColor3s");
    GLshort red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLshort green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLshort blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glColor3s) fn_glColor3s(red, green, blue);
}

/* glColor3sv */
static void (*fn_glColor3sv)(GLshort*);
static void disp_glColor3sv(VFLStubReader *rd) {
    if (!fn_glColor3sv) fn_glColor3sv = (void(*)(GLshort*))VFLGLLookup("glColor3sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor3sv) fn_glColor3sv(v);
}

/* glColor3ub */
static void (*fn_glColor3ub)(GLubyte, GLubyte, GLubyte);
static void disp_glColor3ub(VFLStubReader *rd) {
    if (!fn_glColor3ub) fn_glColor3ub = (void(*)(GLubyte, GLubyte, GLubyte))VFLGLLookup("glColor3ub");
    GLubyte red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLubyte green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLubyte blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glColor3ub) fn_glColor3ub(red, green, blue);
}

/* glColor3ubv */
static void (*fn_glColor3ubv)(GLubyte*);
static void disp_glColor3ubv(VFLStubReader *rd) {
    if (!fn_glColor3ubv) fn_glColor3ubv = (void(*)(GLubyte*))VFLGLLookup("glColor3ubv");
    GLubyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor3ubv) fn_glColor3ubv(v);
}

/* glColor3ui */
static void (*fn_glColor3ui)(GLuint, GLuint, GLuint);
static void disp_glColor3ui(VFLStubReader *rd) {
    if (!fn_glColor3ui) fn_glColor3ui = (void(*)(GLuint, GLuint, GLuint))VFLGLLookup("glColor3ui");
    GLuint red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLuint green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLuint blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glColor3ui) fn_glColor3ui(red, green, blue);
}

/* glColor3uiv */
static void (*fn_glColor3uiv)(GLuint*);
static void disp_glColor3uiv(VFLStubReader *rd) {
    if (!fn_glColor3uiv) fn_glColor3uiv = (void(*)(GLuint*))VFLGLLookup("glColor3uiv");
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor3uiv) fn_glColor3uiv(v);
}

/* glColor3us */
static void (*fn_glColor3us)(GLushort, GLushort, GLushort);
static void disp_glColor3us(VFLStubReader *rd) {
    if (!fn_glColor3us) fn_glColor3us = (void(*)(GLushort, GLushort, GLushort))VFLGLLookup("glColor3us");
    GLushort red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLushort green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLushort blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glColor3us) fn_glColor3us(red, green, blue);
}

/* glColor3usv */
static void (*fn_glColor3usv)(GLushort*);
static void disp_glColor3usv(VFLStubReader *rd) {
    if (!fn_glColor3usv) fn_glColor3usv = (void(*)(GLushort*))VFLGLLookup("glColor3usv");
    GLushort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor3usv) fn_glColor3usv(v);
}

/* glColor4b */
static void (*fn_glColor4b)(GLbyte, GLbyte, GLbyte, GLbyte);
static void disp_glColor4b(VFLStubReader *rd) {
    if (!fn_glColor4b) fn_glColor4b = (void(*)(GLbyte, GLbyte, GLbyte, GLbyte))VFLGLLookup("glColor4b");
    GLbyte red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLbyte green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLbyte blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLbyte alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColor4b) fn_glColor4b(red, green, blue, alpha);
}

/* glColor4bv */
static void (*fn_glColor4bv)(GLbyte*);
static void disp_glColor4bv(VFLStubReader *rd) {
    if (!fn_glColor4bv) fn_glColor4bv = (void(*)(GLbyte*))VFLGLLookup("glColor4bv");
    GLbyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor4bv) fn_glColor4bv(v);
}

/* glColor4d */
static void (*fn_glColor4d)(GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glColor4d(VFLStubReader *rd) {
    if (!fn_glColor4d) fn_glColor4d = (void(*)(GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glColor4d");
    GLdouble red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLdouble green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLdouble blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLdouble alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColor4d) fn_glColor4d(red, green, blue, alpha);
}

/* glColor4dv */
static void (*fn_glColor4dv)(GLdouble*);
static void disp_glColor4dv(VFLStubReader *rd) {
    if (!fn_glColor4dv) fn_glColor4dv = (void(*)(GLdouble*))VFLGLLookup("glColor4dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor4dv) fn_glColor4dv(v);
}

/* glColor4f */
static void (*fn_glColor4f)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glColor4f(VFLStubReader *rd) {
    if (!fn_glColor4f) fn_glColor4f = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glColor4f");
    GLfloat red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLfloat green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLfloat blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLfloat alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColor4f) fn_glColor4f(red, green, blue, alpha);
}

/* glColor4fv */
static void (*fn_glColor4fv)(GLfloat*);
static void disp_glColor4fv(VFLStubReader *rd) {
    if (!fn_glColor4fv) fn_glColor4fv = (void(*)(GLfloat*))VFLGLLookup("glColor4fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor4fv) fn_glColor4fv(v);
}

/* glColor4i */
static void (*fn_glColor4i)(GLint, GLint, GLint, GLint);
static void disp_glColor4i(VFLStubReader *rd) {
    if (!fn_glColor4i) fn_glColor4i = (void(*)(GLint, GLint, GLint, GLint))VFLGLLookup("glColor4i");
    GLint red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLint green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLint blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLint alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColor4i) fn_glColor4i(red, green, blue, alpha);
}

/* glColor4iv */
static void (*fn_glColor4iv)(GLint*);
static void disp_glColor4iv(VFLStubReader *rd) {
    if (!fn_glColor4iv) fn_glColor4iv = (void(*)(GLint*))VFLGLLookup("glColor4iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor4iv) fn_glColor4iv(v);
}

/* glColor4s */
static void (*fn_glColor4s)(GLshort, GLshort, GLshort, GLshort);
static void disp_glColor4s(VFLStubReader *rd) {
    if (!fn_glColor4s) fn_glColor4s = (void(*)(GLshort, GLshort, GLshort, GLshort))VFLGLLookup("glColor4s");
    GLshort red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLshort green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLshort blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLshort alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColor4s) fn_glColor4s(red, green, blue, alpha);
}

/* glColor4sv */
static void (*fn_glColor4sv)(GLshort*);
static void disp_glColor4sv(VFLStubReader *rd) {
    if (!fn_glColor4sv) fn_glColor4sv = (void(*)(GLshort*))VFLGLLookup("glColor4sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor4sv) fn_glColor4sv(v);
}

/* glColor4ub */
static void (*fn_glColor4ub)(GLubyte, GLubyte, GLubyte, GLubyte);
static void disp_glColor4ub(VFLStubReader *rd) {
    if (!fn_glColor4ub) fn_glColor4ub = (void(*)(GLubyte, GLubyte, GLubyte, GLubyte))VFLGLLookup("glColor4ub");
    GLubyte red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLubyte green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLubyte blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLubyte alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColor4ub) fn_glColor4ub(red, green, blue, alpha);
}

/* glColor4ubv */
static void (*fn_glColor4ubv)(GLubyte*);
static void disp_glColor4ubv(VFLStubReader *rd) {
    if (!fn_glColor4ubv) fn_glColor4ubv = (void(*)(GLubyte*))VFLGLLookup("glColor4ubv");
    GLubyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor4ubv) fn_glColor4ubv(v);
}

/* glColor4ui */
static void (*fn_glColor4ui)(GLuint, GLuint, GLuint, GLuint);
static void disp_glColor4ui(VFLStubReader *rd) {
    if (!fn_glColor4ui) fn_glColor4ui = (void(*)(GLuint, GLuint, GLuint, GLuint))VFLGLLookup("glColor4ui");
    GLuint red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLuint green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLuint blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLuint alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColor4ui) fn_glColor4ui(red, green, blue, alpha);
}

/* glColor4uiv */
static void (*fn_glColor4uiv)(GLuint*);
static void disp_glColor4uiv(VFLStubReader *rd) {
    if (!fn_glColor4uiv) fn_glColor4uiv = (void(*)(GLuint*))VFLGLLookup("glColor4uiv");
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor4uiv) fn_glColor4uiv(v);
}

/* glColor4us */
static void (*fn_glColor4us)(GLushort, GLushort, GLushort, GLushort);
static void disp_glColor4us(VFLStubReader *rd) {
    if (!fn_glColor4us) fn_glColor4us = (void(*)(GLushort, GLushort, GLushort, GLushort))VFLGLLookup("glColor4us");
    GLushort red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLushort green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLushort blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLushort alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColor4us) fn_glColor4us(red, green, blue, alpha);
}

/* glColor4usv */
static void (*fn_glColor4usv)(GLushort*);
static void disp_glColor4usv(VFLStubReader *rd) {
    if (!fn_glColor4usv) fn_glColor4usv = (void(*)(GLushort*))VFLGLLookup("glColor4usv");
    GLushort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glColor4usv) fn_glColor4usv(v);
}

/* glColorMask */
static void (*fn_glColorMask)(GLboolean, GLboolean, GLboolean, GLboolean);
static void disp_glColorMask(VFLStubReader *rd) {
    if (!fn_glColorMask) fn_glColorMask = (void(*)(GLboolean, GLboolean, GLboolean, GLboolean))VFLGLLookup("glColorMask");
    GLboolean red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLboolean green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLboolean blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    GLboolean alpha;
    VFL_READ_SCALAR(rd, &alpha, sizeof(alpha));
    if (fn_glColorMask) fn_glColorMask(red, green, blue, alpha);
}

/* glColorMaski */
static void (*fn_glColorMaski)(GLuint, GLboolean, GLboolean, GLboolean, GLboolean);
static void disp_glColorMaski(VFLStubReader *rd) {
    if (!fn_glColorMaski) fn_glColorMaski = (void(*)(GLuint, GLboolean, GLboolean, GLboolean, GLboolean))VFLGLLookup("glColorMaski");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLboolean r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLboolean g;
    VFL_READ_SCALAR(rd, &g, sizeof(g));
    GLboolean b;
    VFL_READ_SCALAR(rd, &b, sizeof(b));
    GLboolean a;
    VFL_READ_SCALAR(rd, &a, sizeof(a));
    if (fn_glColorMaski) fn_glColorMaski(index, r, g, b, a);
}

/* glColorMaterial */
static void (*fn_glColorMaterial)(GLenum, GLenum);
static void disp_glColorMaterial(VFLStubReader *rd) {
    if (!fn_glColorMaterial) fn_glColorMaterial = (void(*)(GLenum, GLenum))VFLGLLookup("glColorMaterial");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glColorMaterial) fn_glColorMaterial(face, mode);
}

/* glColorPointer */
static void (*fn_glColorPointer)(GLint, GLenum, GLsizei, GLvoid*);
static void disp_glColorPointer(VFLStubReader *rd) {
    if (!fn_glColorPointer) fn_glColorPointer = (void(*)(GLint, GLenum, GLsizei, GLvoid*))VFLGLLookup("glColorPointer");
    GLint size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glColorPointer) fn_glColorPointer(size, type, stride, pointer);
}

/* glCompileShader */
static void (*fn_glCompileShader)(GLuint);
static void disp_glCompileShader(VFLStubReader *rd) {
    if (!fn_glCompileShader) fn_glCompileShader = (void(*)(GLuint))VFLGLLookup("glCompileShader");
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    if (fn_glCompileShader) fn_glCompileShader(shader);
}

/* glCompressedTexImage1D */
static void (*fn_glCompressedTexImage1D)(GLenum, GLint, GLenum, GLsizei, GLint, GLsizei, GLvoid*);
static void disp_glCompressedTexImage1D(VFLStubReader *rd) {
    if (!fn_glCompressedTexImage1D) fn_glCompressedTexImage1D = (void(*)(GLenum, GLint, GLenum, GLsizei, GLint, GLsizei, GLvoid*))VFLGLLookup("glCompressedTexImage1D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLint border;
    VFL_READ_SCALAR(rd, &border, sizeof(border));
    GLsizei imageSize;
    VFL_READ_SCALAR(rd, &imageSize, sizeof(imageSize));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glCompressedTexImage1D) fn_glCompressedTexImage1D(target, level, internalformat, width, border, imageSize, data);
}

/* glCompressedTexImage2D */
static void (*fn_glCompressedTexImage2D)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, GLvoid*);
static void disp_glCompressedTexImage2D(VFLStubReader *rd) {
    if (!fn_glCompressedTexImage2D) fn_glCompressedTexImage2D = (void(*)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, GLvoid*))VFLGLLookup("glCompressedTexImage2D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLint border;
    VFL_READ_SCALAR(rd, &border, sizeof(border));
    GLsizei imageSize;
    VFL_READ_SCALAR(rd, &imageSize, sizeof(imageSize));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glCompressedTexImage2D) fn_glCompressedTexImage2D(target, level, internalformat, width, height, border, imageSize, data);
}

/* glCompressedTexImage3D */
static void (*fn_glCompressedTexImage3D)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLsizei, GLint, GLsizei, GLvoid*);
static void disp_glCompressedTexImage3D(VFLStubReader *rd) {
    if (!fn_glCompressedTexImage3D) fn_glCompressedTexImage3D = (void(*)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLsizei, GLint, GLsizei, GLvoid*))VFLGLLookup("glCompressedTexImage3D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLsizei depth;
    VFL_READ_SCALAR(rd, &depth, sizeof(depth));
    GLint border;
    VFL_READ_SCALAR(rd, &border, sizeof(border));
    GLsizei imageSize;
    VFL_READ_SCALAR(rd, &imageSize, sizeof(imageSize));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glCompressedTexImage3D) fn_glCompressedTexImage3D(target, level, internalformat, width, height, depth, border, imageSize, data);
}

/* glCompressedTexSubImage1D */
static void (*fn_glCompressedTexSubImage1D)(GLenum, GLint, GLint, GLsizei, GLenum, GLsizei, GLvoid*);
static void disp_glCompressedTexSubImage1D(VFLStubReader *rd) {
    if (!fn_glCompressedTexSubImage1D) fn_glCompressedTexSubImage1D = (void(*)(GLenum, GLint, GLint, GLsizei, GLenum, GLsizei, GLvoid*))VFLGLLookup("glCompressedTexSubImage1D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLsizei imageSize;
    VFL_READ_SCALAR(rd, &imageSize, sizeof(imageSize));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glCompressedTexSubImage1D) fn_glCompressedTexSubImage1D(target, level, xoffset, width, format, imageSize, data);
}

/* glCompressedTexSubImage2D */
static void (*fn_glCompressedTexSubImage2D)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLsizei, GLvoid*);
static void disp_glCompressedTexSubImage2D(VFLStubReader *rd) {
    if (!fn_glCompressedTexSubImage2D) fn_glCompressedTexSubImage2D = (void(*)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLsizei, GLvoid*))VFLGLLookup("glCompressedTexSubImage2D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLint yoffset;
    VFL_READ_SCALAR(rd, &yoffset, sizeof(yoffset));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLsizei imageSize;
    VFL_READ_SCALAR(rd, &imageSize, sizeof(imageSize));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glCompressedTexSubImage2D) fn_glCompressedTexSubImage2D(target, level, xoffset, yoffset, width, height, format, imageSize, data);
}

/* glCompressedTexSubImage3D */
static void (*fn_glCompressedTexSubImage3D)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLsizei, GLvoid*);
static void disp_glCompressedTexSubImage3D(VFLStubReader *rd) {
    if (!fn_glCompressedTexSubImage3D) fn_glCompressedTexSubImage3D = (void(*)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLsizei, GLvoid*))VFLGLLookup("glCompressedTexSubImage3D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLint yoffset;
    VFL_READ_SCALAR(rd, &yoffset, sizeof(yoffset));
    GLint zoffset;
    VFL_READ_SCALAR(rd, &zoffset, sizeof(zoffset));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLsizei depth;
    VFL_READ_SCALAR(rd, &depth, sizeof(depth));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLsizei imageSize;
    VFL_READ_SCALAR(rd, &imageSize, sizeof(imageSize));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glCompressedTexSubImage3D) fn_glCompressedTexSubImage3D(target, level, xoffset, yoffset, zoffset, width, height, depth, format, imageSize, data);
}

/* glCopyBufferSubData */
static void (*fn_glCopyBufferSubData)(GLenum, GLenum, GLintptr, GLintptr, GLsizeiptr);
static void disp_glCopyBufferSubData(VFLStubReader *rd) {
    if (!fn_glCopyBufferSubData) fn_glCopyBufferSubData = (void(*)(GLenum, GLenum, GLintptr, GLintptr, GLsizeiptr))VFLGLLookup("glCopyBufferSubData");
    GLenum readTarget;
    VFL_READ_SCALAR(rd, &readTarget, sizeof(readTarget));
    GLenum writeTarget;
    VFL_READ_SCALAR(rd, &writeTarget, sizeof(writeTarget));
    GLintptr readOffset;
    VFL_READ_SCALAR(rd, &readOffset, sizeof(readOffset));
    GLintptr writeOffset;
    VFL_READ_SCALAR(rd, &writeOffset, sizeof(writeOffset));
    GLsizeiptr size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    if (fn_glCopyBufferSubData) fn_glCopyBufferSubData(readTarget, writeTarget, readOffset, writeOffset, size);
}

/* glCopyPixels */
static void (*fn_glCopyPixels)(GLint, GLint, GLsizei, GLsizei, GLenum);
static void disp_glCopyPixels(VFLStubReader *rd) {
    if (!fn_glCopyPixels) fn_glCopyPixels = (void(*)(GLint, GLint, GLsizei, GLsizei, GLenum))VFLGLLookup("glCopyPixels");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    if (fn_glCopyPixels) fn_glCopyPixels(x, y, width, height, type);
}

/* glCopyTexImage1D */
static void (*fn_glCopyTexImage1D)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLint);
static void disp_glCopyTexImage1D(VFLStubReader *rd) {
    if (!fn_glCopyTexImage1D) fn_glCopyTexImage1D = (void(*)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLint))VFLGLLookup("glCopyTexImage1D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLint border;
    VFL_READ_SCALAR(rd, &border, sizeof(border));
    if (fn_glCopyTexImage1D) fn_glCopyTexImage1D(target, level, internalformat, x, y, width, border);
}

/* glCopyTexImage2D */
static void (*fn_glCopyTexImage2D)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLsizei, GLint);
static void disp_glCopyTexImage2D(VFLStubReader *rd) {
    if (!fn_glCopyTexImage2D) fn_glCopyTexImage2D = (void(*)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLsizei, GLint))VFLGLLookup("glCopyTexImage2D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLint border;
    VFL_READ_SCALAR(rd, &border, sizeof(border));
    if (fn_glCopyTexImage2D) fn_glCopyTexImage2D(target, level, internalformat, x, y, width, height, border);
}

/* glCopyTexSubImage1D */
static void (*fn_glCopyTexSubImage1D)(GLenum, GLint, GLint, GLint, GLint, GLsizei);
static void disp_glCopyTexSubImage1D(VFLStubReader *rd) {
    if (!fn_glCopyTexSubImage1D) fn_glCopyTexSubImage1D = (void(*)(GLenum, GLint, GLint, GLint, GLint, GLsizei))VFLGLLookup("glCopyTexSubImage1D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    if (fn_glCopyTexSubImage1D) fn_glCopyTexSubImage1D(target, level, xoffset, x, y, width);
}

/* glCopyTexSubImage2D */
static void (*fn_glCopyTexSubImage2D)(GLenum, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei);
static void disp_glCopyTexSubImage2D(VFLStubReader *rd) {
    if (!fn_glCopyTexSubImage2D) fn_glCopyTexSubImage2D = (void(*)(GLenum, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei))VFLGLLookup("glCopyTexSubImage2D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLint yoffset;
    VFL_READ_SCALAR(rd, &yoffset, sizeof(yoffset));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    if (fn_glCopyTexSubImage2D) fn_glCopyTexSubImage2D(target, level, xoffset, yoffset, x, y, width, height);
}

/* glCopyTexSubImage3D */
static void (*fn_glCopyTexSubImage3D)(GLenum, GLint, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei);
static void disp_glCopyTexSubImage3D(VFLStubReader *rd) {
    if (!fn_glCopyTexSubImage3D) fn_glCopyTexSubImage3D = (void(*)(GLenum, GLint, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei))VFLGLLookup("glCopyTexSubImage3D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLint yoffset;
    VFL_READ_SCALAR(rd, &yoffset, sizeof(yoffset));
    GLint zoffset;
    VFL_READ_SCALAR(rd, &zoffset, sizeof(zoffset));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    if (fn_glCopyTexSubImage3D) fn_glCopyTexSubImage3D(target, level, xoffset, yoffset, zoffset, x, y, width, height);
}

/* glCreateProgram */
static GLuint (*fn_glCreateProgram)(void);
static void disp_glCreateProgram(VFLStubReader *rd) {
    if (!fn_glCreateProgram) fn_glCreateProgram = (GLuint(*)(void))VFLGLLookup("glCreateProgram");
    if (fn_glCreateProgram) { GLuint _r = fn_glCreateProgram(); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glCreateShader */
static GLuint (*fn_glCreateShader)(GLenum);
static void disp_glCreateShader(VFLStubReader *rd) {
    if (!fn_glCreateShader) fn_glCreateShader = (GLuint(*)(GLenum))VFLGLLookup("glCreateShader");
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    if (fn_glCreateShader) { GLuint _r = fn_glCreateShader(type); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glCullFace */
static void (*fn_glCullFace)(GLenum);
static void disp_glCullFace(VFLStubReader *rd) {
    if (!fn_glCullFace) fn_glCullFace = (void(*)(GLenum))VFLGLLookup("glCullFace");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glCullFace) fn_glCullFace(mode);
}

/* glDeleteBuffers */
static void (*fn_glDeleteBuffers)(GLsizei, GLuint*);
static void disp_glDeleteBuffers(VFLStubReader *rd) {
    if (!fn_glDeleteBuffers) fn_glDeleteBuffers = (void(*)(GLsizei, GLuint*))VFLGLLookup("glDeleteBuffers");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *buffers = NULL;
    VFL_READ_PTR(rd, (void**)&buffers);
    if (fn_glDeleteBuffers) fn_glDeleteBuffers(n, buffers);
}

/* glDeleteFramebuffers */
static void (*fn_glDeleteFramebuffers)(GLsizei, GLuint*);
static void disp_glDeleteFramebuffers(VFLStubReader *rd) {
    if (!fn_glDeleteFramebuffers) fn_glDeleteFramebuffers = (void(*)(GLsizei, GLuint*))VFLGLLookup("glDeleteFramebuffers");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *framebuffers = NULL;
    VFL_READ_PTR(rd, (void**)&framebuffers);
    if (fn_glDeleteFramebuffers) fn_glDeleteFramebuffers(n, framebuffers);
}

/* glDeleteLists */
static void (*fn_glDeleteLists)(GLuint, GLsizei);
static void disp_glDeleteLists(VFLStubReader *rd) {
    if (!fn_glDeleteLists) fn_glDeleteLists = (void(*)(GLuint, GLsizei))VFLGLLookup("glDeleteLists");
    GLuint list;
    VFL_READ_SCALAR(rd, &list, sizeof(list));
    GLsizei range;
    VFL_READ_SCALAR(rd, &range, sizeof(range));
    if (fn_glDeleteLists) fn_glDeleteLists(list, range);
}

/* glDeleteProgram */
static void (*fn_glDeleteProgram)(GLuint);
static void disp_glDeleteProgram(VFLStubReader *rd) {
    if (!fn_glDeleteProgram) fn_glDeleteProgram = (void(*)(GLuint))VFLGLLookup("glDeleteProgram");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    if (fn_glDeleteProgram) fn_glDeleteProgram(program);
}

/* glDeleteQueries */
static void (*fn_glDeleteQueries)(GLsizei, GLuint*);
static void disp_glDeleteQueries(VFLStubReader *rd) {
    if (!fn_glDeleteQueries) fn_glDeleteQueries = (void(*)(GLsizei, GLuint*))VFLGLLookup("glDeleteQueries");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *ids = NULL;
    VFL_READ_PTR(rd, (void**)&ids);
    if (fn_glDeleteQueries) fn_glDeleteQueries(n, ids);
}

/* glDeleteRenderbuffers */
static void (*fn_glDeleteRenderbuffers)(GLsizei, GLuint*);
static void disp_glDeleteRenderbuffers(VFLStubReader *rd) {
    if (!fn_glDeleteRenderbuffers) fn_glDeleteRenderbuffers = (void(*)(GLsizei, GLuint*))VFLGLLookup("glDeleteRenderbuffers");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *renderbuffers = NULL;
    VFL_READ_PTR(rd, (void**)&renderbuffers);
    if (fn_glDeleteRenderbuffers) fn_glDeleteRenderbuffers(n, renderbuffers);
}

/* glDeleteShader */
static void (*fn_glDeleteShader)(GLuint);
static void disp_glDeleteShader(VFLStubReader *rd) {
    if (!fn_glDeleteShader) fn_glDeleteShader = (void(*)(GLuint))VFLGLLookup("glDeleteShader");
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    if (fn_glDeleteShader) fn_glDeleteShader(shader);
}

/* glDeleteSync */
static void (*fn_glDeleteSync)(GLsync);
static void disp_glDeleteSync(VFLStubReader *rd) {
    if (!fn_glDeleteSync) fn_glDeleteSync = (void(*)(GLsync))VFLGLLookup("glDeleteSync");
    GLsync sync;
    VFL_READ_SCALAR(rd, &sync, sizeof(sync));
    if (fn_glDeleteSync) fn_glDeleteSync(sync);
}

/* glDeleteTextures */
static void (*fn_glDeleteTextures)(GLsizei, GLuint*);
static void disp_glDeleteTextures(VFLStubReader *rd) {
    if (!fn_glDeleteTextures) fn_glDeleteTextures = (void(*)(GLsizei, GLuint*))VFLGLLookup("glDeleteTextures");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *textures = NULL;
    VFL_READ_PTR(rd, (void**)&textures);
    if (fn_glDeleteTextures) fn_glDeleteTextures(n, textures);
}

/* glDeleteVertexArrays */
static void (*fn_glDeleteVertexArrays)(GLsizei, GLuint*);
static void disp_glDeleteVertexArrays(VFLStubReader *rd) {
    if (!fn_glDeleteVertexArrays) fn_glDeleteVertexArrays = (void(*)(GLsizei, GLuint*))VFLGLLookup("glDeleteVertexArrays");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *arrays = NULL;
    VFL_READ_PTR(rd, (void**)&arrays);
    if (fn_glDeleteVertexArrays) fn_glDeleteVertexArrays(n, arrays);
}

/* glDepthFunc */
static void (*fn_glDepthFunc)(GLenum);
static void disp_glDepthFunc(VFLStubReader *rd) {
    if (!fn_glDepthFunc) fn_glDepthFunc = (void(*)(GLenum))VFLGLLookup("glDepthFunc");
    GLenum func;
    VFL_READ_SCALAR(rd, &func, sizeof(func));
    if (fn_glDepthFunc) fn_glDepthFunc(func);
}

/* glDepthMask */
static void (*fn_glDepthMask)(GLboolean);
static void disp_glDepthMask(VFLStubReader *rd) {
    if (!fn_glDepthMask) fn_glDepthMask = (void(*)(GLboolean))VFLGLLookup("glDepthMask");
    GLboolean flag;
    VFL_READ_SCALAR(rd, &flag, sizeof(flag));
    if (fn_glDepthMask) fn_glDepthMask(flag);
}

/* glDepthRange */
static void (*fn_glDepthRange)(GLdouble, GLdouble);
static void disp_glDepthRange(VFLStubReader *rd) {
    if (!fn_glDepthRange) fn_glDepthRange = (void(*)(GLdouble, GLdouble))VFLGLLookup("glDepthRange");
    GLdouble n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLdouble f;
    VFL_READ_SCALAR(rd, &f, sizeof(f));
    if (fn_glDepthRange) fn_glDepthRange(n, f);
}

/* glDetachShader */
static void (*fn_glDetachShader)(GLuint, GLuint);
static void disp_glDetachShader(VFLStubReader *rd) {
    if (!fn_glDetachShader) fn_glDetachShader = (void(*)(GLuint, GLuint))VFLGLLookup("glDetachShader");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    if (fn_glDetachShader) fn_glDetachShader(program, shader);
}

/* glDisable */
static void (*fn_glDisable)(GLenum);
static void disp_glDisable(VFLStubReader *rd) {
    if (!fn_glDisable) fn_glDisable = (void(*)(GLenum))VFLGLLookup("glDisable");
    GLenum cap;
    VFL_READ_SCALAR(rd, &cap, sizeof(cap));
    if (fn_glDisable) fn_glDisable(cap);
}

/* glDisableClientState */
static void (*fn_glDisableClientState)(GLenum);
static void disp_glDisableClientState(VFLStubReader *rd) {
    if (!fn_glDisableClientState) fn_glDisableClientState = (void(*)(GLenum))VFLGLLookup("glDisableClientState");
    GLenum array;
    VFL_READ_SCALAR(rd, &array, sizeof(array));
    if (fn_glDisableClientState) fn_glDisableClientState(array);
}

/* glDisableVertexAttribArray */
static void (*fn_glDisableVertexAttribArray)(GLuint);
static void disp_glDisableVertexAttribArray(VFLStubReader *rd) {
    if (!fn_glDisableVertexAttribArray) fn_glDisableVertexAttribArray = (void(*)(GLuint))VFLGLLookup("glDisableVertexAttribArray");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    if (fn_glDisableVertexAttribArray) fn_glDisableVertexAttribArray(index);
}

/* glDisablei */
static void (*fn_glDisablei)(GLenum, GLuint);
static void disp_glDisablei(VFLStubReader *rd) {
    if (!fn_glDisablei) fn_glDisablei = (void(*)(GLenum, GLuint))VFLGLLookup("glDisablei");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    if (fn_glDisablei) fn_glDisablei(target, index);
}

/* glDrawArrays */
static void (*fn_glDrawArrays)(GLenum, GLint, GLsizei);
static void disp_glDrawArrays(VFLStubReader *rd) {
    if (!fn_glDrawArrays) fn_glDrawArrays = (void(*)(GLenum, GLint, GLsizei))VFLGLLookup("glDrawArrays");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLint first;
    VFL_READ_SCALAR(rd, &first, sizeof(first));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    if (fn_glDrawArrays) fn_glDrawArrays(mode, first, count);
}

/* glDrawArraysInstanced */
static void (*fn_glDrawArraysInstanced)(GLenum, GLint, GLsizei, GLsizei);
static void disp_glDrawArraysInstanced(VFLStubReader *rd) {
    if (!fn_glDrawArraysInstanced) fn_glDrawArraysInstanced = (void(*)(GLenum, GLint, GLsizei, GLsizei))VFLGLLookup("glDrawArraysInstanced");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLint first;
    VFL_READ_SCALAR(rd, &first, sizeof(first));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLsizei instancecount;
    VFL_READ_SCALAR(rd, &instancecount, sizeof(instancecount));
    if (fn_glDrawArraysInstanced) fn_glDrawArraysInstanced(mode, first, count, instancecount);
}

/* glDrawBuffer */
static void (*fn_glDrawBuffer)(GLenum);
static void disp_glDrawBuffer(VFLStubReader *rd) {
    if (!fn_glDrawBuffer) fn_glDrawBuffer = (void(*)(GLenum))VFLGLLookup("glDrawBuffer");
    GLenum buf;
    VFL_READ_SCALAR(rd, &buf, sizeof(buf));
    if (fn_glDrawBuffer) fn_glDrawBuffer(buf);
}

/* glDrawBuffers */
static void (*fn_glDrawBuffers)(GLsizei, GLenum*);
static void disp_glDrawBuffers(VFLStubReader *rd) {
    if (!fn_glDrawBuffers) fn_glDrawBuffers = (void(*)(GLsizei, GLenum*))VFLGLLookup("glDrawBuffers");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLenum *bufs = NULL;
    VFL_READ_PTR(rd, (void**)&bufs);
    if (fn_glDrawBuffers) fn_glDrawBuffers(n, bufs);
}

/* glDrawElements */
static void (*fn_glDrawElements)(GLenum, GLsizei, GLenum, GLvoid*);
static void disp_glDrawElements(VFLStubReader *rd) {
    if (!fn_glDrawElements) fn_glDrawElements = (void(*)(GLenum, GLsizei, GLenum, GLvoid*))VFLGLLookup("glDrawElements");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *indices = NULL;
    VFL_READ_PTR(rd, (void**)&indices);
    if (fn_glDrawElements) fn_glDrawElements(mode, count, type, indices);
}

/* glDrawElementsBaseVertex */
static void (*fn_glDrawElementsBaseVertex)(GLenum, GLsizei, GLenum, GLvoid*, GLint);
static void disp_glDrawElementsBaseVertex(VFLStubReader *rd) {
    if (!fn_glDrawElementsBaseVertex) fn_glDrawElementsBaseVertex = (void(*)(GLenum, GLsizei, GLenum, GLvoid*, GLint))VFLGLLookup("glDrawElementsBaseVertex");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *indices = NULL;
    VFL_READ_PTR(rd, (void**)&indices);
    GLint basevertex;
    VFL_READ_SCALAR(rd, &basevertex, sizeof(basevertex));
    if (fn_glDrawElementsBaseVertex) fn_glDrawElementsBaseVertex(mode, count, type, indices, basevertex);
}

/* glDrawElementsInstanced */
static void (*fn_glDrawElementsInstanced)(GLenum, GLsizei, GLenum, GLvoid*, GLsizei);
static void disp_glDrawElementsInstanced(VFLStubReader *rd) {
    if (!fn_glDrawElementsInstanced) fn_glDrawElementsInstanced = (void(*)(GLenum, GLsizei, GLenum, GLvoid*, GLsizei))VFLGLLookup("glDrawElementsInstanced");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *indices = NULL;
    VFL_READ_PTR(rd, (void**)&indices);
    GLsizei instancecount;
    VFL_READ_SCALAR(rd, &instancecount, sizeof(instancecount));
    if (fn_glDrawElementsInstanced) fn_glDrawElementsInstanced(mode, count, type, indices, instancecount);
}

/* glDrawElementsInstancedBaseVertex */
static void (*fn_glDrawElementsInstancedBaseVertex)(GLenum, GLsizei, GLenum, GLvoid*, GLsizei, GLint);
static void disp_glDrawElementsInstancedBaseVertex(VFLStubReader *rd) {
    if (!fn_glDrawElementsInstancedBaseVertex) fn_glDrawElementsInstancedBaseVertex = (void(*)(GLenum, GLsizei, GLenum, GLvoid*, GLsizei, GLint))VFLGLLookup("glDrawElementsInstancedBaseVertex");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *indices = NULL;
    VFL_READ_PTR(rd, (void**)&indices);
    GLsizei instancecount;
    VFL_READ_SCALAR(rd, &instancecount, sizeof(instancecount));
    GLint basevertex;
    VFL_READ_SCALAR(rd, &basevertex, sizeof(basevertex));
    if (fn_glDrawElementsInstancedBaseVertex) fn_glDrawElementsInstancedBaseVertex(mode, count, type, indices, instancecount, basevertex);
}

/* glDrawPixels */
static void (*fn_glDrawPixels)(GLsizei, GLsizei, GLenum, GLenum, GLvoid*);
static void disp_glDrawPixels(VFLStubReader *rd) {
    if (!fn_glDrawPixels) fn_glDrawPixels = (void(*)(GLsizei, GLsizei, GLenum, GLenum, GLvoid*))VFLGLLookup("glDrawPixels");
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glDrawPixels) fn_glDrawPixels(width, height, format, type, pixels);
}

/* glDrawRangeElements */
static void (*fn_glDrawRangeElements)(GLenum, GLuint, GLuint, GLsizei, GLenum, GLvoid*);
static void disp_glDrawRangeElements(VFLStubReader *rd) {
    if (!fn_glDrawRangeElements) fn_glDrawRangeElements = (void(*)(GLenum, GLuint, GLuint, GLsizei, GLenum, GLvoid*))VFLGLLookup("glDrawRangeElements");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLuint start;
    VFL_READ_SCALAR(rd, &start, sizeof(start));
    GLuint end;
    VFL_READ_SCALAR(rd, &end, sizeof(end));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *indices = NULL;
    VFL_READ_PTR(rd, (void**)&indices);
    if (fn_glDrawRangeElements) fn_glDrawRangeElements(mode, start, end, count, type, indices);
}

/* glDrawRangeElementsBaseVertex */
static void (*fn_glDrawRangeElementsBaseVertex)(GLenum, GLuint, GLuint, GLsizei, GLenum, GLvoid*, GLint);
static void disp_glDrawRangeElementsBaseVertex(VFLStubReader *rd) {
    if (!fn_glDrawRangeElementsBaseVertex) fn_glDrawRangeElementsBaseVertex = (void(*)(GLenum, GLuint, GLuint, GLsizei, GLenum, GLvoid*, GLint))VFLGLLookup("glDrawRangeElementsBaseVertex");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLuint start;
    VFL_READ_SCALAR(rd, &start, sizeof(start));
    GLuint end;
    VFL_READ_SCALAR(rd, &end, sizeof(end));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *indices = NULL;
    VFL_READ_PTR(rd, (void**)&indices);
    GLint basevertex;
    VFL_READ_SCALAR(rd, &basevertex, sizeof(basevertex));
    if (fn_glDrawRangeElementsBaseVertex) fn_glDrawRangeElementsBaseVertex(mode, start, end, count, type, indices, basevertex);
}

/* glEdgeFlag */
static void (*fn_glEdgeFlag)(GLboolean);
static void disp_glEdgeFlag(VFLStubReader *rd) {
    if (!fn_glEdgeFlag) fn_glEdgeFlag = (void(*)(GLboolean))VFLGLLookup("glEdgeFlag");
    GLboolean flag;
    VFL_READ_SCALAR(rd, &flag, sizeof(flag));
    if (fn_glEdgeFlag) fn_glEdgeFlag(flag);
}

/* glEdgeFlagPointer */
static void (*fn_glEdgeFlagPointer)(GLsizei, GLvoid*);
static void disp_glEdgeFlagPointer(VFLStubReader *rd) {
    if (!fn_glEdgeFlagPointer) fn_glEdgeFlagPointer = (void(*)(GLsizei, GLvoid*))VFLGLLookup("glEdgeFlagPointer");
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glEdgeFlagPointer) fn_glEdgeFlagPointer(stride, pointer);
}

/* glEdgeFlagv */
static void (*fn_glEdgeFlagv)(GLboolean*);
static void disp_glEdgeFlagv(VFLStubReader *rd) {
    if (!fn_glEdgeFlagv) fn_glEdgeFlagv = (void(*)(GLboolean*))VFLGLLookup("glEdgeFlagv");
    GLboolean *flag = NULL;
    VFL_READ_PTR(rd, (void**)&flag);
    if (fn_glEdgeFlagv) fn_glEdgeFlagv(flag);
}

/* glEnable */
static void (*fn_glEnable)(GLenum);
static void disp_glEnable(VFLStubReader *rd) {
    if (!fn_glEnable) fn_glEnable = (void(*)(GLenum))VFLGLLookup("glEnable");
    GLenum cap;
    VFL_READ_SCALAR(rd, &cap, sizeof(cap));
    if (fn_glEnable) fn_glEnable(cap);
}

/* glEnableClientState */
static void (*fn_glEnableClientState)(GLenum);
static void disp_glEnableClientState(VFLStubReader *rd) {
    if (!fn_glEnableClientState) fn_glEnableClientState = (void(*)(GLenum))VFLGLLookup("glEnableClientState");
    GLenum array;
    VFL_READ_SCALAR(rd, &array, sizeof(array));
    if (fn_glEnableClientState) fn_glEnableClientState(array);
}

/* glEnableVertexAttribArray */
static void (*fn_glEnableVertexAttribArray)(GLuint);
static void disp_glEnableVertexAttribArray(VFLStubReader *rd) {
    if (!fn_glEnableVertexAttribArray) fn_glEnableVertexAttribArray = (void(*)(GLuint))VFLGLLookup("glEnableVertexAttribArray");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    if (fn_glEnableVertexAttribArray) fn_glEnableVertexAttribArray(index);
}

/* glEnablei */
static void (*fn_glEnablei)(GLenum, GLuint);
static void disp_glEnablei(VFLStubReader *rd) {
    if (!fn_glEnablei) fn_glEnablei = (void(*)(GLenum, GLuint))VFLGLLookup("glEnablei");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    if (fn_glEnablei) fn_glEnablei(target, index);
}

/* glEnd */
static void (*fn_glEnd)(void);
static void disp_glEnd(VFLStubReader *rd) {
    if (!fn_glEnd) fn_glEnd = (void(*)(void))VFLGLLookup("glEnd");
    if (fn_glEnd) fn_glEnd();
}

/* glEndConditionalRender */
static void (*fn_glEndConditionalRender)(void);
static void disp_glEndConditionalRender(VFLStubReader *rd) {
    if (!fn_glEndConditionalRender) fn_glEndConditionalRender = (void(*)(void))VFLGLLookup("glEndConditionalRender");
    if (fn_glEndConditionalRender) fn_glEndConditionalRender();
}

/* glEndList */
static void (*fn_glEndList)(void);
static void disp_glEndList(VFLStubReader *rd) {
    if (!fn_glEndList) fn_glEndList = (void(*)(void))VFLGLLookup("glEndList");
    if (fn_glEndList) fn_glEndList();
}

/* glEndQuery */
static void (*fn_glEndQuery)(GLenum);
static void disp_glEndQuery(VFLStubReader *rd) {
    if (!fn_glEndQuery) fn_glEndQuery = (void(*)(GLenum))VFLGLLookup("glEndQuery");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    if (fn_glEndQuery) fn_glEndQuery(target);
}

/* glEndTransformFeedback */
static void (*fn_glEndTransformFeedback)(void);
static void disp_glEndTransformFeedback(VFLStubReader *rd) {
    if (!fn_glEndTransformFeedback) fn_glEndTransformFeedback = (void(*)(void))VFLGLLookup("glEndTransformFeedback");
    if (fn_glEndTransformFeedback) fn_glEndTransformFeedback();
}

/* glEvalCoord1d */
static void (*fn_glEvalCoord1d)(GLdouble);
static void disp_glEvalCoord1d(VFLStubReader *rd) {
    if (!fn_glEvalCoord1d) fn_glEvalCoord1d = (void(*)(GLdouble))VFLGLLookup("glEvalCoord1d");
    GLdouble u;
    VFL_READ_SCALAR(rd, &u, sizeof(u));
    if (fn_glEvalCoord1d) fn_glEvalCoord1d(u);
}

/* glEvalCoord1dv */
static void (*fn_glEvalCoord1dv)(GLdouble*);
static void disp_glEvalCoord1dv(VFLStubReader *rd) {
    if (!fn_glEvalCoord1dv) fn_glEvalCoord1dv = (void(*)(GLdouble*))VFLGLLookup("glEvalCoord1dv");
    GLdouble *u = NULL;
    VFL_READ_PTR(rd, (void**)&u);
    if (fn_glEvalCoord1dv) fn_glEvalCoord1dv(u);
}

/* glEvalCoord1f */
static void (*fn_glEvalCoord1f)(GLfloat);
static void disp_glEvalCoord1f(VFLStubReader *rd) {
    if (!fn_glEvalCoord1f) fn_glEvalCoord1f = (void(*)(GLfloat))VFLGLLookup("glEvalCoord1f");
    GLfloat u;
    VFL_READ_SCALAR(rd, &u, sizeof(u));
    if (fn_glEvalCoord1f) fn_glEvalCoord1f(u);
}

/* glEvalCoord1fv */
static void (*fn_glEvalCoord1fv)(GLfloat*);
static void disp_glEvalCoord1fv(VFLStubReader *rd) {
    if (!fn_glEvalCoord1fv) fn_glEvalCoord1fv = (void(*)(GLfloat*))VFLGLLookup("glEvalCoord1fv");
    GLfloat *u = NULL;
    VFL_READ_PTR(rd, (void**)&u);
    if (fn_glEvalCoord1fv) fn_glEvalCoord1fv(u);
}

/* glEvalCoord2d */
static void (*fn_glEvalCoord2d)(GLdouble, GLdouble);
static void disp_glEvalCoord2d(VFLStubReader *rd) {
    if (!fn_glEvalCoord2d) fn_glEvalCoord2d = (void(*)(GLdouble, GLdouble))VFLGLLookup("glEvalCoord2d");
    GLdouble u;
    VFL_READ_SCALAR(rd, &u, sizeof(u));
    GLdouble v;
    VFL_READ_SCALAR(rd, &v, sizeof(v));
    if (fn_glEvalCoord2d) fn_glEvalCoord2d(u, v);
}

/* glEvalCoord2dv */
static void (*fn_glEvalCoord2dv)(GLdouble*);
static void disp_glEvalCoord2dv(VFLStubReader *rd) {
    if (!fn_glEvalCoord2dv) fn_glEvalCoord2dv = (void(*)(GLdouble*))VFLGLLookup("glEvalCoord2dv");
    GLdouble *u = NULL;
    VFL_READ_PTR(rd, (void**)&u);
    if (fn_glEvalCoord2dv) fn_glEvalCoord2dv(u);
}

/* glEvalCoord2f */
static void (*fn_glEvalCoord2f)(GLfloat, GLfloat);
static void disp_glEvalCoord2f(VFLStubReader *rd) {
    if (!fn_glEvalCoord2f) fn_glEvalCoord2f = (void(*)(GLfloat, GLfloat))VFLGLLookup("glEvalCoord2f");
    GLfloat u;
    VFL_READ_SCALAR(rd, &u, sizeof(u));
    GLfloat v;
    VFL_READ_SCALAR(rd, &v, sizeof(v));
    if (fn_glEvalCoord2f) fn_glEvalCoord2f(u, v);
}

/* glEvalCoord2fv */
static void (*fn_glEvalCoord2fv)(GLfloat*);
static void disp_glEvalCoord2fv(VFLStubReader *rd) {
    if (!fn_glEvalCoord2fv) fn_glEvalCoord2fv = (void(*)(GLfloat*))VFLGLLookup("glEvalCoord2fv");
    GLfloat *u = NULL;
    VFL_READ_PTR(rd, (void**)&u);
    if (fn_glEvalCoord2fv) fn_glEvalCoord2fv(u);
}

/* glEvalMesh1 */
static void (*fn_glEvalMesh1)(GLenum, GLint, GLint);
static void disp_glEvalMesh1(VFLStubReader *rd) {
    if (!fn_glEvalMesh1) fn_glEvalMesh1 = (void(*)(GLenum, GLint, GLint))VFLGLLookup("glEvalMesh1");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLint i1;
    VFL_READ_SCALAR(rd, &i1, sizeof(i1));
    GLint i2;
    VFL_READ_SCALAR(rd, &i2, sizeof(i2));
    if (fn_glEvalMesh1) fn_glEvalMesh1(mode, i1, i2);
}

/* glEvalMesh2 */
static void (*fn_glEvalMesh2)(GLenum, GLint, GLint, GLint, GLint);
static void disp_glEvalMesh2(VFLStubReader *rd) {
    if (!fn_glEvalMesh2) fn_glEvalMesh2 = (void(*)(GLenum, GLint, GLint, GLint, GLint))VFLGLLookup("glEvalMesh2");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLint i1;
    VFL_READ_SCALAR(rd, &i1, sizeof(i1));
    GLint i2;
    VFL_READ_SCALAR(rd, &i2, sizeof(i2));
    GLint j1;
    VFL_READ_SCALAR(rd, &j1, sizeof(j1));
    GLint j2;
    VFL_READ_SCALAR(rd, &j2, sizeof(j2));
    if (fn_glEvalMesh2) fn_glEvalMesh2(mode, i1, i2, j1, j2);
}

/* glEvalPoint1 */
static void (*fn_glEvalPoint1)(GLint);
static void disp_glEvalPoint1(VFLStubReader *rd) {
    if (!fn_glEvalPoint1) fn_glEvalPoint1 = (void(*)(GLint))VFLGLLookup("glEvalPoint1");
    GLint i;
    VFL_READ_SCALAR(rd, &i, sizeof(i));
    if (fn_glEvalPoint1) fn_glEvalPoint1(i);
}

/* glEvalPoint2 */
static void (*fn_glEvalPoint2)(GLint, GLint);
static void disp_glEvalPoint2(VFLStubReader *rd) {
    if (!fn_glEvalPoint2) fn_glEvalPoint2 = (void(*)(GLint, GLint))VFLGLLookup("glEvalPoint2");
    GLint i;
    VFL_READ_SCALAR(rd, &i, sizeof(i));
    GLint j;
    VFL_READ_SCALAR(rd, &j, sizeof(j));
    if (fn_glEvalPoint2) fn_glEvalPoint2(i, j);
}

/* glFeedbackBuffer */
static void (*fn_glFeedbackBuffer)(GLsizei, GLenum, GLfloat*);
static void disp_glFeedbackBuffer(VFLStubReader *rd) {
    if (!fn_glFeedbackBuffer) fn_glFeedbackBuffer = (void(*)(GLsizei, GLenum, GLfloat*))VFLGLLookup("glFeedbackBuffer");
    GLsizei size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLfloat *buffer = NULL;
    VFL_READ_PTR(rd, (void**)&buffer);
    if (fn_glFeedbackBuffer) fn_glFeedbackBuffer(size, type, buffer);
}

/* glFenceSync */
static GLsync (*fn_glFenceSync)(GLenum, GLbitfield);
static void disp_glFenceSync(VFLStubReader *rd) {
    if (!fn_glFenceSync) fn_glFenceSync = (GLsync(*)(GLenum, GLbitfield))VFLGLLookup("glFenceSync");
    GLenum condition;
    VFL_READ_SCALAR(rd, &condition, sizeof(condition));
    GLbitfield flags;
    VFL_READ_SCALAR(rd, &flags, sizeof(flags));
    if (fn_glFenceSync) { GLsync _r = fn_glFenceSync(condition, flags); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glFinish */
static void (*fn_glFinish)(void);
static void disp_glFinish(VFLStubReader *rd) {
    if (!fn_glFinish) fn_glFinish = (void(*)(void))VFLGLLookup("glFinish");
    if (fn_glFinish) fn_glFinish();
}

/* glFlush */
static void (*fn_glFlush)(void);
static void disp_glFlush(VFLStubReader *rd) {
    if (!fn_glFlush) fn_glFlush = (void(*)(void))VFLGLLookup("glFlush");
    if (fn_glFlush) fn_glFlush();
}

/* glFlushMappedBufferRange */
static void (*fn_glFlushMappedBufferRange)(GLenum, GLintptr, GLsizeiptr);
static void disp_glFlushMappedBufferRange(VFLStubReader *rd) {
    if (!fn_glFlushMappedBufferRange) fn_glFlushMappedBufferRange = (void(*)(GLenum, GLintptr, GLsizeiptr))VFLGLLookup("glFlushMappedBufferRange");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLintptr offset;
    VFL_READ_SCALAR(rd, &offset, sizeof(offset));
    GLsizeiptr length;
    VFL_READ_SCALAR(rd, &length, sizeof(length));
    if (fn_glFlushMappedBufferRange) fn_glFlushMappedBufferRange(target, offset, length);
}

/* glFogCoordPointer */
static void (*fn_glFogCoordPointer)(GLenum, GLsizei, GLvoid*);
static void disp_glFogCoordPointer(VFLStubReader *rd) {
    if (!fn_glFogCoordPointer) fn_glFogCoordPointer = (void(*)(GLenum, GLsizei, GLvoid*))VFLGLLookup("glFogCoordPointer");
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glFogCoordPointer) fn_glFogCoordPointer(type, stride, pointer);
}

/* glFogCoordd */
static void (*fn_glFogCoordd)(GLdouble);
static void disp_glFogCoordd(VFLStubReader *rd) {
    if (!fn_glFogCoordd) fn_glFogCoordd = (void(*)(GLdouble))VFLGLLookup("glFogCoordd");
    GLdouble coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    if (fn_glFogCoordd) fn_glFogCoordd(coord);
}

/* glFogCoorddv */
static void (*fn_glFogCoorddv)(GLdouble*);
static void disp_glFogCoorddv(VFLStubReader *rd) {
    if (!fn_glFogCoorddv) fn_glFogCoorddv = (void(*)(GLdouble*))VFLGLLookup("glFogCoorddv");
    GLdouble *coord = NULL;
    VFL_READ_PTR(rd, (void**)&coord);
    if (fn_glFogCoorddv) fn_glFogCoorddv(coord);
}

/* glFogCoordf */
static void (*fn_glFogCoordf)(GLfloat);
static void disp_glFogCoordf(VFLStubReader *rd) {
    if (!fn_glFogCoordf) fn_glFogCoordf = (void(*)(GLfloat))VFLGLLookup("glFogCoordf");
    GLfloat coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    if (fn_glFogCoordf) fn_glFogCoordf(coord);
}

/* glFogCoordfv */
static void (*fn_glFogCoordfv)(GLfloat*);
static void disp_glFogCoordfv(VFLStubReader *rd) {
    if (!fn_glFogCoordfv) fn_glFogCoordfv = (void(*)(GLfloat*))VFLGLLookup("glFogCoordfv");
    GLfloat *coord = NULL;
    VFL_READ_PTR(rd, (void**)&coord);
    if (fn_glFogCoordfv) fn_glFogCoordfv(coord);
}

/* glFogf */
static void (*fn_glFogf)(GLenum, GLfloat);
static void disp_glFogf(VFLStubReader *rd) {
    if (!fn_glFogf) fn_glFogf = (void(*)(GLenum, GLfloat))VFLGLLookup("glFogf");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glFogf) fn_glFogf(pname, param);
}

/* glFogfv */
static void (*fn_glFogfv)(GLenum, GLfloat*);
static void disp_glFogfv(VFLStubReader *rd) {
    if (!fn_glFogfv) fn_glFogfv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glFogfv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glFogfv) fn_glFogfv(pname, params);
}

/* glFogi */
static void (*fn_glFogi)(GLenum, GLint);
static void disp_glFogi(VFLStubReader *rd) {
    if (!fn_glFogi) fn_glFogi = (void(*)(GLenum, GLint))VFLGLLookup("glFogi");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glFogi) fn_glFogi(pname, param);
}

/* glFogiv */
static void (*fn_glFogiv)(GLenum, GLint*);
static void disp_glFogiv(VFLStubReader *rd) {
    if (!fn_glFogiv) fn_glFogiv = (void(*)(GLenum, GLint*))VFLGLLookup("glFogiv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glFogiv) fn_glFogiv(pname, params);
}

/* glFramebufferRenderbuffer */
static void (*fn_glFramebufferRenderbuffer)(GLenum, GLenum, GLenum, GLuint);
static void disp_glFramebufferRenderbuffer(VFLStubReader *rd) {
    if (!fn_glFramebufferRenderbuffer) fn_glFramebufferRenderbuffer = (void(*)(GLenum, GLenum, GLenum, GLuint))VFLGLLookup("glFramebufferRenderbuffer");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum attachment;
    VFL_READ_SCALAR(rd, &attachment, sizeof(attachment));
    GLenum renderbuffertarget;
    VFL_READ_SCALAR(rd, &renderbuffertarget, sizeof(renderbuffertarget));
    GLuint renderbuffer;
    VFL_READ_SCALAR(rd, &renderbuffer, sizeof(renderbuffer));
    if (fn_glFramebufferRenderbuffer) fn_glFramebufferRenderbuffer(target, attachment, renderbuffertarget, renderbuffer);
}

/* glFramebufferTexture */
static void (*fn_glFramebufferTexture)(GLenum, GLenum, GLuint, GLint);
static void disp_glFramebufferTexture(VFLStubReader *rd) {
    if (!fn_glFramebufferTexture) fn_glFramebufferTexture = (void(*)(GLenum, GLenum, GLuint, GLint))VFLGLLookup("glFramebufferTexture");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum attachment;
    VFL_READ_SCALAR(rd, &attachment, sizeof(attachment));
    GLuint texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    if (fn_glFramebufferTexture) fn_glFramebufferTexture(target, attachment, texture, level);
}

/* glFramebufferTexture1D */
static void (*fn_glFramebufferTexture1D)(GLenum, GLenum, GLenum, GLuint, GLint);
static void disp_glFramebufferTexture1D(VFLStubReader *rd) {
    if (!fn_glFramebufferTexture1D) fn_glFramebufferTexture1D = (void(*)(GLenum, GLenum, GLenum, GLuint, GLint))VFLGLLookup("glFramebufferTexture1D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum attachment;
    VFL_READ_SCALAR(rd, &attachment, sizeof(attachment));
    GLenum textarget;
    VFL_READ_SCALAR(rd, &textarget, sizeof(textarget));
    GLuint texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    if (fn_glFramebufferTexture1D) fn_glFramebufferTexture1D(target, attachment, textarget, texture, level);
}

/* glFramebufferTexture2D */
static void (*fn_glFramebufferTexture2D)(GLenum, GLenum, GLenum, GLuint, GLint);
static void disp_glFramebufferTexture2D(VFLStubReader *rd) {
    if (!fn_glFramebufferTexture2D) fn_glFramebufferTexture2D = (void(*)(GLenum, GLenum, GLenum, GLuint, GLint))VFLGLLookup("glFramebufferTexture2D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum attachment;
    VFL_READ_SCALAR(rd, &attachment, sizeof(attachment));
    GLenum textarget;
    VFL_READ_SCALAR(rd, &textarget, sizeof(textarget));
    GLuint texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    if (fn_glFramebufferTexture2D) fn_glFramebufferTexture2D(target, attachment, textarget, texture, level);
}

/* glFramebufferTexture3D */
static void (*fn_glFramebufferTexture3D)(GLenum, GLenum, GLenum, GLuint, GLint, GLint);
static void disp_glFramebufferTexture3D(VFLStubReader *rd) {
    if (!fn_glFramebufferTexture3D) fn_glFramebufferTexture3D = (void(*)(GLenum, GLenum, GLenum, GLuint, GLint, GLint))VFLGLLookup("glFramebufferTexture3D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum attachment;
    VFL_READ_SCALAR(rd, &attachment, sizeof(attachment));
    GLenum textarget;
    VFL_READ_SCALAR(rd, &textarget, sizeof(textarget));
    GLuint texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint zoffset;
    VFL_READ_SCALAR(rd, &zoffset, sizeof(zoffset));
    if (fn_glFramebufferTexture3D) fn_glFramebufferTexture3D(target, attachment, textarget, texture, level, zoffset);
}

/* glFramebufferTextureLayer */
static void (*fn_glFramebufferTextureLayer)(GLenum, GLenum, GLuint, GLint, GLint);
static void disp_glFramebufferTextureLayer(VFLStubReader *rd) {
    if (!fn_glFramebufferTextureLayer) fn_glFramebufferTextureLayer = (void(*)(GLenum, GLenum, GLuint, GLint, GLint))VFLGLLookup("glFramebufferTextureLayer");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum attachment;
    VFL_READ_SCALAR(rd, &attachment, sizeof(attachment));
    GLuint texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint layer;
    VFL_READ_SCALAR(rd, &layer, sizeof(layer));
    if (fn_glFramebufferTextureLayer) fn_glFramebufferTextureLayer(target, attachment, texture, level, layer);
}

/* glFrontFace */
static void (*fn_glFrontFace)(GLenum);
static void disp_glFrontFace(VFLStubReader *rd) {
    if (!fn_glFrontFace) fn_glFrontFace = (void(*)(GLenum))VFLGLLookup("glFrontFace");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glFrontFace) fn_glFrontFace(mode);
}

/* glFrustum */
static void (*fn_glFrustum)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glFrustum(VFLStubReader *rd) {
    if (!fn_glFrustum) fn_glFrustum = (void(*)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glFrustum");
    GLdouble left;
    VFL_READ_SCALAR(rd, &left, sizeof(left));
    GLdouble right;
    VFL_READ_SCALAR(rd, &right, sizeof(right));
    GLdouble bottom;
    VFL_READ_SCALAR(rd, &bottom, sizeof(bottom));
    GLdouble top;
    VFL_READ_SCALAR(rd, &top, sizeof(top));
    GLdouble zNear;
    VFL_READ_SCALAR(rd, &zNear, sizeof(zNear));
    GLdouble zFar;
    VFL_READ_SCALAR(rd, &zFar, sizeof(zFar));
    if (fn_glFrustum) fn_glFrustum(left, right, bottom, top, zNear, zFar);
}

/* glGenBuffers */
static void (*fn_glGenBuffers)(GLsizei, GLuint*);
static void disp_glGenBuffers(VFLStubReader *rd) {
    if (!fn_glGenBuffers) fn_glGenBuffers = (void(*)(GLsizei, GLuint*))VFLGLLookup("glGenBuffers");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *buffers = NULL;
    VFL_READ_PTR(rd, (void**)&buffers);
    if (fn_glGenBuffers) fn_glGenBuffers(n, buffers);
}

/* glGenFramebuffers */
static void (*fn_glGenFramebuffers)(GLsizei, GLuint*);
static void disp_glGenFramebuffers(VFLStubReader *rd) {
    if (!fn_glGenFramebuffers) fn_glGenFramebuffers = (void(*)(GLsizei, GLuint*))VFLGLLookup("glGenFramebuffers");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *framebuffers = NULL;
    VFL_READ_PTR(rd, (void**)&framebuffers);
    if (fn_glGenFramebuffers) fn_glGenFramebuffers(n, framebuffers);
}

/* glGenLists */
static GLuint (*fn_glGenLists)(GLsizei);
static void disp_glGenLists(VFLStubReader *rd) {
    if (!fn_glGenLists) fn_glGenLists = (GLuint(*)(GLsizei))VFLGLLookup("glGenLists");
    GLsizei range;
    VFL_READ_SCALAR(rd, &range, sizeof(range));
    if (fn_glGenLists) { GLuint _r = fn_glGenLists(range); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glGenQueries */
static void (*fn_glGenQueries)(GLsizei, GLuint*);
static void disp_glGenQueries(VFLStubReader *rd) {
    if (!fn_glGenQueries) fn_glGenQueries = (void(*)(GLsizei, GLuint*))VFLGLLookup("glGenQueries");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *ids = NULL;
    VFL_READ_PTR(rd, (void**)&ids);
    if (fn_glGenQueries) fn_glGenQueries(n, ids);
}

/* glGenRenderbuffers */
static void (*fn_glGenRenderbuffers)(GLsizei, GLuint*);
static void disp_glGenRenderbuffers(VFLStubReader *rd) {
    if (!fn_glGenRenderbuffers) fn_glGenRenderbuffers = (void(*)(GLsizei, GLuint*))VFLGLLookup("glGenRenderbuffers");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *renderbuffers = NULL;
    VFL_READ_PTR(rd, (void**)&renderbuffers);
    if (fn_glGenRenderbuffers) fn_glGenRenderbuffers(n, renderbuffers);
}

/* glGenTextures */
static void (*fn_glGenTextures)(GLsizei, GLuint*);
static void disp_glGenTextures(VFLStubReader *rd) {
    if (!fn_glGenTextures) fn_glGenTextures = (void(*)(GLsizei, GLuint*))VFLGLLookup("glGenTextures");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *textures = NULL;
    VFL_READ_PTR(rd, (void**)&textures);
    if (fn_glGenTextures) fn_glGenTextures(n, textures);
}

/* glGenVertexArrays */
static void (*fn_glGenVertexArrays)(GLsizei, GLuint*);
static void disp_glGenVertexArrays(VFLStubReader *rd) {
    if (!fn_glGenVertexArrays) fn_glGenVertexArrays = (void(*)(GLsizei, GLuint*))VFLGLLookup("glGenVertexArrays");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *arrays = NULL;
    VFL_READ_PTR(rd, (void**)&arrays);
    if (fn_glGenVertexArrays) fn_glGenVertexArrays(n, arrays);
}

/* glGenerateMipmap */
static void (*fn_glGenerateMipmap)(GLenum);
static void disp_glGenerateMipmap(VFLStubReader *rd) {
    if (!fn_glGenerateMipmap) fn_glGenerateMipmap = (void(*)(GLenum))VFLGLLookup("glGenerateMipmap");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    if (fn_glGenerateMipmap) fn_glGenerateMipmap(target);
}

/* glGetActiveAttrib */
static void (*fn_glGetActiveAttrib)(GLuint, GLuint, GLsizei, GLsizei*, GLint*, GLenum*, GLchar*);
static void disp_glGetActiveAttrib(VFLStubReader *rd) {
    if (!fn_glGetActiveAttrib) fn_glGetActiveAttrib = (void(*)(GLuint, GLuint, GLsizei, GLsizei*, GLint*, GLenum*, GLchar*))VFLGLLookup("glGetActiveAttrib");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLsizei bufSize;
    VFL_READ_SCALAR(rd, &bufSize, sizeof(bufSize));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLint *size = NULL;
    VFL_READ_PTR(rd, (void**)&size);
    GLenum *type = NULL;
    VFL_READ_PTR(rd, (void**)&type);
    GLchar *name = NULL;
    VFL_READ_PTR(rd, (void**)&name);
    if (fn_glGetActiveAttrib) fn_glGetActiveAttrib(program, index, bufSize, length, size, type, name);
}

/* glGetActiveUniform */
static void (*fn_glGetActiveUniform)(GLuint, GLuint, GLsizei, GLsizei*, GLint*, GLenum*, GLchar*);
static void disp_glGetActiveUniform(VFLStubReader *rd) {
    if (!fn_glGetActiveUniform) fn_glGetActiveUniform = (void(*)(GLuint, GLuint, GLsizei, GLsizei*, GLint*, GLenum*, GLchar*))VFLGLLookup("glGetActiveUniform");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLsizei bufSize;
    VFL_READ_SCALAR(rd, &bufSize, sizeof(bufSize));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLint *size = NULL;
    VFL_READ_PTR(rd, (void**)&size);
    GLenum *type = NULL;
    VFL_READ_PTR(rd, (void**)&type);
    GLchar *name = NULL;
    VFL_READ_PTR(rd, (void**)&name);
    if (fn_glGetActiveUniform) fn_glGetActiveUniform(program, index, bufSize, length, size, type, name);
}

/* glGetActiveUniformBlockName */
static void (*fn_glGetActiveUniformBlockName)(GLuint, GLuint, GLsizei, GLsizei*, GLchar*);
static void disp_glGetActiveUniformBlockName(VFLStubReader *rd) {
    if (!fn_glGetActiveUniformBlockName) fn_glGetActiveUniformBlockName = (void(*)(GLuint, GLuint, GLsizei, GLsizei*, GLchar*))VFLGLLookup("glGetActiveUniformBlockName");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint uniformBlockIndex;
    VFL_READ_SCALAR(rd, &uniformBlockIndex, sizeof(uniformBlockIndex));
    GLsizei bufSize;
    VFL_READ_SCALAR(rd, &bufSize, sizeof(bufSize));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLchar *uniformBlockName = NULL;
    VFL_READ_PTR(rd, (void**)&uniformBlockName);
    if (fn_glGetActiveUniformBlockName) fn_glGetActiveUniformBlockName(program, uniformBlockIndex, bufSize, length, uniformBlockName);
}

/* glGetActiveUniformBlockiv */
static void (*fn_glGetActiveUniformBlockiv)(GLuint, GLuint, GLenum, GLint*);
static void disp_glGetActiveUniformBlockiv(VFLStubReader *rd) {
    if (!fn_glGetActiveUniformBlockiv) fn_glGetActiveUniformBlockiv = (void(*)(GLuint, GLuint, GLenum, GLint*))VFLGLLookup("glGetActiveUniformBlockiv");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint uniformBlockIndex;
    VFL_READ_SCALAR(rd, &uniformBlockIndex, sizeof(uniformBlockIndex));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetActiveUniformBlockiv) fn_glGetActiveUniformBlockiv(program, uniformBlockIndex, pname, params);
}

/* glGetActiveUniformName */
static void (*fn_glGetActiveUniformName)(GLuint, GLuint, GLsizei, GLsizei*, GLchar*);
static void disp_glGetActiveUniformName(VFLStubReader *rd) {
    if (!fn_glGetActiveUniformName) fn_glGetActiveUniformName = (void(*)(GLuint, GLuint, GLsizei, GLsizei*, GLchar*))VFLGLLookup("glGetActiveUniformName");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint uniformIndex;
    VFL_READ_SCALAR(rd, &uniformIndex, sizeof(uniformIndex));
    GLsizei bufSize;
    VFL_READ_SCALAR(rd, &bufSize, sizeof(bufSize));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLchar *uniformName = NULL;
    VFL_READ_PTR(rd, (void**)&uniformName);
    if (fn_glGetActiveUniformName) fn_glGetActiveUniformName(program, uniformIndex, bufSize, length, uniformName);
}

/* glGetActiveUniformsiv */
static void (*fn_glGetActiveUniformsiv)(GLuint, GLsizei, GLuint*, GLenum, GLint*);
static void disp_glGetActiveUniformsiv(VFLStubReader *rd) {
    if (!fn_glGetActiveUniformsiv) fn_glGetActiveUniformsiv = (void(*)(GLuint, GLsizei, GLuint*, GLenum, GLint*))VFLGLLookup("glGetActiveUniformsiv");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLsizei uniformCount;
    VFL_READ_SCALAR(rd, &uniformCount, sizeof(uniformCount));
    GLuint *uniformIndices = NULL;
    VFL_READ_PTR(rd, (void**)&uniformIndices);
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetActiveUniformsiv) fn_glGetActiveUniformsiv(program, uniformCount, uniformIndices, pname, params);
}

/* glGetAttachedShaders */
static void (*fn_glGetAttachedShaders)(GLuint, GLsizei, GLsizei*, GLuint*);
static void disp_glGetAttachedShaders(VFLStubReader *rd) {
    if (!fn_glGetAttachedShaders) fn_glGetAttachedShaders = (void(*)(GLuint, GLsizei, GLsizei*, GLuint*))VFLGLLookup("glGetAttachedShaders");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLsizei maxCount;
    VFL_READ_SCALAR(rd, &maxCount, sizeof(maxCount));
    GLsizei *count = NULL;
    VFL_READ_PTR(rd, (void**)&count);
    GLuint *shaders = NULL;
    VFL_READ_PTR(rd, (void**)&shaders);
    if (fn_glGetAttachedShaders) fn_glGetAttachedShaders(program, maxCount, count, shaders);
}

/* glGetAttribLocation */
static GLint (*fn_glGetAttribLocation)(GLuint, GLchar*);
static void disp_glGetAttribLocation(VFLStubReader *rd) {
    if (!fn_glGetAttribLocation) fn_glGetAttribLocation = (GLint(*)(GLuint, GLchar*))VFLGLLookup("glGetAttribLocation");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLchar *name = NULL;
    VFL_READ_PTR(rd, (void**)&name);
    if (fn_glGetAttribLocation) { GLint _r = fn_glGetAttribLocation(program, name); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glGetBooleani_v */
static void (*fn_glGetBooleani_v)(GLenum, GLuint, GLboolean*);
static void disp_glGetBooleani_v(VFLStubReader *rd) {
    if (!fn_glGetBooleani_v) fn_glGetBooleani_v = (void(*)(GLenum, GLuint, GLboolean*))VFLGLLookup("glGetBooleani_v");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLboolean *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetBooleani_v) fn_glGetBooleani_v(target, index, data);
}

/* glGetBooleanv */
static void (*fn_glGetBooleanv)(GLenum, GLboolean*);
static void disp_glGetBooleanv(VFLStubReader *rd) {
    if (!fn_glGetBooleanv) fn_glGetBooleanv = (void(*)(GLenum, GLboolean*))VFLGLLookup("glGetBooleanv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLboolean *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetBooleanv) fn_glGetBooleanv(pname, data);
}

/* glGetBufferParameteri64v */
static void (*fn_glGetBufferParameteri64v)(GLenum, GLenum, GLint64*);
static void disp_glGetBufferParameteri64v(VFLStubReader *rd) {
    if (!fn_glGetBufferParameteri64v) fn_glGetBufferParameteri64v = (void(*)(GLenum, GLenum, GLint64*))VFLGLLookup("glGetBufferParameteri64v");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint64 *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetBufferParameteri64v) fn_glGetBufferParameteri64v(target, pname, params);
}

/* glGetBufferParameteriv */
static void (*fn_glGetBufferParameteriv)(GLenum, GLenum, GLint*);
static void disp_glGetBufferParameteriv(VFLStubReader *rd) {
    if (!fn_glGetBufferParameteriv) fn_glGetBufferParameteriv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetBufferParameteriv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetBufferParameteriv) fn_glGetBufferParameteriv(target, pname, params);
}

/* glGetBufferPointerv */
static void (*fn_glGetBufferPointerv)(GLenum, GLenum, GLvoid**);
static void disp_glGetBufferPointerv(VFLStubReader *rd) {
    if (!fn_glGetBufferPointerv) fn_glGetBufferPointerv = (void(*)(GLenum, GLenum, GLvoid**))VFLGLLookup("glGetBufferPointerv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLvoid *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetBufferPointerv) fn_glGetBufferPointerv(target, pname, params);
}

/* glGetBufferSubData */
static void (*fn_glGetBufferSubData)(GLenum, GLintptr, GLsizeiptr, GLvoid*);
static void disp_glGetBufferSubData(VFLStubReader *rd) {
    if (!fn_glGetBufferSubData) fn_glGetBufferSubData = (void(*)(GLenum, GLintptr, GLsizeiptr, GLvoid*))VFLGLLookup("glGetBufferSubData");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLintptr offset;
    VFL_READ_SCALAR(rd, &offset, sizeof(offset));
    GLsizeiptr size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLvoid *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetBufferSubData) fn_glGetBufferSubData(target, offset, size, data);
}

/* glGetClipPlane */
static void (*fn_glGetClipPlane)(GLenum, GLdouble*);
static void disp_glGetClipPlane(VFLStubReader *rd) {
    if (!fn_glGetClipPlane) fn_glGetClipPlane = (void(*)(GLenum, GLdouble*))VFLGLLookup("glGetClipPlane");
    GLenum plane;
    VFL_READ_SCALAR(rd, &plane, sizeof(plane));
    GLdouble *equation = NULL;
    VFL_READ_PTR(rd, (void**)&equation);
    if (fn_glGetClipPlane) fn_glGetClipPlane(plane, equation);
}

/* glGetCompressedTexImage */
static void (*fn_glGetCompressedTexImage)(GLenum, GLint, GLvoid*);
static void disp_glGetCompressedTexImage(VFLStubReader *rd) {
    if (!fn_glGetCompressedTexImage) fn_glGetCompressedTexImage = (void(*)(GLenum, GLint, GLvoid*))VFLGLLookup("glGetCompressedTexImage");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLvoid *img = NULL;
    VFL_READ_PTR(rd, (void**)&img);
    if (fn_glGetCompressedTexImage) fn_glGetCompressedTexImage(target, level, img);
}

/* glGetDoublev */
static void (*fn_glGetDoublev)(GLenum, GLdouble*);
static void disp_glGetDoublev(VFLStubReader *rd) {
    if (!fn_glGetDoublev) fn_glGetDoublev = (void(*)(GLenum, GLdouble*))VFLGLLookup("glGetDoublev");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLdouble *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetDoublev) fn_glGetDoublev(pname, data);
}

/* glGetError */
static GLenum (*fn_glGetError)(void);
static void disp_glGetError(VFLStubReader *rd) {
    if (!fn_glGetError) fn_glGetError = (GLenum(*)(void))VFLGLLookup("glGetError");
    if (fn_glGetError) { GLenum _r = fn_glGetError(); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glGetFloatv */
static void (*fn_glGetFloatv)(GLenum, GLfloat*);
static void disp_glGetFloatv(VFLStubReader *rd) {
    if (!fn_glGetFloatv) fn_glGetFloatv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glGetFloatv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetFloatv) fn_glGetFloatv(pname, data);
}

/* glGetFragDataLocation */
static GLint (*fn_glGetFragDataLocation)(GLuint, GLchar*);
static void disp_glGetFragDataLocation(VFLStubReader *rd) {
    if (!fn_glGetFragDataLocation) fn_glGetFragDataLocation = (GLint(*)(GLuint, GLchar*))VFLGLLookup("glGetFragDataLocation");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLchar *name = NULL;
    VFL_READ_PTR(rd, (void**)&name);
    if (fn_glGetFragDataLocation) { GLint _r = fn_glGetFragDataLocation(program, name); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glGetFramebufferAttachmentParameteriv */
static void (*fn_glGetFramebufferAttachmentParameteriv)(GLenum, GLenum, GLenum, GLint*);
static void disp_glGetFramebufferAttachmentParameteriv(VFLStubReader *rd) {
    if (!fn_glGetFramebufferAttachmentParameteriv) fn_glGetFramebufferAttachmentParameteriv = (void(*)(GLenum, GLenum, GLenum, GLint*))VFLGLLookup("glGetFramebufferAttachmentParameteriv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum attachment;
    VFL_READ_SCALAR(rd, &attachment, sizeof(attachment));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetFramebufferAttachmentParameteriv) fn_glGetFramebufferAttachmentParameteriv(target, attachment, pname, params);
}

/* glGetInteger64i_v */
static void (*fn_glGetInteger64i_v)(GLenum, GLuint, GLint64*);
static void disp_glGetInteger64i_v(VFLStubReader *rd) {
    if (!fn_glGetInteger64i_v) fn_glGetInteger64i_v = (void(*)(GLenum, GLuint, GLint64*))VFLGLLookup("glGetInteger64i_v");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint64 *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetInteger64i_v) fn_glGetInteger64i_v(target, index, data);
}

/* glGetInteger64v */
static void (*fn_glGetInteger64v)(GLenum, GLint64*);
static void disp_glGetInteger64v(VFLStubReader *rd) {
    if (!fn_glGetInteger64v) fn_glGetInteger64v = (void(*)(GLenum, GLint64*))VFLGLLookup("glGetInteger64v");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint64 *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetInteger64v) fn_glGetInteger64v(pname, data);
}

/* glGetIntegeri_v */
static void (*fn_glGetIntegeri_v)(GLenum, GLuint, GLint*);
static void disp_glGetIntegeri_v(VFLStubReader *rd) {
    if (!fn_glGetIntegeri_v) fn_glGetIntegeri_v = (void(*)(GLenum, GLuint, GLint*))VFLGLLookup("glGetIntegeri_v");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetIntegeri_v) fn_glGetIntegeri_v(target, index, data);
}

/* glGetIntegerv */
static void (*fn_glGetIntegerv)(GLenum, GLint*);
static void disp_glGetIntegerv(VFLStubReader *rd) {
    if (!fn_glGetIntegerv) fn_glGetIntegerv = (void(*)(GLenum, GLint*))VFLGLLookup("glGetIntegerv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *data = NULL;
    VFL_READ_PTR(rd, (void**)&data);
    if (fn_glGetIntegerv) fn_glGetIntegerv(pname, data);
}

/* glGetLightfv */
static void (*fn_glGetLightfv)(GLenum, GLenum, GLfloat*);
static void disp_glGetLightfv(VFLStubReader *rd) {
    if (!fn_glGetLightfv) fn_glGetLightfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glGetLightfv");
    GLenum light;
    VFL_READ_SCALAR(rd, &light, sizeof(light));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetLightfv) fn_glGetLightfv(light, pname, params);
}

/* glGetLightiv */
static void (*fn_glGetLightiv)(GLenum, GLenum, GLint*);
static void disp_glGetLightiv(VFLStubReader *rd) {
    if (!fn_glGetLightiv) fn_glGetLightiv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetLightiv");
    GLenum light;
    VFL_READ_SCALAR(rd, &light, sizeof(light));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetLightiv) fn_glGetLightiv(light, pname, params);
}

/* glGetMapdv */
static void (*fn_glGetMapdv)(GLenum, GLenum, GLdouble*);
static void disp_glGetMapdv(VFLStubReader *rd) {
    if (!fn_glGetMapdv) fn_glGetMapdv = (void(*)(GLenum, GLenum, GLdouble*))VFLGLLookup("glGetMapdv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum query;
    VFL_READ_SCALAR(rd, &query, sizeof(query));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glGetMapdv) fn_glGetMapdv(target, query, v);
}

/* glGetMapfv */
static void (*fn_glGetMapfv)(GLenum, GLenum, GLfloat*);
static void disp_glGetMapfv(VFLStubReader *rd) {
    if (!fn_glGetMapfv) fn_glGetMapfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glGetMapfv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum query;
    VFL_READ_SCALAR(rd, &query, sizeof(query));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glGetMapfv) fn_glGetMapfv(target, query, v);
}

/* glGetMapiv */
static void (*fn_glGetMapiv)(GLenum, GLenum, GLint*);
static void disp_glGetMapiv(VFLStubReader *rd) {
    if (!fn_glGetMapiv) fn_glGetMapiv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetMapiv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum query;
    VFL_READ_SCALAR(rd, &query, sizeof(query));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glGetMapiv) fn_glGetMapiv(target, query, v);
}

/* glGetMaterialfv */
static void (*fn_glGetMaterialfv)(GLenum, GLenum, GLfloat*);
static void disp_glGetMaterialfv(VFLStubReader *rd) {
    if (!fn_glGetMaterialfv) fn_glGetMaterialfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glGetMaterialfv");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetMaterialfv) fn_glGetMaterialfv(face, pname, params);
}

/* glGetMaterialiv */
static void (*fn_glGetMaterialiv)(GLenum, GLenum, GLint*);
static void disp_glGetMaterialiv(VFLStubReader *rd) {
    if (!fn_glGetMaterialiv) fn_glGetMaterialiv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetMaterialiv");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetMaterialiv) fn_glGetMaterialiv(face, pname, params);
}

/* glGetMultisamplefv */
static void (*fn_glGetMultisamplefv)(GLenum, GLuint, GLfloat*);
static void disp_glGetMultisamplefv(VFLStubReader *rd) {
    if (!fn_glGetMultisamplefv) fn_glGetMultisamplefv = (void(*)(GLenum, GLuint, GLfloat*))VFLGLLookup("glGetMultisamplefv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat *val = NULL;
    VFL_READ_PTR(rd, (void**)&val);
    if (fn_glGetMultisamplefv) fn_glGetMultisamplefv(pname, index, val);
}

/* glGetPixelMapfv */
static void (*fn_glGetPixelMapfv)(GLenum, GLfloat*);
static void disp_glGetPixelMapfv(VFLStubReader *rd) {
    if (!fn_glGetPixelMapfv) fn_glGetPixelMapfv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glGetPixelMapfv");
    GLenum map;
    VFL_READ_SCALAR(rd, &map, sizeof(map));
    GLfloat *values = NULL;
    VFL_READ_PTR(rd, (void**)&values);
    if (fn_glGetPixelMapfv) fn_glGetPixelMapfv(map, values);
}

/* glGetPixelMapuiv */
static void (*fn_glGetPixelMapuiv)(GLenum, GLuint*);
static void disp_glGetPixelMapuiv(VFLStubReader *rd) {
    if (!fn_glGetPixelMapuiv) fn_glGetPixelMapuiv = (void(*)(GLenum, GLuint*))VFLGLLookup("glGetPixelMapuiv");
    GLenum map;
    VFL_READ_SCALAR(rd, &map, sizeof(map));
    GLuint *values = NULL;
    VFL_READ_PTR(rd, (void**)&values);
    if (fn_glGetPixelMapuiv) fn_glGetPixelMapuiv(map, values);
}

/* glGetPixelMapusv */
static void (*fn_glGetPixelMapusv)(GLenum, GLushort*);
static void disp_glGetPixelMapusv(VFLStubReader *rd) {
    if (!fn_glGetPixelMapusv) fn_glGetPixelMapusv = (void(*)(GLenum, GLushort*))VFLGLLookup("glGetPixelMapusv");
    GLenum map;
    VFL_READ_SCALAR(rd, &map, sizeof(map));
    GLushort *values = NULL;
    VFL_READ_PTR(rd, (void**)&values);
    if (fn_glGetPixelMapusv) fn_glGetPixelMapusv(map, values);
}

/* glGetPointerv */
static void (*fn_glGetPointerv)(GLenum, GLvoid**);
static void disp_glGetPointerv(VFLStubReader *rd) {
    if (!fn_glGetPointerv) fn_glGetPointerv = (void(*)(GLenum, GLvoid**))VFLGLLookup("glGetPointerv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLvoid *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetPointerv) fn_glGetPointerv(pname, params);
}

/* glGetPolygonStipple */
static void (*fn_glGetPolygonStipple)(GLubyte*);
static void disp_glGetPolygonStipple(VFLStubReader *rd) {
    if (!fn_glGetPolygonStipple) fn_glGetPolygonStipple = (void(*)(GLubyte*))VFLGLLookup("glGetPolygonStipple");
    GLubyte *mask = NULL;
    VFL_READ_PTR(rd, (void**)&mask);
    if (fn_glGetPolygonStipple) fn_glGetPolygonStipple(mask);
}

/* glGetProgramInfoLog */
static void (*fn_glGetProgramInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*);
static void disp_glGetProgramInfoLog(VFLStubReader *rd) {
    if (!fn_glGetProgramInfoLog) fn_glGetProgramInfoLog = (void(*)(GLuint, GLsizei, GLsizei*, GLchar*))VFLGLLookup("glGetProgramInfoLog");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLsizei bufSize;
    VFL_READ_SCALAR(rd, &bufSize, sizeof(bufSize));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLchar *infoLog = NULL;
    VFL_READ_PTR(rd, (void**)&infoLog);
    if (fn_glGetProgramInfoLog) fn_glGetProgramInfoLog(program, bufSize, length, infoLog);
}

/* glGetProgramiv */
static void (*fn_glGetProgramiv)(GLuint, GLenum, GLint*);
static void disp_glGetProgramiv(VFLStubReader *rd) {
    if (!fn_glGetProgramiv) fn_glGetProgramiv = (void(*)(GLuint, GLenum, GLint*))VFLGLLookup("glGetProgramiv");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetProgramiv) fn_glGetProgramiv(program, pname, params);
}

/* glGetQueryObjectiv */
static void (*fn_glGetQueryObjectiv)(GLuint, GLenum, GLint*);
static void disp_glGetQueryObjectiv(VFLStubReader *rd) {
    if (!fn_glGetQueryObjectiv) fn_glGetQueryObjectiv = (void(*)(GLuint, GLenum, GLint*))VFLGLLookup("glGetQueryObjectiv");
    GLuint id;
    VFL_READ_SCALAR(rd, &id, sizeof(id));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetQueryObjectiv) fn_glGetQueryObjectiv(id, pname, params);
}

/* glGetQueryObjectuiv */
static void (*fn_glGetQueryObjectuiv)(GLuint, GLenum, GLuint*);
static void disp_glGetQueryObjectuiv(VFLStubReader *rd) {
    if (!fn_glGetQueryObjectuiv) fn_glGetQueryObjectuiv = (void(*)(GLuint, GLenum, GLuint*))VFLGLLookup("glGetQueryObjectuiv");
    GLuint id;
    VFL_READ_SCALAR(rd, &id, sizeof(id));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLuint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetQueryObjectuiv) fn_glGetQueryObjectuiv(id, pname, params);
}

/* glGetQueryiv */
static void (*fn_glGetQueryiv)(GLenum, GLenum, GLint*);
static void disp_glGetQueryiv(VFLStubReader *rd) {
    if (!fn_glGetQueryiv) fn_glGetQueryiv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetQueryiv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetQueryiv) fn_glGetQueryiv(target, pname, params);
}

/* glGetRenderbufferParameteriv */
static void (*fn_glGetRenderbufferParameteriv)(GLenum, GLenum, GLint*);
static void disp_glGetRenderbufferParameteriv(VFLStubReader *rd) {
    if (!fn_glGetRenderbufferParameteriv) fn_glGetRenderbufferParameteriv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetRenderbufferParameteriv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetRenderbufferParameteriv) fn_glGetRenderbufferParameteriv(target, pname, params);
}

/* glGetShaderInfoLog */
static void (*fn_glGetShaderInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*);
static void disp_glGetShaderInfoLog(VFLStubReader *rd) {
    if (!fn_glGetShaderInfoLog) fn_glGetShaderInfoLog = (void(*)(GLuint, GLsizei, GLsizei*, GLchar*))VFLGLLookup("glGetShaderInfoLog");
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    GLsizei bufSize;
    VFL_READ_SCALAR(rd, &bufSize, sizeof(bufSize));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLchar *infoLog = NULL;
    VFL_READ_PTR(rd, (void**)&infoLog);
    if (fn_glGetShaderInfoLog) fn_glGetShaderInfoLog(shader, bufSize, length, infoLog);
}

/* glGetShaderSource */
static void (*fn_glGetShaderSource)(GLuint, GLsizei, GLsizei*, GLchar*);
static void disp_glGetShaderSource(VFLStubReader *rd) {
    if (!fn_glGetShaderSource) fn_glGetShaderSource = (void(*)(GLuint, GLsizei, GLsizei*, GLchar*))VFLGLLookup("glGetShaderSource");
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    GLsizei bufSize;
    VFL_READ_SCALAR(rd, &bufSize, sizeof(bufSize));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLchar *source = NULL;
    VFL_READ_PTR(rd, (void**)&source);
    if (fn_glGetShaderSource) fn_glGetShaderSource(shader, bufSize, length, source);
}

/* glGetShaderiv */
static void (*fn_glGetShaderiv)(GLuint, GLenum, GLint*);
static void disp_glGetShaderiv(VFLStubReader *rd) {
    if (!fn_glGetShaderiv) fn_glGetShaderiv = (void(*)(GLuint, GLenum, GLint*))VFLGLLookup("glGetShaderiv");
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetShaderiv) fn_glGetShaderiv(shader, pname, params);
}

/* glGetString */
static const GLubyte * (*fn_glGetString)(GLenum);
static void disp_glGetString(VFLStubReader *rd) {
    if (!fn_glGetString) fn_glGetString = (const GLubyte *(*)(GLenum))VFLGLLookup("glGetString");
    GLenum name;
    VFL_READ_SCALAR(rd, &name, sizeof(name));
    if (fn_glGetString) { const GLubyte * _r = fn_glGetString(name); if (_r) VFL_SET_STRING((const char*)_r); }
}

/* glGetStringi */
static const GLubyte * (*fn_glGetStringi)(GLenum, GLuint);
static void disp_glGetStringi(VFLStubReader *rd) {
    if (!fn_glGetStringi) fn_glGetStringi = (const GLubyte *(*)(GLenum, GLuint))VFLGLLookup("glGetStringi");
    GLenum name;
    VFL_READ_SCALAR(rd, &name, sizeof(name));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    if (fn_glGetStringi) { const GLubyte * _r = fn_glGetStringi(name, index); if (_r) VFL_SET_STRING((const char*)_r); }
}

/* glGetSynciv */
static void (*fn_glGetSynciv)(GLsync, GLenum, GLsizei, GLsizei*, GLint*);
static void disp_glGetSynciv(VFLStubReader *rd) {
    if (!fn_glGetSynciv) fn_glGetSynciv = (void(*)(GLsync, GLenum, GLsizei, GLsizei*, GLint*))VFLGLLookup("glGetSynciv");
    GLsync sync;
    VFL_READ_SCALAR(rd, &sync, sizeof(sync));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLint *values = NULL;
    VFL_READ_PTR(rd, (void**)&values);
    if (fn_glGetSynciv) fn_glGetSynciv(sync, pname, count, length, values);
}

/* glGetTexEnvfv */
static void (*fn_glGetTexEnvfv)(GLenum, GLenum, GLfloat*);
static void disp_glGetTexEnvfv(VFLStubReader *rd) {
    if (!fn_glGetTexEnvfv) fn_glGetTexEnvfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glGetTexEnvfv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexEnvfv) fn_glGetTexEnvfv(target, pname, params);
}

/* glGetTexEnviv */
static void (*fn_glGetTexEnviv)(GLenum, GLenum, GLint*);
static void disp_glGetTexEnviv(VFLStubReader *rd) {
    if (!fn_glGetTexEnviv) fn_glGetTexEnviv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetTexEnviv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexEnviv) fn_glGetTexEnviv(target, pname, params);
}

/* glGetTexGendv */
static void (*fn_glGetTexGendv)(GLenum, GLenum, GLdouble*);
static void disp_glGetTexGendv(VFLStubReader *rd) {
    if (!fn_glGetTexGendv) fn_glGetTexGendv = (void(*)(GLenum, GLenum, GLdouble*))VFLGLLookup("glGetTexGendv");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLdouble *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexGendv) fn_glGetTexGendv(coord, pname, params);
}

/* glGetTexGenfv */
static void (*fn_glGetTexGenfv)(GLenum, GLenum, GLfloat*);
static void disp_glGetTexGenfv(VFLStubReader *rd) {
    if (!fn_glGetTexGenfv) fn_glGetTexGenfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glGetTexGenfv");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexGenfv) fn_glGetTexGenfv(coord, pname, params);
}

/* glGetTexGeniv */
static void (*fn_glGetTexGeniv)(GLenum, GLenum, GLint*);
static void disp_glGetTexGeniv(VFLStubReader *rd) {
    if (!fn_glGetTexGeniv) fn_glGetTexGeniv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetTexGeniv");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexGeniv) fn_glGetTexGeniv(coord, pname, params);
}

/* glGetTexImage */
static void (*fn_glGetTexImage)(GLenum, GLint, GLenum, GLenum, GLvoid*);
static void disp_glGetTexImage(VFLStubReader *rd) {
    if (!fn_glGetTexImage) fn_glGetTexImage = (void(*)(GLenum, GLint, GLenum, GLenum, GLvoid*))VFLGLLookup("glGetTexImage");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glGetTexImage) fn_glGetTexImage(target, level, format, type, pixels);
}

/* glGetTexLevelParameterfv */
static void (*fn_glGetTexLevelParameterfv)(GLenum, GLint, GLenum, GLfloat*);
static void disp_glGetTexLevelParameterfv(VFLStubReader *rd) {
    if (!fn_glGetTexLevelParameterfv) fn_glGetTexLevelParameterfv = (void(*)(GLenum, GLint, GLenum, GLfloat*))VFLGLLookup("glGetTexLevelParameterfv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexLevelParameterfv) fn_glGetTexLevelParameterfv(target, level, pname, params);
}

/* glGetTexLevelParameteriv */
static void (*fn_glGetTexLevelParameteriv)(GLenum, GLint, GLenum, GLint*);
static void disp_glGetTexLevelParameteriv(VFLStubReader *rd) {
    if (!fn_glGetTexLevelParameteriv) fn_glGetTexLevelParameteriv = (void(*)(GLenum, GLint, GLenum, GLint*))VFLGLLookup("glGetTexLevelParameteriv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexLevelParameteriv) fn_glGetTexLevelParameteriv(target, level, pname, params);
}

/* glGetTexParameterIiv */
static void (*fn_glGetTexParameterIiv)(GLenum, GLenum, GLint*);
static void disp_glGetTexParameterIiv(VFLStubReader *rd) {
    if (!fn_glGetTexParameterIiv) fn_glGetTexParameterIiv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetTexParameterIiv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexParameterIiv) fn_glGetTexParameterIiv(target, pname, params);
}

/* glGetTexParameterIuiv */
static void (*fn_glGetTexParameterIuiv)(GLenum, GLenum, GLuint*);
static void disp_glGetTexParameterIuiv(VFLStubReader *rd) {
    if (!fn_glGetTexParameterIuiv) fn_glGetTexParameterIuiv = (void(*)(GLenum, GLenum, GLuint*))VFLGLLookup("glGetTexParameterIuiv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLuint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexParameterIuiv) fn_glGetTexParameterIuiv(target, pname, params);
}

/* glGetTexParameterfv */
static void (*fn_glGetTexParameterfv)(GLenum, GLenum, GLfloat*);
static void disp_glGetTexParameterfv(VFLStubReader *rd) {
    if (!fn_glGetTexParameterfv) fn_glGetTexParameterfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glGetTexParameterfv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexParameterfv) fn_glGetTexParameterfv(target, pname, params);
}

/* glGetTexParameteriv */
static void (*fn_glGetTexParameteriv)(GLenum, GLenum, GLint*);
static void disp_glGetTexParameteriv(VFLStubReader *rd) {
    if (!fn_glGetTexParameteriv) fn_glGetTexParameteriv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glGetTexParameteriv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetTexParameteriv) fn_glGetTexParameteriv(target, pname, params);
}

/* glGetTransformFeedbackVarying */
static void (*fn_glGetTransformFeedbackVarying)(GLuint, GLuint, GLsizei, GLsizei*, GLsizei*, GLenum*, GLchar*);
static void disp_glGetTransformFeedbackVarying(VFLStubReader *rd) {
    if (!fn_glGetTransformFeedbackVarying) fn_glGetTransformFeedbackVarying = (void(*)(GLuint, GLuint, GLsizei, GLsizei*, GLsizei*, GLenum*, GLchar*))VFLGLLookup("glGetTransformFeedbackVarying");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLsizei bufSize;
    VFL_READ_SCALAR(rd, &bufSize, sizeof(bufSize));
    GLsizei *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    GLsizei *size = NULL;
    VFL_READ_PTR(rd, (void**)&size);
    GLenum *type = NULL;
    VFL_READ_PTR(rd, (void**)&type);
    GLchar *name = NULL;
    VFL_READ_PTR(rd, (void**)&name);
    if (fn_glGetTransformFeedbackVarying) fn_glGetTransformFeedbackVarying(program, index, bufSize, length, size, type, name);
}

/* glGetUniformBlockIndex */
static GLuint (*fn_glGetUniformBlockIndex)(GLuint, GLchar*);
static void disp_glGetUniformBlockIndex(VFLStubReader *rd) {
    if (!fn_glGetUniformBlockIndex) fn_glGetUniformBlockIndex = (GLuint(*)(GLuint, GLchar*))VFLGLLookup("glGetUniformBlockIndex");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLchar *uniformBlockName = NULL;
    VFL_READ_PTR(rd, (void**)&uniformBlockName);
    if (fn_glGetUniformBlockIndex) { GLuint _r = fn_glGetUniformBlockIndex(program, uniformBlockName); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glGetUniformIndices */
static void (*fn_glGetUniformIndices)(GLuint, GLsizei, GLchar**, GLuint*);
static void disp_glGetUniformIndices(VFLStubReader *rd) {
    if (!fn_glGetUniformIndices) fn_glGetUniformIndices = (void(*)(GLuint, GLsizei, GLchar**, GLuint*))VFLGLLookup("glGetUniformIndices");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLsizei uniformCount;
    VFL_READ_SCALAR(rd, &uniformCount, sizeof(uniformCount));
    GLchar *uniformNames = NULL;
    VFL_READ_PTR(rd, (void**)&uniformNames);
    GLuint *uniformIndices = NULL;
    VFL_READ_PTR(rd, (void**)&uniformIndices);
    if (fn_glGetUniformIndices) fn_glGetUniformIndices(program, uniformCount, uniformNames, uniformIndices);
}

/* glGetUniformLocation */
static GLint (*fn_glGetUniformLocation)(GLuint, GLchar*);
static void disp_glGetUniformLocation(VFLStubReader *rd) {
    if (!fn_glGetUniformLocation) fn_glGetUniformLocation = (GLint(*)(GLuint, GLchar*))VFLGLLookup("glGetUniformLocation");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLchar *name = NULL;
    VFL_READ_PTR(rd, (void**)&name);
    if (fn_glGetUniformLocation) { GLint _r = fn_glGetUniformLocation(program, name); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glGetUniformfv */
static void (*fn_glGetUniformfv)(GLuint, GLint, GLfloat*);
static void disp_glGetUniformfv(VFLStubReader *rd) {
    if (!fn_glGetUniformfv) fn_glGetUniformfv = (void(*)(GLuint, GLint, GLfloat*))VFLGLLookup("glGetUniformfv");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetUniformfv) fn_glGetUniformfv(program, location, params);
}

/* glGetUniformiv */
static void (*fn_glGetUniformiv)(GLuint, GLint, GLint*);
static void disp_glGetUniformiv(VFLStubReader *rd) {
    if (!fn_glGetUniformiv) fn_glGetUniformiv = (void(*)(GLuint, GLint, GLint*))VFLGLLookup("glGetUniformiv");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetUniformiv) fn_glGetUniformiv(program, location, params);
}

/* glGetUniformuiv */
static void (*fn_glGetUniformuiv)(GLuint, GLint, GLuint*);
static void disp_glGetUniformuiv(VFLStubReader *rd) {
    if (!fn_glGetUniformuiv) fn_glGetUniformuiv = (void(*)(GLuint, GLint, GLuint*))VFLGLLookup("glGetUniformuiv");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLuint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetUniformuiv) fn_glGetUniformuiv(program, location, params);
}

/* glGetVertexAttribIiv */
static void (*fn_glGetVertexAttribIiv)(GLuint, GLenum, GLint*);
static void disp_glGetVertexAttribIiv(VFLStubReader *rd) {
    if (!fn_glGetVertexAttribIiv) fn_glGetVertexAttribIiv = (void(*)(GLuint, GLenum, GLint*))VFLGLLookup("glGetVertexAttribIiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetVertexAttribIiv) fn_glGetVertexAttribIiv(index, pname, params);
}

/* glGetVertexAttribIuiv */
static void (*fn_glGetVertexAttribIuiv)(GLuint, GLenum, GLuint*);
static void disp_glGetVertexAttribIuiv(VFLStubReader *rd) {
    if (!fn_glGetVertexAttribIuiv) fn_glGetVertexAttribIuiv = (void(*)(GLuint, GLenum, GLuint*))VFLGLLookup("glGetVertexAttribIuiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLuint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetVertexAttribIuiv) fn_glGetVertexAttribIuiv(index, pname, params);
}

/* glGetVertexAttribPointerv */
static void (*fn_glGetVertexAttribPointerv)(GLuint, GLenum, GLvoid**);
static void disp_glGetVertexAttribPointerv(VFLStubReader *rd) {
    if (!fn_glGetVertexAttribPointerv) fn_glGetVertexAttribPointerv = (void(*)(GLuint, GLenum, GLvoid**))VFLGLLookup("glGetVertexAttribPointerv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glGetVertexAttribPointerv) fn_glGetVertexAttribPointerv(index, pname, pointer);
}

/* glGetVertexAttribdv */
static void (*fn_glGetVertexAttribdv)(GLuint, GLenum, GLdouble*);
static void disp_glGetVertexAttribdv(VFLStubReader *rd) {
    if (!fn_glGetVertexAttribdv) fn_glGetVertexAttribdv = (void(*)(GLuint, GLenum, GLdouble*))VFLGLLookup("glGetVertexAttribdv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLdouble *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetVertexAttribdv) fn_glGetVertexAttribdv(index, pname, params);
}

/* glGetVertexAttribfv */
static void (*fn_glGetVertexAttribfv)(GLuint, GLenum, GLfloat*);
static void disp_glGetVertexAttribfv(VFLStubReader *rd) {
    if (!fn_glGetVertexAttribfv) fn_glGetVertexAttribfv = (void(*)(GLuint, GLenum, GLfloat*))VFLGLLookup("glGetVertexAttribfv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetVertexAttribfv) fn_glGetVertexAttribfv(index, pname, params);
}

/* glGetVertexAttribiv */
static void (*fn_glGetVertexAttribiv)(GLuint, GLenum, GLint*);
static void disp_glGetVertexAttribiv(VFLStubReader *rd) {
    if (!fn_glGetVertexAttribiv) fn_glGetVertexAttribiv = (void(*)(GLuint, GLenum, GLint*))VFLGLLookup("glGetVertexAttribiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glGetVertexAttribiv) fn_glGetVertexAttribiv(index, pname, params);
}

/* glHint */
static void (*fn_glHint)(GLenum, GLenum);
static void disp_glHint(VFLStubReader *rd) {
    if (!fn_glHint) fn_glHint = (void(*)(GLenum, GLenum))VFLGLLookup("glHint");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glHint) fn_glHint(target, mode);
}

/* glIndexMask */
static void (*fn_glIndexMask)(GLuint);
static void disp_glIndexMask(VFLStubReader *rd) {
    if (!fn_glIndexMask) fn_glIndexMask = (void(*)(GLuint))VFLGLLookup("glIndexMask");
    GLuint mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glIndexMask) fn_glIndexMask(mask);
}

/* glIndexPointer */
static void (*fn_glIndexPointer)(GLenum, GLsizei, GLvoid*);
static void disp_glIndexPointer(VFLStubReader *rd) {
    if (!fn_glIndexPointer) fn_glIndexPointer = (void(*)(GLenum, GLsizei, GLvoid*))VFLGLLookup("glIndexPointer");
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glIndexPointer) fn_glIndexPointer(type, stride, pointer);
}

/* glIndexd */
static void (*fn_glIndexd)(GLdouble);
static void disp_glIndexd(VFLStubReader *rd) {
    if (!fn_glIndexd) fn_glIndexd = (void(*)(GLdouble))VFLGLLookup("glIndexd");
    GLdouble c;
    VFL_READ_SCALAR(rd, &c, sizeof(c));
    if (fn_glIndexd) fn_glIndexd(c);
}

/* glIndexdv */
static void (*fn_glIndexdv)(GLdouble*);
static void disp_glIndexdv(VFLStubReader *rd) {
    if (!fn_glIndexdv) fn_glIndexdv = (void(*)(GLdouble*))VFLGLLookup("glIndexdv");
    GLdouble *c = NULL;
    VFL_READ_PTR(rd, (void**)&c);
    if (fn_glIndexdv) fn_glIndexdv(c);
}

/* glIndexf */
static void (*fn_glIndexf)(GLfloat);
static void disp_glIndexf(VFLStubReader *rd) {
    if (!fn_glIndexf) fn_glIndexf = (void(*)(GLfloat))VFLGLLookup("glIndexf");
    GLfloat c;
    VFL_READ_SCALAR(rd, &c, sizeof(c));
    if (fn_glIndexf) fn_glIndexf(c);
}

/* glIndexfv */
static void (*fn_glIndexfv)(GLfloat*);
static void disp_glIndexfv(VFLStubReader *rd) {
    if (!fn_glIndexfv) fn_glIndexfv = (void(*)(GLfloat*))VFLGLLookup("glIndexfv");
    GLfloat *c = NULL;
    VFL_READ_PTR(rd, (void**)&c);
    if (fn_glIndexfv) fn_glIndexfv(c);
}

/* glIndexi */
static void (*fn_glIndexi)(GLint);
static void disp_glIndexi(VFLStubReader *rd) {
    if (!fn_glIndexi) fn_glIndexi = (void(*)(GLint))VFLGLLookup("glIndexi");
    GLint c;
    VFL_READ_SCALAR(rd, &c, sizeof(c));
    if (fn_glIndexi) fn_glIndexi(c);
}

/* glIndexiv */
static void (*fn_glIndexiv)(GLint*);
static void disp_glIndexiv(VFLStubReader *rd) {
    if (!fn_glIndexiv) fn_glIndexiv = (void(*)(GLint*))VFLGLLookup("glIndexiv");
    GLint *c = NULL;
    VFL_READ_PTR(rd, (void**)&c);
    if (fn_glIndexiv) fn_glIndexiv(c);
}

/* glIndexs */
static void (*fn_glIndexs)(GLshort);
static void disp_glIndexs(VFLStubReader *rd) {
    if (!fn_glIndexs) fn_glIndexs = (void(*)(GLshort))VFLGLLookup("glIndexs");
    GLshort c;
    VFL_READ_SCALAR(rd, &c, sizeof(c));
    if (fn_glIndexs) fn_glIndexs(c);
}

/* glIndexsv */
static void (*fn_glIndexsv)(GLshort*);
static void disp_glIndexsv(VFLStubReader *rd) {
    if (!fn_glIndexsv) fn_glIndexsv = (void(*)(GLshort*))VFLGLLookup("glIndexsv");
    GLshort *c = NULL;
    VFL_READ_PTR(rd, (void**)&c);
    if (fn_glIndexsv) fn_glIndexsv(c);
}

/* glIndexub */
static void (*fn_glIndexub)(GLubyte);
static void disp_glIndexub(VFLStubReader *rd) {
    if (!fn_glIndexub) fn_glIndexub = (void(*)(GLubyte))VFLGLLookup("glIndexub");
    GLubyte c;
    VFL_READ_SCALAR(rd, &c, sizeof(c));
    if (fn_glIndexub) fn_glIndexub(c);
}

/* glIndexubv */
static void (*fn_glIndexubv)(GLubyte*);
static void disp_glIndexubv(VFLStubReader *rd) {
    if (!fn_glIndexubv) fn_glIndexubv = (void(*)(GLubyte*))VFLGLLookup("glIndexubv");
    GLubyte *c = NULL;
    VFL_READ_PTR(rd, (void**)&c);
    if (fn_glIndexubv) fn_glIndexubv(c);
}

/* glInitNames */
static void (*fn_glInitNames)(void);
static void disp_glInitNames(VFLStubReader *rd) {
    if (!fn_glInitNames) fn_glInitNames = (void(*)(void))VFLGLLookup("glInitNames");
    if (fn_glInitNames) fn_glInitNames();
}

/* glInterleavedArrays */
static void (*fn_glInterleavedArrays)(GLenum, GLsizei, GLvoid*);
static void disp_glInterleavedArrays(VFLStubReader *rd) {
    if (!fn_glInterleavedArrays) fn_glInterleavedArrays = (void(*)(GLenum, GLsizei, GLvoid*))VFLGLLookup("glInterleavedArrays");
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glInterleavedArrays) fn_glInterleavedArrays(format, stride, pointer);
}

/* glIsBuffer */
static GLboolean (*fn_glIsBuffer)(GLuint);
static void disp_glIsBuffer(VFLStubReader *rd) {
    if (!fn_glIsBuffer) fn_glIsBuffer = (GLboolean(*)(GLuint))VFLGLLookup("glIsBuffer");
    GLuint buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    if (fn_glIsBuffer) { GLboolean _r = fn_glIsBuffer(buffer); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsEnabled */
static GLboolean (*fn_glIsEnabled)(GLenum);
static void disp_glIsEnabled(VFLStubReader *rd) {
    if (!fn_glIsEnabled) fn_glIsEnabled = (GLboolean(*)(GLenum))VFLGLLookup("glIsEnabled");
    GLenum cap;
    VFL_READ_SCALAR(rd, &cap, sizeof(cap));
    if (fn_glIsEnabled) { GLboolean _r = fn_glIsEnabled(cap); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsEnabledi */
static GLboolean (*fn_glIsEnabledi)(GLenum, GLuint);
static void disp_glIsEnabledi(VFLStubReader *rd) {
    if (!fn_glIsEnabledi) fn_glIsEnabledi = (GLboolean(*)(GLenum, GLuint))VFLGLLookup("glIsEnabledi");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    if (fn_glIsEnabledi) { GLboolean _r = fn_glIsEnabledi(target, index); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsFramebuffer */
static GLboolean (*fn_glIsFramebuffer)(GLuint);
static void disp_glIsFramebuffer(VFLStubReader *rd) {
    if (!fn_glIsFramebuffer) fn_glIsFramebuffer = (GLboolean(*)(GLuint))VFLGLLookup("glIsFramebuffer");
    GLuint framebuffer;
    VFL_READ_SCALAR(rd, &framebuffer, sizeof(framebuffer));
    if (fn_glIsFramebuffer) { GLboolean _r = fn_glIsFramebuffer(framebuffer); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsList */
static GLboolean (*fn_glIsList)(GLuint);
static void disp_glIsList(VFLStubReader *rd) {
    if (!fn_glIsList) fn_glIsList = (GLboolean(*)(GLuint))VFLGLLookup("glIsList");
    GLuint list;
    VFL_READ_SCALAR(rd, &list, sizeof(list));
    if (fn_glIsList) { GLboolean _r = fn_glIsList(list); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsProgram */
static GLboolean (*fn_glIsProgram)(GLuint);
static void disp_glIsProgram(VFLStubReader *rd) {
    if (!fn_glIsProgram) fn_glIsProgram = (GLboolean(*)(GLuint))VFLGLLookup("glIsProgram");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    if (fn_glIsProgram) { GLboolean _r = fn_glIsProgram(program); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsQuery */
static GLboolean (*fn_glIsQuery)(GLuint);
static void disp_glIsQuery(VFLStubReader *rd) {
    if (!fn_glIsQuery) fn_glIsQuery = (GLboolean(*)(GLuint))VFLGLLookup("glIsQuery");
    GLuint id;
    VFL_READ_SCALAR(rd, &id, sizeof(id));
    if (fn_glIsQuery) { GLboolean _r = fn_glIsQuery(id); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsRenderbuffer */
static GLboolean (*fn_glIsRenderbuffer)(GLuint);
static void disp_glIsRenderbuffer(VFLStubReader *rd) {
    if (!fn_glIsRenderbuffer) fn_glIsRenderbuffer = (GLboolean(*)(GLuint))VFLGLLookup("glIsRenderbuffer");
    GLuint renderbuffer;
    VFL_READ_SCALAR(rd, &renderbuffer, sizeof(renderbuffer));
    if (fn_glIsRenderbuffer) { GLboolean _r = fn_glIsRenderbuffer(renderbuffer); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsShader */
static GLboolean (*fn_glIsShader)(GLuint);
static void disp_glIsShader(VFLStubReader *rd) {
    if (!fn_glIsShader) fn_glIsShader = (GLboolean(*)(GLuint))VFLGLLookup("glIsShader");
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    if (fn_glIsShader) { GLboolean _r = fn_glIsShader(shader); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsSync */
static GLboolean (*fn_glIsSync)(GLsync);
static void disp_glIsSync(VFLStubReader *rd) {
    if (!fn_glIsSync) fn_glIsSync = (GLboolean(*)(GLsync))VFLGLLookup("glIsSync");
    GLsync sync;
    VFL_READ_SCALAR(rd, &sync, sizeof(sync));
    if (fn_glIsSync) { GLboolean _r = fn_glIsSync(sync); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsTexture */
static GLboolean (*fn_glIsTexture)(GLuint);
static void disp_glIsTexture(VFLStubReader *rd) {
    if (!fn_glIsTexture) fn_glIsTexture = (GLboolean(*)(GLuint))VFLGLLookup("glIsTexture");
    GLuint texture;
    VFL_READ_SCALAR(rd, &texture, sizeof(texture));
    if (fn_glIsTexture) { GLboolean _r = fn_glIsTexture(texture); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glIsVertexArray */
static GLboolean (*fn_glIsVertexArray)(GLuint);
static void disp_glIsVertexArray(VFLStubReader *rd) {
    if (!fn_glIsVertexArray) fn_glIsVertexArray = (GLboolean(*)(GLuint))VFLGLLookup("glIsVertexArray");
    GLuint array;
    VFL_READ_SCALAR(rd, &array, sizeof(array));
    if (fn_glIsVertexArray) { GLboolean _r = fn_glIsVertexArray(array); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glLightModelf */
static void (*fn_glLightModelf)(GLenum, GLfloat);
static void disp_glLightModelf(VFLStubReader *rd) {
    if (!fn_glLightModelf) fn_glLightModelf = (void(*)(GLenum, GLfloat))VFLGLLookup("glLightModelf");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glLightModelf) fn_glLightModelf(pname, param);
}

/* glLightModelfv */
static void (*fn_glLightModelfv)(GLenum, GLfloat*);
static void disp_glLightModelfv(VFLStubReader *rd) {
    if (!fn_glLightModelfv) fn_glLightModelfv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glLightModelfv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glLightModelfv) fn_glLightModelfv(pname, params);
}

/* glLightModeli */
static void (*fn_glLightModeli)(GLenum, GLint);
static void disp_glLightModeli(VFLStubReader *rd) {
    if (!fn_glLightModeli) fn_glLightModeli = (void(*)(GLenum, GLint))VFLGLLookup("glLightModeli");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glLightModeli) fn_glLightModeli(pname, param);
}

/* glLightModeliv */
static void (*fn_glLightModeliv)(GLenum, GLint*);
static void disp_glLightModeliv(VFLStubReader *rd) {
    if (!fn_glLightModeliv) fn_glLightModeliv = (void(*)(GLenum, GLint*))VFLGLLookup("glLightModeliv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glLightModeliv) fn_glLightModeliv(pname, params);
}

/* glLightf */
static void (*fn_glLightf)(GLenum, GLenum, GLfloat);
static void disp_glLightf(VFLStubReader *rd) {
    if (!fn_glLightf) fn_glLightf = (void(*)(GLenum, GLenum, GLfloat))VFLGLLookup("glLightf");
    GLenum light;
    VFL_READ_SCALAR(rd, &light, sizeof(light));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glLightf) fn_glLightf(light, pname, param);
}

/* glLightfv */
static void (*fn_glLightfv)(GLenum, GLenum, GLfloat*);
static void disp_glLightfv(VFLStubReader *rd) {
    if (!fn_glLightfv) fn_glLightfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glLightfv");
    GLenum light;
    VFL_READ_SCALAR(rd, &light, sizeof(light));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glLightfv) fn_glLightfv(light, pname, params);
}

/* glLighti */
static void (*fn_glLighti)(GLenum, GLenum, GLint);
static void disp_glLighti(VFLStubReader *rd) {
    if (!fn_glLighti) fn_glLighti = (void(*)(GLenum, GLenum, GLint))VFLGLLookup("glLighti");
    GLenum light;
    VFL_READ_SCALAR(rd, &light, sizeof(light));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glLighti) fn_glLighti(light, pname, param);
}

/* glLightiv */
static void (*fn_glLightiv)(GLenum, GLenum, GLint*);
static void disp_glLightiv(VFLStubReader *rd) {
    if (!fn_glLightiv) fn_glLightiv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glLightiv");
    GLenum light;
    VFL_READ_SCALAR(rd, &light, sizeof(light));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glLightiv) fn_glLightiv(light, pname, params);
}

/* glLineStipple */
static void (*fn_glLineStipple)(GLint, GLushort);
static void disp_glLineStipple(VFLStubReader *rd) {
    if (!fn_glLineStipple) fn_glLineStipple = (void(*)(GLint, GLushort))VFLGLLookup("glLineStipple");
    GLint factor;
    VFL_READ_SCALAR(rd, &factor, sizeof(factor));
    GLushort pattern;
    VFL_READ_SCALAR(rd, &pattern, sizeof(pattern));
    if (fn_glLineStipple) fn_glLineStipple(factor, pattern);
}

/* glLineWidth */
static void (*fn_glLineWidth)(GLfloat);
static void disp_glLineWidth(VFLStubReader *rd) {
    if (!fn_glLineWidth) fn_glLineWidth = (void(*)(GLfloat))VFLGLLookup("glLineWidth");
    GLfloat width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    if (fn_glLineWidth) fn_glLineWidth(width);
}

/* glLinkProgram */
static void (*fn_glLinkProgram)(GLuint);
static void disp_glLinkProgram(VFLStubReader *rd) {
    if (!fn_glLinkProgram) fn_glLinkProgram = (void(*)(GLuint))VFLGLLookup("glLinkProgram");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    if (fn_glLinkProgram) fn_glLinkProgram(program);
}

/* glListBase */
static void (*fn_glListBase)(GLuint);
static void disp_glListBase(VFLStubReader *rd) {
    if (!fn_glListBase) fn_glListBase = (void(*)(GLuint))VFLGLLookup("glListBase");
    GLuint base;
    VFL_READ_SCALAR(rd, &base, sizeof(base));
    if (fn_glListBase) fn_glListBase(base);
}

/* glLoadIdentity */
static void (*fn_glLoadIdentity)(void);
static void disp_glLoadIdentity(VFLStubReader *rd) {
    if (!fn_glLoadIdentity) fn_glLoadIdentity = (void(*)(void))VFLGLLookup("glLoadIdentity");
    if (fn_glLoadIdentity) fn_glLoadIdentity();
}

/* glLoadMatrixd */
static void (*fn_glLoadMatrixd)(GLdouble*);
static void disp_glLoadMatrixd(VFLStubReader *rd) {
    if (!fn_glLoadMatrixd) fn_glLoadMatrixd = (void(*)(GLdouble*))VFLGLLookup("glLoadMatrixd");
    GLdouble *m = NULL;
    VFL_READ_PTR(rd, (void**)&m);
    if (fn_glLoadMatrixd) fn_glLoadMatrixd(m);
}

/* glLoadMatrixf */
static void (*fn_glLoadMatrixf)(GLfloat*);
static void disp_glLoadMatrixf(VFLStubReader *rd) {
    if (!fn_glLoadMatrixf) fn_glLoadMatrixf = (void(*)(GLfloat*))VFLGLLookup("glLoadMatrixf");
    GLfloat *m = NULL;
    VFL_READ_PTR(rd, (void**)&m);
    if (fn_glLoadMatrixf) fn_glLoadMatrixf(m);
}

/* glLoadName */
static void (*fn_glLoadName)(GLuint);
static void disp_glLoadName(VFLStubReader *rd) {
    if (!fn_glLoadName) fn_glLoadName = (void(*)(GLuint))VFLGLLookup("glLoadName");
    GLuint name;
    VFL_READ_SCALAR(rd, &name, sizeof(name));
    if (fn_glLoadName) fn_glLoadName(name);
}

/* glLoadTransposeMatrixd */
static void (*fn_glLoadTransposeMatrixd)(GLdouble*);
static void disp_glLoadTransposeMatrixd(VFLStubReader *rd) {
    if (!fn_glLoadTransposeMatrixd) fn_glLoadTransposeMatrixd = (void(*)(GLdouble*))VFLGLLookup("glLoadTransposeMatrixd");
    GLdouble *m = NULL;
    VFL_READ_PTR(rd, (void**)&m);
    if (fn_glLoadTransposeMatrixd) fn_glLoadTransposeMatrixd(m);
}

/* glLoadTransposeMatrixf */
static void (*fn_glLoadTransposeMatrixf)(GLfloat*);
static void disp_glLoadTransposeMatrixf(VFLStubReader *rd) {
    if (!fn_glLoadTransposeMatrixf) fn_glLoadTransposeMatrixf = (void(*)(GLfloat*))VFLGLLookup("glLoadTransposeMatrixf");
    GLfloat *m = NULL;
    VFL_READ_PTR(rd, (void**)&m);
    if (fn_glLoadTransposeMatrixf) fn_glLoadTransposeMatrixf(m);
}

/* glLogicOp */
static void (*fn_glLogicOp)(GLenum);
static void disp_glLogicOp(VFLStubReader *rd) {
    if (!fn_glLogicOp) fn_glLogicOp = (void(*)(GLenum))VFLGLLookup("glLogicOp");
    GLenum opcode;
    VFL_READ_SCALAR(rd, &opcode, sizeof(opcode));
    if (fn_glLogicOp) fn_glLogicOp(opcode);
}

/* glMap1d */
static void (*fn_glMap1d)(GLenum, GLdouble, GLdouble, GLint, GLint, GLdouble*);
static void disp_glMap1d(VFLStubReader *rd) {
    if (!fn_glMap1d) fn_glMap1d = (void(*)(GLenum, GLdouble, GLdouble, GLint, GLint, GLdouble*))VFLGLLookup("glMap1d");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble u1;
    VFL_READ_SCALAR(rd, &u1, sizeof(u1));
    GLdouble u2;
    VFL_READ_SCALAR(rd, &u2, sizeof(u2));
    GLint stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLint order;
    VFL_READ_SCALAR(rd, &order, sizeof(order));
    GLdouble *points = NULL;
    VFL_READ_PTR(rd, (void**)&points);
    if (fn_glMap1d) fn_glMap1d(target, u1, u2, stride, order, points);
}

/* glMap1f */
static void (*fn_glMap1f)(GLenum, GLfloat, GLfloat, GLint, GLint, GLfloat*);
static void disp_glMap1f(VFLStubReader *rd) {
    if (!fn_glMap1f) fn_glMap1f = (void(*)(GLenum, GLfloat, GLfloat, GLint, GLint, GLfloat*))VFLGLLookup("glMap1f");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat u1;
    VFL_READ_SCALAR(rd, &u1, sizeof(u1));
    GLfloat u2;
    VFL_READ_SCALAR(rd, &u2, sizeof(u2));
    GLint stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLint order;
    VFL_READ_SCALAR(rd, &order, sizeof(order));
    GLfloat *points = NULL;
    VFL_READ_PTR(rd, (void**)&points);
    if (fn_glMap1f) fn_glMap1f(target, u1, u2, stride, order, points);
}

/* glMap2d */
static void (*fn_glMap2d)(GLenum, GLdouble, GLdouble, GLint, GLint, GLdouble, GLdouble, GLint, GLint, GLdouble*);
static void disp_glMap2d(VFLStubReader *rd) {
    if (!fn_glMap2d) fn_glMap2d = (void(*)(GLenum, GLdouble, GLdouble, GLint, GLint, GLdouble, GLdouble, GLint, GLint, GLdouble*))VFLGLLookup("glMap2d");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble u1;
    VFL_READ_SCALAR(rd, &u1, sizeof(u1));
    GLdouble u2;
    VFL_READ_SCALAR(rd, &u2, sizeof(u2));
    GLint ustride;
    VFL_READ_SCALAR(rd, &ustride, sizeof(ustride));
    GLint uorder;
    VFL_READ_SCALAR(rd, &uorder, sizeof(uorder));
    GLdouble v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLdouble v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    GLint vstride;
    VFL_READ_SCALAR(rd, &vstride, sizeof(vstride));
    GLint vorder;
    VFL_READ_SCALAR(rd, &vorder, sizeof(vorder));
    GLdouble *points = NULL;
    VFL_READ_PTR(rd, (void**)&points);
    if (fn_glMap2d) fn_glMap2d(target, u1, u2, ustride, uorder, v1, v2, vstride, vorder, points);
}

/* glMap2f */
static void (*fn_glMap2f)(GLenum, GLfloat, GLfloat, GLint, GLint, GLfloat, GLfloat, GLint, GLint, GLfloat*);
static void disp_glMap2f(VFLStubReader *rd) {
    if (!fn_glMap2f) fn_glMap2f = (void(*)(GLenum, GLfloat, GLfloat, GLint, GLint, GLfloat, GLfloat, GLint, GLint, GLfloat*))VFLGLLookup("glMap2f");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat u1;
    VFL_READ_SCALAR(rd, &u1, sizeof(u1));
    GLfloat u2;
    VFL_READ_SCALAR(rd, &u2, sizeof(u2));
    GLint ustride;
    VFL_READ_SCALAR(rd, &ustride, sizeof(ustride));
    GLint uorder;
    VFL_READ_SCALAR(rd, &uorder, sizeof(uorder));
    GLfloat v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLfloat v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    GLint vstride;
    VFL_READ_SCALAR(rd, &vstride, sizeof(vstride));
    GLint vorder;
    VFL_READ_SCALAR(rd, &vorder, sizeof(vorder));
    GLfloat *points = NULL;
    VFL_READ_PTR(rd, (void**)&points);
    if (fn_glMap2f) fn_glMap2f(target, u1, u2, ustride, uorder, v1, v2, vstride, vorder, points);
}

/* glMapBuffer */
static void * (*fn_glMapBuffer)(GLenum, GLenum);
static void disp_glMapBuffer(VFLStubReader *rd) {
    if (!fn_glMapBuffer) fn_glMapBuffer = (void *(*)(GLenum, GLenum))VFLGLLookup("glMapBuffer");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum access;
    VFL_READ_SCALAR(rd, &access, sizeof(access));
    if (fn_glMapBuffer) { void * _r = fn_glMapBuffer(target, access); if (_r) VFL_SET_STRING((const char*)_r); }
}

/* glMapBufferRange */
static void * (*fn_glMapBufferRange)(GLenum, GLintptr, GLsizeiptr, GLbitfield);
static void disp_glMapBufferRange(VFLStubReader *rd) {
    if (!fn_glMapBufferRange) fn_glMapBufferRange = (void *(*)(GLenum, GLintptr, GLsizeiptr, GLbitfield))VFLGLLookup("glMapBufferRange");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLintptr offset;
    VFL_READ_SCALAR(rd, &offset, sizeof(offset));
    GLsizeiptr length;
    VFL_READ_SCALAR(rd, &length, sizeof(length));
    GLbitfield access;
    VFL_READ_SCALAR(rd, &access, sizeof(access));
    if (fn_glMapBufferRange) { void * _r = fn_glMapBufferRange(target, offset, length, access); if (_r) VFL_SET_STRING((const char*)_r); }
}

/* glMapGrid1d */
static void (*fn_glMapGrid1d)(GLint, GLdouble, GLdouble);
static void disp_glMapGrid1d(VFLStubReader *rd) {
    if (!fn_glMapGrid1d) fn_glMapGrid1d = (void(*)(GLint, GLdouble, GLdouble))VFLGLLookup("glMapGrid1d");
    GLint un;
    VFL_READ_SCALAR(rd, &un, sizeof(un));
    GLdouble u1;
    VFL_READ_SCALAR(rd, &u1, sizeof(u1));
    GLdouble u2;
    VFL_READ_SCALAR(rd, &u2, sizeof(u2));
    if (fn_glMapGrid1d) fn_glMapGrid1d(un, u1, u2);
}

/* glMapGrid1f */
static void (*fn_glMapGrid1f)(GLint, GLfloat, GLfloat);
static void disp_glMapGrid1f(VFLStubReader *rd) {
    if (!fn_glMapGrid1f) fn_glMapGrid1f = (void(*)(GLint, GLfloat, GLfloat))VFLGLLookup("glMapGrid1f");
    GLint un;
    VFL_READ_SCALAR(rd, &un, sizeof(un));
    GLfloat u1;
    VFL_READ_SCALAR(rd, &u1, sizeof(u1));
    GLfloat u2;
    VFL_READ_SCALAR(rd, &u2, sizeof(u2));
    if (fn_glMapGrid1f) fn_glMapGrid1f(un, u1, u2);
}

/* glMapGrid2d */
static void (*fn_glMapGrid2d)(GLint, GLdouble, GLdouble, GLint, GLdouble, GLdouble);
static void disp_glMapGrid2d(VFLStubReader *rd) {
    if (!fn_glMapGrid2d) fn_glMapGrid2d = (void(*)(GLint, GLdouble, GLdouble, GLint, GLdouble, GLdouble))VFLGLLookup("glMapGrid2d");
    GLint un;
    VFL_READ_SCALAR(rd, &un, sizeof(un));
    GLdouble u1;
    VFL_READ_SCALAR(rd, &u1, sizeof(u1));
    GLdouble u2;
    VFL_READ_SCALAR(rd, &u2, sizeof(u2));
    GLint vn;
    VFL_READ_SCALAR(rd, &vn, sizeof(vn));
    GLdouble v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLdouble v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    if (fn_glMapGrid2d) fn_glMapGrid2d(un, u1, u2, vn, v1, v2);
}

/* glMapGrid2f */
static void (*fn_glMapGrid2f)(GLint, GLfloat, GLfloat, GLint, GLfloat, GLfloat);
static void disp_glMapGrid2f(VFLStubReader *rd) {
    if (!fn_glMapGrid2f) fn_glMapGrid2f = (void(*)(GLint, GLfloat, GLfloat, GLint, GLfloat, GLfloat))VFLGLLookup("glMapGrid2f");
    GLint un;
    VFL_READ_SCALAR(rd, &un, sizeof(un));
    GLfloat u1;
    VFL_READ_SCALAR(rd, &u1, sizeof(u1));
    GLfloat u2;
    VFL_READ_SCALAR(rd, &u2, sizeof(u2));
    GLint vn;
    VFL_READ_SCALAR(rd, &vn, sizeof(vn));
    GLfloat v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLfloat v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    if (fn_glMapGrid2f) fn_glMapGrid2f(un, u1, u2, vn, v1, v2);
}

/* glMaterialf */
static void (*fn_glMaterialf)(GLenum, GLenum, GLfloat);
static void disp_glMaterialf(VFLStubReader *rd) {
    if (!fn_glMaterialf) fn_glMaterialf = (void(*)(GLenum, GLenum, GLfloat))VFLGLLookup("glMaterialf");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glMaterialf) fn_glMaterialf(face, pname, param);
}

/* glMaterialfv */
static void (*fn_glMaterialfv)(GLenum, GLenum, GLfloat*);
static void disp_glMaterialfv(VFLStubReader *rd) {
    if (!fn_glMaterialfv) fn_glMaterialfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glMaterialfv");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glMaterialfv) fn_glMaterialfv(face, pname, params);
}

/* glMateriali */
static void (*fn_glMateriali)(GLenum, GLenum, GLint);
static void disp_glMateriali(VFLStubReader *rd) {
    if (!fn_glMateriali) fn_glMateriali = (void(*)(GLenum, GLenum, GLint))VFLGLLookup("glMateriali");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glMateriali) fn_glMateriali(face, pname, param);
}

/* glMaterialiv */
static void (*fn_glMaterialiv)(GLenum, GLenum, GLint*);
static void disp_glMaterialiv(VFLStubReader *rd) {
    if (!fn_glMaterialiv) fn_glMaterialiv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glMaterialiv");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glMaterialiv) fn_glMaterialiv(face, pname, params);
}

/* glMatrixMode */
static void (*fn_glMatrixMode)(GLenum);
static void disp_glMatrixMode(VFLStubReader *rd) {
    if (!fn_glMatrixMode) fn_glMatrixMode = (void(*)(GLenum))VFLGLLookup("glMatrixMode");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glMatrixMode) fn_glMatrixMode(mode);
}

/* glMultMatrixd */
static void (*fn_glMultMatrixd)(GLdouble*);
static void disp_glMultMatrixd(VFLStubReader *rd) {
    if (!fn_glMultMatrixd) fn_glMultMatrixd = (void(*)(GLdouble*))VFLGLLookup("glMultMatrixd");
    GLdouble *m = NULL;
    VFL_READ_PTR(rd, (void**)&m);
    if (fn_glMultMatrixd) fn_glMultMatrixd(m);
}

/* glMultMatrixf */
static void (*fn_glMultMatrixf)(GLfloat*);
static void disp_glMultMatrixf(VFLStubReader *rd) {
    if (!fn_glMultMatrixf) fn_glMultMatrixf = (void(*)(GLfloat*))VFLGLLookup("glMultMatrixf");
    GLfloat *m = NULL;
    VFL_READ_PTR(rd, (void**)&m);
    if (fn_glMultMatrixf) fn_glMultMatrixf(m);
}

/* glMultTransposeMatrixd */
static void (*fn_glMultTransposeMatrixd)(GLdouble*);
static void disp_glMultTransposeMatrixd(VFLStubReader *rd) {
    if (!fn_glMultTransposeMatrixd) fn_glMultTransposeMatrixd = (void(*)(GLdouble*))VFLGLLookup("glMultTransposeMatrixd");
    GLdouble *m = NULL;
    VFL_READ_PTR(rd, (void**)&m);
    if (fn_glMultTransposeMatrixd) fn_glMultTransposeMatrixd(m);
}

/* glMultTransposeMatrixf */
static void (*fn_glMultTransposeMatrixf)(GLfloat*);
static void disp_glMultTransposeMatrixf(VFLStubReader *rd) {
    if (!fn_glMultTransposeMatrixf) fn_glMultTransposeMatrixf = (void(*)(GLfloat*))VFLGLLookup("glMultTransposeMatrixf");
    GLfloat *m = NULL;
    VFL_READ_PTR(rd, (void**)&m);
    if (fn_glMultTransposeMatrixf) fn_glMultTransposeMatrixf(m);
}

/* glMultiDrawArrays */
static void (*fn_glMultiDrawArrays)(GLenum, GLint*, GLsizei*, GLsizei);
static void disp_glMultiDrawArrays(VFLStubReader *rd) {
    if (!fn_glMultiDrawArrays) fn_glMultiDrawArrays = (void(*)(GLenum, GLint*, GLsizei*, GLsizei))VFLGLLookup("glMultiDrawArrays");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLint *first = NULL;
    VFL_READ_PTR(rd, (void**)&first);
    GLsizei *count = NULL;
    VFL_READ_PTR(rd, (void**)&count);
    GLsizei drawcount;
    VFL_READ_SCALAR(rd, &drawcount, sizeof(drawcount));
    if (fn_glMultiDrawArrays) fn_glMultiDrawArrays(mode, first, count, drawcount);
}

/* glMultiDrawElements */
static void (*fn_glMultiDrawElements)(GLenum, GLsizei*, GLenum, GLvoid**, GLsizei);
static void disp_glMultiDrawElements(VFLStubReader *rd) {
    if (!fn_glMultiDrawElements) fn_glMultiDrawElements = (void(*)(GLenum, GLsizei*, GLenum, GLvoid**, GLsizei))VFLGLLookup("glMultiDrawElements");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLsizei *count = NULL;
    VFL_READ_PTR(rd, (void**)&count);
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *indices = NULL;
    VFL_READ_PTR(rd, (void**)&indices);
    GLsizei drawcount;
    VFL_READ_SCALAR(rd, &drawcount, sizeof(drawcount));
    if (fn_glMultiDrawElements) fn_glMultiDrawElements(mode, count, type, indices, drawcount);
}

/* glMultiDrawElementsBaseVertex */
static void (*fn_glMultiDrawElementsBaseVertex)(GLenum, GLsizei*, GLenum, GLvoid**, GLsizei, GLint*);
static void disp_glMultiDrawElementsBaseVertex(VFLStubReader *rd) {
    if (!fn_glMultiDrawElementsBaseVertex) fn_glMultiDrawElementsBaseVertex = (void(*)(GLenum, GLsizei*, GLenum, GLvoid**, GLsizei, GLint*))VFLGLLookup("glMultiDrawElementsBaseVertex");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    GLsizei *count = NULL;
    VFL_READ_PTR(rd, (void**)&count);
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *indices = NULL;
    VFL_READ_PTR(rd, (void**)&indices);
    GLsizei drawcount;
    VFL_READ_SCALAR(rd, &drawcount, sizeof(drawcount));
    GLint *basevertex = NULL;
    VFL_READ_PTR(rd, (void**)&basevertex);
    if (fn_glMultiDrawElementsBaseVertex) fn_glMultiDrawElementsBaseVertex(mode, count, type, indices, drawcount, basevertex);
}

/* glMultiTexCoord1d */
static void (*fn_glMultiTexCoord1d)(GLenum, GLdouble);
static void disp_glMultiTexCoord1d(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord1d) fn_glMultiTexCoord1d = (void(*)(GLenum, GLdouble))VFLGLLookup("glMultiTexCoord1d");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glMultiTexCoord1d) fn_glMultiTexCoord1d(target, s);
}

/* glMultiTexCoord1dv */
static void (*fn_glMultiTexCoord1dv)(GLenum, GLdouble*);
static void disp_glMultiTexCoord1dv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord1dv) fn_glMultiTexCoord1dv = (void(*)(GLenum, GLdouble*))VFLGLLookup("glMultiTexCoord1dv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord1dv) fn_glMultiTexCoord1dv(target, v);
}

/* glMultiTexCoord1f */
static void (*fn_glMultiTexCoord1f)(GLenum, GLfloat);
static void disp_glMultiTexCoord1f(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord1f) fn_glMultiTexCoord1f = (void(*)(GLenum, GLfloat))VFLGLLookup("glMultiTexCoord1f");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glMultiTexCoord1f) fn_glMultiTexCoord1f(target, s);
}

/* glMultiTexCoord1fv */
static void (*fn_glMultiTexCoord1fv)(GLenum, GLfloat*);
static void disp_glMultiTexCoord1fv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord1fv) fn_glMultiTexCoord1fv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glMultiTexCoord1fv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord1fv) fn_glMultiTexCoord1fv(target, v);
}

/* glMultiTexCoord1i */
static void (*fn_glMultiTexCoord1i)(GLenum, GLint);
static void disp_glMultiTexCoord1i(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord1i) fn_glMultiTexCoord1i = (void(*)(GLenum, GLint))VFLGLLookup("glMultiTexCoord1i");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glMultiTexCoord1i) fn_glMultiTexCoord1i(target, s);
}

/* glMultiTexCoord1iv */
static void (*fn_glMultiTexCoord1iv)(GLenum, GLint*);
static void disp_glMultiTexCoord1iv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord1iv) fn_glMultiTexCoord1iv = (void(*)(GLenum, GLint*))VFLGLLookup("glMultiTexCoord1iv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord1iv) fn_glMultiTexCoord1iv(target, v);
}

/* glMultiTexCoord1s */
static void (*fn_glMultiTexCoord1s)(GLenum, GLshort);
static void disp_glMultiTexCoord1s(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord1s) fn_glMultiTexCoord1s = (void(*)(GLenum, GLshort))VFLGLLookup("glMultiTexCoord1s");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLshort s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glMultiTexCoord1s) fn_glMultiTexCoord1s(target, s);
}

/* glMultiTexCoord1sv */
static void (*fn_glMultiTexCoord1sv)(GLenum, GLshort*);
static void disp_glMultiTexCoord1sv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord1sv) fn_glMultiTexCoord1sv = (void(*)(GLenum, GLshort*))VFLGLLookup("glMultiTexCoord1sv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord1sv) fn_glMultiTexCoord1sv(target, v);
}

/* glMultiTexCoord2d */
static void (*fn_glMultiTexCoord2d)(GLenum, GLdouble, GLdouble);
static void disp_glMultiTexCoord2d(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord2d) fn_glMultiTexCoord2d = (void(*)(GLenum, GLdouble, GLdouble))VFLGLLookup("glMultiTexCoord2d");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLdouble t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    if (fn_glMultiTexCoord2d) fn_glMultiTexCoord2d(target, s, t);
}

/* glMultiTexCoord2dv */
static void (*fn_glMultiTexCoord2dv)(GLenum, GLdouble*);
static void disp_glMultiTexCoord2dv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord2dv) fn_glMultiTexCoord2dv = (void(*)(GLenum, GLdouble*))VFLGLLookup("glMultiTexCoord2dv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord2dv) fn_glMultiTexCoord2dv(target, v);
}

/* glMultiTexCoord2f */
static void (*fn_glMultiTexCoord2f)(GLenum, GLfloat, GLfloat);
static void disp_glMultiTexCoord2f(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord2f) fn_glMultiTexCoord2f = (void(*)(GLenum, GLfloat, GLfloat))VFLGLLookup("glMultiTexCoord2f");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLfloat t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    if (fn_glMultiTexCoord2f) fn_glMultiTexCoord2f(target, s, t);
}

/* glMultiTexCoord2fv */
static void (*fn_glMultiTexCoord2fv)(GLenum, GLfloat*);
static void disp_glMultiTexCoord2fv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord2fv) fn_glMultiTexCoord2fv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glMultiTexCoord2fv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord2fv) fn_glMultiTexCoord2fv(target, v);
}

/* glMultiTexCoord2i */
static void (*fn_glMultiTexCoord2i)(GLenum, GLint, GLint);
static void disp_glMultiTexCoord2i(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord2i) fn_glMultiTexCoord2i = (void(*)(GLenum, GLint, GLint))VFLGLLookup("glMultiTexCoord2i");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLint t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    if (fn_glMultiTexCoord2i) fn_glMultiTexCoord2i(target, s, t);
}

/* glMultiTexCoord2iv */
static void (*fn_glMultiTexCoord2iv)(GLenum, GLint*);
static void disp_glMultiTexCoord2iv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord2iv) fn_glMultiTexCoord2iv = (void(*)(GLenum, GLint*))VFLGLLookup("glMultiTexCoord2iv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord2iv) fn_glMultiTexCoord2iv(target, v);
}

/* glMultiTexCoord2s */
static void (*fn_glMultiTexCoord2s)(GLenum, GLshort, GLshort);
static void disp_glMultiTexCoord2s(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord2s) fn_glMultiTexCoord2s = (void(*)(GLenum, GLshort, GLshort))VFLGLLookup("glMultiTexCoord2s");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLshort s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLshort t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    if (fn_glMultiTexCoord2s) fn_glMultiTexCoord2s(target, s, t);
}

/* glMultiTexCoord2sv */
static void (*fn_glMultiTexCoord2sv)(GLenum, GLshort*);
static void disp_glMultiTexCoord2sv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord2sv) fn_glMultiTexCoord2sv = (void(*)(GLenum, GLshort*))VFLGLLookup("glMultiTexCoord2sv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord2sv) fn_glMultiTexCoord2sv(target, v);
}

/* glMultiTexCoord3d */
static void (*fn_glMultiTexCoord3d)(GLenum, GLdouble, GLdouble, GLdouble);
static void disp_glMultiTexCoord3d(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord3d) fn_glMultiTexCoord3d = (void(*)(GLenum, GLdouble, GLdouble, GLdouble))VFLGLLookup("glMultiTexCoord3d");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLdouble t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLdouble r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    if (fn_glMultiTexCoord3d) fn_glMultiTexCoord3d(target, s, t, r);
}

/* glMultiTexCoord3dv */
static void (*fn_glMultiTexCoord3dv)(GLenum, GLdouble*);
static void disp_glMultiTexCoord3dv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord3dv) fn_glMultiTexCoord3dv = (void(*)(GLenum, GLdouble*))VFLGLLookup("glMultiTexCoord3dv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord3dv) fn_glMultiTexCoord3dv(target, v);
}

/* glMultiTexCoord3f */
static void (*fn_glMultiTexCoord3f)(GLenum, GLfloat, GLfloat, GLfloat);
static void disp_glMultiTexCoord3f(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord3f) fn_glMultiTexCoord3f = (void(*)(GLenum, GLfloat, GLfloat, GLfloat))VFLGLLookup("glMultiTexCoord3f");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLfloat t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLfloat r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    if (fn_glMultiTexCoord3f) fn_glMultiTexCoord3f(target, s, t, r);
}

/* glMultiTexCoord3fv */
static void (*fn_glMultiTexCoord3fv)(GLenum, GLfloat*);
static void disp_glMultiTexCoord3fv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord3fv) fn_glMultiTexCoord3fv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glMultiTexCoord3fv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord3fv) fn_glMultiTexCoord3fv(target, v);
}

/* glMultiTexCoord3i */
static void (*fn_glMultiTexCoord3i)(GLenum, GLint, GLint, GLint);
static void disp_glMultiTexCoord3i(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord3i) fn_glMultiTexCoord3i = (void(*)(GLenum, GLint, GLint, GLint))VFLGLLookup("glMultiTexCoord3i");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLint t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLint r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    if (fn_glMultiTexCoord3i) fn_glMultiTexCoord3i(target, s, t, r);
}

/* glMultiTexCoord3iv */
static void (*fn_glMultiTexCoord3iv)(GLenum, GLint*);
static void disp_glMultiTexCoord3iv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord3iv) fn_glMultiTexCoord3iv = (void(*)(GLenum, GLint*))VFLGLLookup("glMultiTexCoord3iv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord3iv) fn_glMultiTexCoord3iv(target, v);
}

/* glMultiTexCoord3s */
static void (*fn_glMultiTexCoord3s)(GLenum, GLshort, GLshort, GLshort);
static void disp_glMultiTexCoord3s(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord3s) fn_glMultiTexCoord3s = (void(*)(GLenum, GLshort, GLshort, GLshort))VFLGLLookup("glMultiTexCoord3s");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLshort s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLshort t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLshort r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    if (fn_glMultiTexCoord3s) fn_glMultiTexCoord3s(target, s, t, r);
}

/* glMultiTexCoord3sv */
static void (*fn_glMultiTexCoord3sv)(GLenum, GLshort*);
static void disp_glMultiTexCoord3sv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord3sv) fn_glMultiTexCoord3sv = (void(*)(GLenum, GLshort*))VFLGLLookup("glMultiTexCoord3sv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord3sv) fn_glMultiTexCoord3sv(target, v);
}

/* glMultiTexCoord4d */
static void (*fn_glMultiTexCoord4d)(GLenum, GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glMultiTexCoord4d(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord4d) fn_glMultiTexCoord4d = (void(*)(GLenum, GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glMultiTexCoord4d");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLdouble t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLdouble r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLdouble q;
    VFL_READ_SCALAR(rd, &q, sizeof(q));
    if (fn_glMultiTexCoord4d) fn_glMultiTexCoord4d(target, s, t, r, q);
}

/* glMultiTexCoord4dv */
static void (*fn_glMultiTexCoord4dv)(GLenum, GLdouble*);
static void disp_glMultiTexCoord4dv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord4dv) fn_glMultiTexCoord4dv = (void(*)(GLenum, GLdouble*))VFLGLLookup("glMultiTexCoord4dv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord4dv) fn_glMultiTexCoord4dv(target, v);
}

/* glMultiTexCoord4f */
static void (*fn_glMultiTexCoord4f)(GLenum, GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glMultiTexCoord4f(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord4f) fn_glMultiTexCoord4f = (void(*)(GLenum, GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glMultiTexCoord4f");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLfloat t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLfloat r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLfloat q;
    VFL_READ_SCALAR(rd, &q, sizeof(q));
    if (fn_glMultiTexCoord4f) fn_glMultiTexCoord4f(target, s, t, r, q);
}

/* glMultiTexCoord4fv */
static void (*fn_glMultiTexCoord4fv)(GLenum, GLfloat*);
static void disp_glMultiTexCoord4fv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord4fv) fn_glMultiTexCoord4fv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glMultiTexCoord4fv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord4fv) fn_glMultiTexCoord4fv(target, v);
}

/* glMultiTexCoord4i */
static void (*fn_glMultiTexCoord4i)(GLenum, GLint, GLint, GLint, GLint);
static void disp_glMultiTexCoord4i(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord4i) fn_glMultiTexCoord4i = (void(*)(GLenum, GLint, GLint, GLint, GLint))VFLGLLookup("glMultiTexCoord4i");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLint t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLint r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLint q;
    VFL_READ_SCALAR(rd, &q, sizeof(q));
    if (fn_glMultiTexCoord4i) fn_glMultiTexCoord4i(target, s, t, r, q);
}

/* glMultiTexCoord4iv */
static void (*fn_glMultiTexCoord4iv)(GLenum, GLint*);
static void disp_glMultiTexCoord4iv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord4iv) fn_glMultiTexCoord4iv = (void(*)(GLenum, GLint*))VFLGLLookup("glMultiTexCoord4iv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord4iv) fn_glMultiTexCoord4iv(target, v);
}

/* glMultiTexCoord4s */
static void (*fn_glMultiTexCoord4s)(GLenum, GLshort, GLshort, GLshort, GLshort);
static void disp_glMultiTexCoord4s(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord4s) fn_glMultiTexCoord4s = (void(*)(GLenum, GLshort, GLshort, GLshort, GLshort))VFLGLLookup("glMultiTexCoord4s");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLshort s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLshort t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLshort r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLshort q;
    VFL_READ_SCALAR(rd, &q, sizeof(q));
    if (fn_glMultiTexCoord4s) fn_glMultiTexCoord4s(target, s, t, r, q);
}

/* glMultiTexCoord4sv */
static void (*fn_glMultiTexCoord4sv)(GLenum, GLshort*);
static void disp_glMultiTexCoord4sv(VFLStubReader *rd) {
    if (!fn_glMultiTexCoord4sv) fn_glMultiTexCoord4sv = (void(*)(GLenum, GLshort*))VFLGLLookup("glMultiTexCoord4sv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glMultiTexCoord4sv) fn_glMultiTexCoord4sv(target, v);
}

/* glNewList */
static void (*fn_glNewList)(GLuint, GLenum);
static void disp_glNewList(VFLStubReader *rd) {
    if (!fn_glNewList) fn_glNewList = (void(*)(GLuint, GLenum))VFLGLLookup("glNewList");
    GLuint list;
    VFL_READ_SCALAR(rd, &list, sizeof(list));
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glNewList) fn_glNewList(list, mode);
}

/* glNormal3b */
static void (*fn_glNormal3b)(GLbyte, GLbyte, GLbyte);
static void disp_glNormal3b(VFLStubReader *rd) {
    if (!fn_glNormal3b) fn_glNormal3b = (void(*)(GLbyte, GLbyte, GLbyte))VFLGLLookup("glNormal3b");
    GLbyte nx;
    VFL_READ_SCALAR(rd, &nx, sizeof(nx));
    GLbyte ny;
    VFL_READ_SCALAR(rd, &ny, sizeof(ny));
    GLbyte nz;
    VFL_READ_SCALAR(rd, &nz, sizeof(nz));
    if (fn_glNormal3b) fn_glNormal3b(nx, ny, nz);
}

/* glNormal3bv */
static void (*fn_glNormal3bv)(GLbyte*);
static void disp_glNormal3bv(VFLStubReader *rd) {
    if (!fn_glNormal3bv) fn_glNormal3bv = (void(*)(GLbyte*))VFLGLLookup("glNormal3bv");
    GLbyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glNormal3bv) fn_glNormal3bv(v);
}

/* glNormal3d */
static void (*fn_glNormal3d)(GLdouble, GLdouble, GLdouble);
static void disp_glNormal3d(VFLStubReader *rd) {
    if (!fn_glNormal3d) fn_glNormal3d = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glNormal3d");
    GLdouble nx;
    VFL_READ_SCALAR(rd, &nx, sizeof(nx));
    GLdouble ny;
    VFL_READ_SCALAR(rd, &ny, sizeof(ny));
    GLdouble nz;
    VFL_READ_SCALAR(rd, &nz, sizeof(nz));
    if (fn_glNormal3d) fn_glNormal3d(nx, ny, nz);
}

/* glNormal3dv */
static void (*fn_glNormal3dv)(GLdouble*);
static void disp_glNormal3dv(VFLStubReader *rd) {
    if (!fn_glNormal3dv) fn_glNormal3dv = (void(*)(GLdouble*))VFLGLLookup("glNormal3dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glNormal3dv) fn_glNormal3dv(v);
}

/* glNormal3f */
static void (*fn_glNormal3f)(GLfloat, GLfloat, GLfloat);
static void disp_glNormal3f(VFLStubReader *rd) {
    if (!fn_glNormal3f) fn_glNormal3f = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glNormal3f");
    GLfloat nx;
    VFL_READ_SCALAR(rd, &nx, sizeof(nx));
    GLfloat ny;
    VFL_READ_SCALAR(rd, &ny, sizeof(ny));
    GLfloat nz;
    VFL_READ_SCALAR(rd, &nz, sizeof(nz));
    if (fn_glNormal3f) fn_glNormal3f(nx, ny, nz);
}

/* glNormal3fv */
static void (*fn_glNormal3fv)(GLfloat*);
static void disp_glNormal3fv(VFLStubReader *rd) {
    if (!fn_glNormal3fv) fn_glNormal3fv = (void(*)(GLfloat*))VFLGLLookup("glNormal3fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glNormal3fv) fn_glNormal3fv(v);
}

/* glNormal3i */
static void (*fn_glNormal3i)(GLint, GLint, GLint);
static void disp_glNormal3i(VFLStubReader *rd) {
    if (!fn_glNormal3i) fn_glNormal3i = (void(*)(GLint, GLint, GLint))VFLGLLookup("glNormal3i");
    GLint nx;
    VFL_READ_SCALAR(rd, &nx, sizeof(nx));
    GLint ny;
    VFL_READ_SCALAR(rd, &ny, sizeof(ny));
    GLint nz;
    VFL_READ_SCALAR(rd, &nz, sizeof(nz));
    if (fn_glNormal3i) fn_glNormal3i(nx, ny, nz);
}

/* glNormal3iv */
static void (*fn_glNormal3iv)(GLint*);
static void disp_glNormal3iv(VFLStubReader *rd) {
    if (!fn_glNormal3iv) fn_glNormal3iv = (void(*)(GLint*))VFLGLLookup("glNormal3iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glNormal3iv) fn_glNormal3iv(v);
}

/* glNormal3s */
static void (*fn_glNormal3s)(GLshort, GLshort, GLshort);
static void disp_glNormal3s(VFLStubReader *rd) {
    if (!fn_glNormal3s) fn_glNormal3s = (void(*)(GLshort, GLshort, GLshort))VFLGLLookup("glNormal3s");
    GLshort nx;
    VFL_READ_SCALAR(rd, &nx, sizeof(nx));
    GLshort ny;
    VFL_READ_SCALAR(rd, &ny, sizeof(ny));
    GLshort nz;
    VFL_READ_SCALAR(rd, &nz, sizeof(nz));
    if (fn_glNormal3s) fn_glNormal3s(nx, ny, nz);
}

/* glNormal3sv */
static void (*fn_glNormal3sv)(GLshort*);
static void disp_glNormal3sv(VFLStubReader *rd) {
    if (!fn_glNormal3sv) fn_glNormal3sv = (void(*)(GLshort*))VFLGLLookup("glNormal3sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glNormal3sv) fn_glNormal3sv(v);
}

/* glNormalPointer */
static void (*fn_glNormalPointer)(GLenum, GLsizei, GLvoid*);
static void disp_glNormalPointer(VFLStubReader *rd) {
    if (!fn_glNormalPointer) fn_glNormalPointer = (void(*)(GLenum, GLsizei, GLvoid*))VFLGLLookup("glNormalPointer");
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glNormalPointer) fn_glNormalPointer(type, stride, pointer);
}

/* glOrtho */
static void (*fn_glOrtho)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glOrtho(VFLStubReader *rd) {
    if (!fn_glOrtho) fn_glOrtho = (void(*)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glOrtho");
    GLdouble left;
    VFL_READ_SCALAR(rd, &left, sizeof(left));
    GLdouble right;
    VFL_READ_SCALAR(rd, &right, sizeof(right));
    GLdouble bottom;
    VFL_READ_SCALAR(rd, &bottom, sizeof(bottom));
    GLdouble top;
    VFL_READ_SCALAR(rd, &top, sizeof(top));
    GLdouble zNear;
    VFL_READ_SCALAR(rd, &zNear, sizeof(zNear));
    GLdouble zFar;
    VFL_READ_SCALAR(rd, &zFar, sizeof(zFar));
    if (fn_glOrtho) fn_glOrtho(left, right, bottom, top, zNear, zFar);
}

/* glPassThrough */
static void (*fn_glPassThrough)(GLfloat);
static void disp_glPassThrough(VFLStubReader *rd) {
    if (!fn_glPassThrough) fn_glPassThrough = (void(*)(GLfloat))VFLGLLookup("glPassThrough");
    GLfloat token;
    VFL_READ_SCALAR(rd, &token, sizeof(token));
    if (fn_glPassThrough) fn_glPassThrough(token);
}

/* glPixelMapfv */
static void (*fn_glPixelMapfv)(GLenum, GLsizei, GLfloat*);
static void disp_glPixelMapfv(VFLStubReader *rd) {
    if (!fn_glPixelMapfv) fn_glPixelMapfv = (void(*)(GLenum, GLsizei, GLfloat*))VFLGLLookup("glPixelMapfv");
    GLenum map;
    VFL_READ_SCALAR(rd, &map, sizeof(map));
    GLsizei mapsize;
    VFL_READ_SCALAR(rd, &mapsize, sizeof(mapsize));
    GLfloat *values = NULL;
    VFL_READ_PTR(rd, (void**)&values);
    if (fn_glPixelMapfv) fn_glPixelMapfv(map, mapsize, values);
}

/* glPixelMapuiv */
static void (*fn_glPixelMapuiv)(GLenum, GLsizei, GLuint*);
static void disp_glPixelMapuiv(VFLStubReader *rd) {
    if (!fn_glPixelMapuiv) fn_glPixelMapuiv = (void(*)(GLenum, GLsizei, GLuint*))VFLGLLookup("glPixelMapuiv");
    GLenum map;
    VFL_READ_SCALAR(rd, &map, sizeof(map));
    GLsizei mapsize;
    VFL_READ_SCALAR(rd, &mapsize, sizeof(mapsize));
    GLuint *values = NULL;
    VFL_READ_PTR(rd, (void**)&values);
    if (fn_glPixelMapuiv) fn_glPixelMapuiv(map, mapsize, values);
}

/* glPixelMapusv */
static void (*fn_glPixelMapusv)(GLenum, GLsizei, GLushort*);
static void disp_glPixelMapusv(VFLStubReader *rd) {
    if (!fn_glPixelMapusv) fn_glPixelMapusv = (void(*)(GLenum, GLsizei, GLushort*))VFLGLLookup("glPixelMapusv");
    GLenum map;
    VFL_READ_SCALAR(rd, &map, sizeof(map));
    GLsizei mapsize;
    VFL_READ_SCALAR(rd, &mapsize, sizeof(mapsize));
    GLushort *values = NULL;
    VFL_READ_PTR(rd, (void**)&values);
    if (fn_glPixelMapusv) fn_glPixelMapusv(map, mapsize, values);
}

/* glPixelStoref */
static void (*fn_glPixelStoref)(GLenum, GLfloat);
static void disp_glPixelStoref(VFLStubReader *rd) {
    if (!fn_glPixelStoref) fn_glPixelStoref = (void(*)(GLenum, GLfloat))VFLGLLookup("glPixelStoref");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glPixelStoref) fn_glPixelStoref(pname, param);
}

/* glPixelStorei */
static void (*fn_glPixelStorei)(GLenum, GLint);
static void disp_glPixelStorei(VFLStubReader *rd) {
    if (!fn_glPixelStorei) fn_glPixelStorei = (void(*)(GLenum, GLint))VFLGLLookup("glPixelStorei");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glPixelStorei) fn_glPixelStorei(pname, param);
}

/* glPixelTransferf */
static void (*fn_glPixelTransferf)(GLenum, GLfloat);
static void disp_glPixelTransferf(VFLStubReader *rd) {
    if (!fn_glPixelTransferf) fn_glPixelTransferf = (void(*)(GLenum, GLfloat))VFLGLLookup("glPixelTransferf");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glPixelTransferf) fn_glPixelTransferf(pname, param);
}

/* glPixelTransferi */
static void (*fn_glPixelTransferi)(GLenum, GLint);
static void disp_glPixelTransferi(VFLStubReader *rd) {
    if (!fn_glPixelTransferi) fn_glPixelTransferi = (void(*)(GLenum, GLint))VFLGLLookup("glPixelTransferi");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glPixelTransferi) fn_glPixelTransferi(pname, param);
}

/* glPixelZoom */
static void (*fn_glPixelZoom)(GLfloat, GLfloat);
static void disp_glPixelZoom(VFLStubReader *rd) {
    if (!fn_glPixelZoom) fn_glPixelZoom = (void(*)(GLfloat, GLfloat))VFLGLLookup("glPixelZoom");
    GLfloat xfactor;
    VFL_READ_SCALAR(rd, &xfactor, sizeof(xfactor));
    GLfloat yfactor;
    VFL_READ_SCALAR(rd, &yfactor, sizeof(yfactor));
    if (fn_glPixelZoom) fn_glPixelZoom(xfactor, yfactor);
}

/* glPointParameterf */
static void (*fn_glPointParameterf)(GLenum, GLfloat);
static void disp_glPointParameterf(VFLStubReader *rd) {
    if (!fn_glPointParameterf) fn_glPointParameterf = (void(*)(GLenum, GLfloat))VFLGLLookup("glPointParameterf");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glPointParameterf) fn_glPointParameterf(pname, param);
}

/* glPointParameterfv */
static void (*fn_glPointParameterfv)(GLenum, GLfloat*);
static void disp_glPointParameterfv(VFLStubReader *rd) {
    if (!fn_glPointParameterfv) fn_glPointParameterfv = (void(*)(GLenum, GLfloat*))VFLGLLookup("glPointParameterfv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glPointParameterfv) fn_glPointParameterfv(pname, params);
}

/* glPointParameteri */
static void (*fn_glPointParameteri)(GLenum, GLint);
static void disp_glPointParameteri(VFLStubReader *rd) {
    if (!fn_glPointParameteri) fn_glPointParameteri = (void(*)(GLenum, GLint))VFLGLLookup("glPointParameteri");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glPointParameteri) fn_glPointParameteri(pname, param);
}

/* glPointParameteriv */
static void (*fn_glPointParameteriv)(GLenum, GLint*);
static void disp_glPointParameteriv(VFLStubReader *rd) {
    if (!fn_glPointParameteriv) fn_glPointParameteriv = (void(*)(GLenum, GLint*))VFLGLLookup("glPointParameteriv");
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glPointParameteriv) fn_glPointParameteriv(pname, params);
}

/* glPointSize */
static void (*fn_glPointSize)(GLfloat);
static void disp_glPointSize(VFLStubReader *rd) {
    if (!fn_glPointSize) fn_glPointSize = (void(*)(GLfloat))VFLGLLookup("glPointSize");
    GLfloat size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    if (fn_glPointSize) fn_glPointSize(size);
}

/* glPolygonMode */
static void (*fn_glPolygonMode)(GLenum, GLenum);
static void disp_glPolygonMode(VFLStubReader *rd) {
    if (!fn_glPolygonMode) fn_glPolygonMode = (void(*)(GLenum, GLenum))VFLGLLookup("glPolygonMode");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glPolygonMode) fn_glPolygonMode(face, mode);
}

/* glPolygonOffset */
static void (*fn_glPolygonOffset)(GLfloat, GLfloat);
static void disp_glPolygonOffset(VFLStubReader *rd) {
    if (!fn_glPolygonOffset) fn_glPolygonOffset = (void(*)(GLfloat, GLfloat))VFLGLLookup("glPolygonOffset");
    GLfloat factor;
    VFL_READ_SCALAR(rd, &factor, sizeof(factor));
    GLfloat units;
    VFL_READ_SCALAR(rd, &units, sizeof(units));
    if (fn_glPolygonOffset) fn_glPolygonOffset(factor, units);
}

/* glPolygonStipple */
static void (*fn_glPolygonStipple)(GLubyte*);
static void disp_glPolygonStipple(VFLStubReader *rd) {
    if (!fn_glPolygonStipple) fn_glPolygonStipple = (void(*)(GLubyte*))VFLGLLookup("glPolygonStipple");
    GLubyte *mask = NULL;
    VFL_READ_PTR(rd, (void**)&mask);
    if (fn_glPolygonStipple) fn_glPolygonStipple(mask);
}

/* glPopAttrib */
static void (*fn_glPopAttrib)(void);
static void disp_glPopAttrib(VFLStubReader *rd) {
    if (!fn_glPopAttrib) fn_glPopAttrib = (void(*)(void))VFLGLLookup("glPopAttrib");
    if (fn_glPopAttrib) fn_glPopAttrib();
}

/* glPopClientAttrib */
static void (*fn_glPopClientAttrib)(void);
static void disp_glPopClientAttrib(VFLStubReader *rd) {
    if (!fn_glPopClientAttrib) fn_glPopClientAttrib = (void(*)(void))VFLGLLookup("glPopClientAttrib");
    if (fn_glPopClientAttrib) fn_glPopClientAttrib();
}

/* glPopMatrix */
static void (*fn_glPopMatrix)(void);
static void disp_glPopMatrix(VFLStubReader *rd) {
    if (!fn_glPopMatrix) fn_glPopMatrix = (void(*)(void))VFLGLLookup("glPopMatrix");
    if (fn_glPopMatrix) fn_glPopMatrix();
}

/* glPopName */
static void (*fn_glPopName)(void);
static void disp_glPopName(VFLStubReader *rd) {
    if (!fn_glPopName) fn_glPopName = (void(*)(void))VFLGLLookup("glPopName");
    if (fn_glPopName) fn_glPopName();
}

/* glPrimitiveRestartIndex */
static void (*fn_glPrimitiveRestartIndex)(GLuint);
static void disp_glPrimitiveRestartIndex(VFLStubReader *rd) {
    if (!fn_glPrimitiveRestartIndex) fn_glPrimitiveRestartIndex = (void(*)(GLuint))VFLGLLookup("glPrimitiveRestartIndex");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    if (fn_glPrimitiveRestartIndex) fn_glPrimitiveRestartIndex(index);
}

/* glPrioritizeTextures */
static void (*fn_glPrioritizeTextures)(GLsizei, GLuint*, GLfloat*);
static void disp_glPrioritizeTextures(VFLStubReader *rd) {
    if (!fn_glPrioritizeTextures) fn_glPrioritizeTextures = (void(*)(GLsizei, GLuint*, GLfloat*))VFLGLLookup("glPrioritizeTextures");
    GLsizei n;
    VFL_READ_SCALAR(rd, &n, sizeof(n));
    GLuint *textures = NULL;
    VFL_READ_PTR(rd, (void**)&textures);
    GLfloat *priorities = NULL;
    VFL_READ_PTR(rd, (void**)&priorities);
    if (fn_glPrioritizeTextures) fn_glPrioritizeTextures(n, textures, priorities);
}

/* glProvokingVertex */
static void (*fn_glProvokingVertex)(GLenum);
static void disp_glProvokingVertex(VFLStubReader *rd) {
    if (!fn_glProvokingVertex) fn_glProvokingVertex = (void(*)(GLenum))VFLGLLookup("glProvokingVertex");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glProvokingVertex) fn_glProvokingVertex(mode);
}

/* glPushAttrib */
static void (*fn_glPushAttrib)(GLbitfield);
static void disp_glPushAttrib(VFLStubReader *rd) {
    if (!fn_glPushAttrib) fn_glPushAttrib = (void(*)(GLbitfield))VFLGLLookup("glPushAttrib");
    GLbitfield mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glPushAttrib) fn_glPushAttrib(mask);
}

/* glPushClientAttrib */
static void (*fn_glPushClientAttrib)(GLbitfield);
static void disp_glPushClientAttrib(VFLStubReader *rd) {
    if (!fn_glPushClientAttrib) fn_glPushClientAttrib = (void(*)(GLbitfield))VFLGLLookup("glPushClientAttrib");
    GLbitfield mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glPushClientAttrib) fn_glPushClientAttrib(mask);
}

/* glPushMatrix */
static void (*fn_glPushMatrix)(void);
static void disp_glPushMatrix(VFLStubReader *rd) {
    if (!fn_glPushMatrix) fn_glPushMatrix = (void(*)(void))VFLGLLookup("glPushMatrix");
    if (fn_glPushMatrix) fn_glPushMatrix();
}

/* glPushName */
static void (*fn_glPushName)(GLuint);
static void disp_glPushName(VFLStubReader *rd) {
    if (!fn_glPushName) fn_glPushName = (void(*)(GLuint))VFLGLLookup("glPushName");
    GLuint name;
    VFL_READ_SCALAR(rd, &name, sizeof(name));
    if (fn_glPushName) fn_glPushName(name);
}

/* glRasterPos2d */
static void (*fn_glRasterPos2d)(GLdouble, GLdouble);
static void disp_glRasterPos2d(VFLStubReader *rd) {
    if (!fn_glRasterPos2d) fn_glRasterPos2d = (void(*)(GLdouble, GLdouble))VFLGLLookup("glRasterPos2d");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glRasterPos2d) fn_glRasterPos2d(x, y);
}

/* glRasterPos2dv */
static void (*fn_glRasterPos2dv)(GLdouble*);
static void disp_glRasterPos2dv(VFLStubReader *rd) {
    if (!fn_glRasterPos2dv) fn_glRasterPos2dv = (void(*)(GLdouble*))VFLGLLookup("glRasterPos2dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos2dv) fn_glRasterPos2dv(v);
}

/* glRasterPos2f */
static void (*fn_glRasterPos2f)(GLfloat, GLfloat);
static void disp_glRasterPos2f(VFLStubReader *rd) {
    if (!fn_glRasterPos2f) fn_glRasterPos2f = (void(*)(GLfloat, GLfloat))VFLGLLookup("glRasterPos2f");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glRasterPos2f) fn_glRasterPos2f(x, y);
}

/* glRasterPos2fv */
static void (*fn_glRasterPos2fv)(GLfloat*);
static void disp_glRasterPos2fv(VFLStubReader *rd) {
    if (!fn_glRasterPos2fv) fn_glRasterPos2fv = (void(*)(GLfloat*))VFLGLLookup("glRasterPos2fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos2fv) fn_glRasterPos2fv(v);
}

/* glRasterPos2i */
static void (*fn_glRasterPos2i)(GLint, GLint);
static void disp_glRasterPos2i(VFLStubReader *rd) {
    if (!fn_glRasterPos2i) fn_glRasterPos2i = (void(*)(GLint, GLint))VFLGLLookup("glRasterPos2i");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glRasterPos2i) fn_glRasterPos2i(x, y);
}

/* glRasterPos2iv */
static void (*fn_glRasterPos2iv)(GLint*);
static void disp_glRasterPos2iv(VFLStubReader *rd) {
    if (!fn_glRasterPos2iv) fn_glRasterPos2iv = (void(*)(GLint*))VFLGLLookup("glRasterPos2iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos2iv) fn_glRasterPos2iv(v);
}

/* glRasterPos2s */
static void (*fn_glRasterPos2s)(GLshort, GLshort);
static void disp_glRasterPos2s(VFLStubReader *rd) {
    if (!fn_glRasterPos2s) fn_glRasterPos2s = (void(*)(GLshort, GLshort))VFLGLLookup("glRasterPos2s");
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glRasterPos2s) fn_glRasterPos2s(x, y);
}

/* glRasterPos2sv */
static void (*fn_glRasterPos2sv)(GLshort*);
static void disp_glRasterPos2sv(VFLStubReader *rd) {
    if (!fn_glRasterPos2sv) fn_glRasterPos2sv = (void(*)(GLshort*))VFLGLLookup("glRasterPos2sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos2sv) fn_glRasterPos2sv(v);
}

/* glRasterPos3d */
static void (*fn_glRasterPos3d)(GLdouble, GLdouble, GLdouble);
static void disp_glRasterPos3d(VFLStubReader *rd) {
    if (!fn_glRasterPos3d) fn_glRasterPos3d = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glRasterPos3d");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glRasterPos3d) fn_glRasterPos3d(x, y, z);
}

/* glRasterPos3dv */
static void (*fn_glRasterPos3dv)(GLdouble*);
static void disp_glRasterPos3dv(VFLStubReader *rd) {
    if (!fn_glRasterPos3dv) fn_glRasterPos3dv = (void(*)(GLdouble*))VFLGLLookup("glRasterPos3dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos3dv) fn_glRasterPos3dv(v);
}

/* glRasterPos3f */
static void (*fn_glRasterPos3f)(GLfloat, GLfloat, GLfloat);
static void disp_glRasterPos3f(VFLStubReader *rd) {
    if (!fn_glRasterPos3f) fn_glRasterPos3f = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glRasterPos3f");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glRasterPos3f) fn_glRasterPos3f(x, y, z);
}

/* glRasterPos3fv */
static void (*fn_glRasterPos3fv)(GLfloat*);
static void disp_glRasterPos3fv(VFLStubReader *rd) {
    if (!fn_glRasterPos3fv) fn_glRasterPos3fv = (void(*)(GLfloat*))VFLGLLookup("glRasterPos3fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos3fv) fn_glRasterPos3fv(v);
}

/* glRasterPos3i */
static void (*fn_glRasterPos3i)(GLint, GLint, GLint);
static void disp_glRasterPos3i(VFLStubReader *rd) {
    if (!fn_glRasterPos3i) fn_glRasterPos3i = (void(*)(GLint, GLint, GLint))VFLGLLookup("glRasterPos3i");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glRasterPos3i) fn_glRasterPos3i(x, y, z);
}

/* glRasterPos3iv */
static void (*fn_glRasterPos3iv)(GLint*);
static void disp_glRasterPos3iv(VFLStubReader *rd) {
    if (!fn_glRasterPos3iv) fn_glRasterPos3iv = (void(*)(GLint*))VFLGLLookup("glRasterPos3iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos3iv) fn_glRasterPos3iv(v);
}

/* glRasterPos3s */
static void (*fn_glRasterPos3s)(GLshort, GLshort, GLshort);
static void disp_glRasterPos3s(VFLStubReader *rd) {
    if (!fn_glRasterPos3s) fn_glRasterPos3s = (void(*)(GLshort, GLshort, GLshort))VFLGLLookup("glRasterPos3s");
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLshort z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glRasterPos3s) fn_glRasterPos3s(x, y, z);
}

/* glRasterPos3sv */
static void (*fn_glRasterPos3sv)(GLshort*);
static void disp_glRasterPos3sv(VFLStubReader *rd) {
    if (!fn_glRasterPos3sv) fn_glRasterPos3sv = (void(*)(GLshort*))VFLGLLookup("glRasterPos3sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos3sv) fn_glRasterPos3sv(v);
}

/* glRasterPos4d */
static void (*fn_glRasterPos4d)(GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glRasterPos4d(VFLStubReader *rd) {
    if (!fn_glRasterPos4d) fn_glRasterPos4d = (void(*)(GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glRasterPos4d");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLdouble w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glRasterPos4d) fn_glRasterPos4d(x, y, z, w);
}

/* glRasterPos4dv */
static void (*fn_glRasterPos4dv)(GLdouble*);
static void disp_glRasterPos4dv(VFLStubReader *rd) {
    if (!fn_glRasterPos4dv) fn_glRasterPos4dv = (void(*)(GLdouble*))VFLGLLookup("glRasterPos4dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos4dv) fn_glRasterPos4dv(v);
}

/* glRasterPos4f */
static void (*fn_glRasterPos4f)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glRasterPos4f(VFLStubReader *rd) {
    if (!fn_glRasterPos4f) fn_glRasterPos4f = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glRasterPos4f");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLfloat w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glRasterPos4f) fn_glRasterPos4f(x, y, z, w);
}

/* glRasterPos4fv */
static void (*fn_glRasterPos4fv)(GLfloat*);
static void disp_glRasterPos4fv(VFLStubReader *rd) {
    if (!fn_glRasterPos4fv) fn_glRasterPos4fv = (void(*)(GLfloat*))VFLGLLookup("glRasterPos4fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos4fv) fn_glRasterPos4fv(v);
}

/* glRasterPos4i */
static void (*fn_glRasterPos4i)(GLint, GLint, GLint, GLint);
static void disp_glRasterPos4i(VFLStubReader *rd) {
    if (!fn_glRasterPos4i) fn_glRasterPos4i = (void(*)(GLint, GLint, GLint, GLint))VFLGLLookup("glRasterPos4i");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLint w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glRasterPos4i) fn_glRasterPos4i(x, y, z, w);
}

/* glRasterPos4iv */
static void (*fn_glRasterPos4iv)(GLint*);
static void disp_glRasterPos4iv(VFLStubReader *rd) {
    if (!fn_glRasterPos4iv) fn_glRasterPos4iv = (void(*)(GLint*))VFLGLLookup("glRasterPos4iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos4iv) fn_glRasterPos4iv(v);
}

/* glRasterPos4s */
static void (*fn_glRasterPos4s)(GLshort, GLshort, GLshort, GLshort);
static void disp_glRasterPos4s(VFLStubReader *rd) {
    if (!fn_glRasterPos4s) fn_glRasterPos4s = (void(*)(GLshort, GLshort, GLshort, GLshort))VFLGLLookup("glRasterPos4s");
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLshort z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLshort w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glRasterPos4s) fn_glRasterPos4s(x, y, z, w);
}

/* glRasterPos4sv */
static void (*fn_glRasterPos4sv)(GLshort*);
static void disp_glRasterPos4sv(VFLStubReader *rd) {
    if (!fn_glRasterPos4sv) fn_glRasterPos4sv = (void(*)(GLshort*))VFLGLLookup("glRasterPos4sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glRasterPos4sv) fn_glRasterPos4sv(v);
}

/* glReadBuffer */
static void (*fn_glReadBuffer)(GLenum);
static void disp_glReadBuffer(VFLStubReader *rd) {
    if (!fn_glReadBuffer) fn_glReadBuffer = (void(*)(GLenum))VFLGLLookup("glReadBuffer");
    GLenum src;
    VFL_READ_SCALAR(rd, &src, sizeof(src));
    if (fn_glReadBuffer) fn_glReadBuffer(src);
}

/* glReadPixels */
static void (*fn_glReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, GLvoid*);
static void disp_glReadPixels(VFLStubReader *rd) {
    if (!fn_glReadPixels) fn_glReadPixels = (void(*)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, GLvoid*))VFLGLLookup("glReadPixels");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glReadPixels) fn_glReadPixels(x, y, width, height, format, type, pixels);
}

/* glRectd */
static void (*fn_glRectd)(GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glRectd(VFLStubReader *rd) {
    if (!fn_glRectd) fn_glRectd = (void(*)(GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glRectd");
    GLdouble x1;
    VFL_READ_SCALAR(rd, &x1, sizeof(x1));
    GLdouble y1;
    VFL_READ_SCALAR(rd, &y1, sizeof(y1));
    GLdouble x2;
    VFL_READ_SCALAR(rd, &x2, sizeof(x2));
    GLdouble y2;
    VFL_READ_SCALAR(rd, &y2, sizeof(y2));
    if (fn_glRectd) fn_glRectd(x1, y1, x2, y2);
}

/* glRectdv */
static void (*fn_glRectdv)(GLdouble*, GLdouble*);
static void disp_glRectdv(VFLStubReader *rd) {
    if (!fn_glRectdv) fn_glRectdv = (void(*)(GLdouble*, GLdouble*))VFLGLLookup("glRectdv");
    GLdouble *v1 = NULL;
    VFL_READ_PTR(rd, (void**)&v1);
    GLdouble *v2 = NULL;
    VFL_READ_PTR(rd, (void**)&v2);
    if (fn_glRectdv) fn_glRectdv(v1, v2);
}

/* glRectf */
static void (*fn_glRectf)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glRectf(VFLStubReader *rd) {
    if (!fn_glRectf) fn_glRectf = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glRectf");
    GLfloat x1;
    VFL_READ_SCALAR(rd, &x1, sizeof(x1));
    GLfloat y1;
    VFL_READ_SCALAR(rd, &y1, sizeof(y1));
    GLfloat x2;
    VFL_READ_SCALAR(rd, &x2, sizeof(x2));
    GLfloat y2;
    VFL_READ_SCALAR(rd, &y2, sizeof(y2));
    if (fn_glRectf) fn_glRectf(x1, y1, x2, y2);
}

/* glRectfv */
static void (*fn_glRectfv)(GLfloat*, GLfloat*);
static void disp_glRectfv(VFLStubReader *rd) {
    if (!fn_glRectfv) fn_glRectfv = (void(*)(GLfloat*, GLfloat*))VFLGLLookup("glRectfv");
    GLfloat *v1 = NULL;
    VFL_READ_PTR(rd, (void**)&v1);
    GLfloat *v2 = NULL;
    VFL_READ_PTR(rd, (void**)&v2);
    if (fn_glRectfv) fn_glRectfv(v1, v2);
}

/* glRecti */
static void (*fn_glRecti)(GLint, GLint, GLint, GLint);
static void disp_glRecti(VFLStubReader *rd) {
    if (!fn_glRecti) fn_glRecti = (void(*)(GLint, GLint, GLint, GLint))VFLGLLookup("glRecti");
    GLint x1;
    VFL_READ_SCALAR(rd, &x1, sizeof(x1));
    GLint y1;
    VFL_READ_SCALAR(rd, &y1, sizeof(y1));
    GLint x2;
    VFL_READ_SCALAR(rd, &x2, sizeof(x2));
    GLint y2;
    VFL_READ_SCALAR(rd, &y2, sizeof(y2));
    if (fn_glRecti) fn_glRecti(x1, y1, x2, y2);
}

/* glRectiv */
static void (*fn_glRectiv)(GLint*, GLint*);
static void disp_glRectiv(VFLStubReader *rd) {
    if (!fn_glRectiv) fn_glRectiv = (void(*)(GLint*, GLint*))VFLGLLookup("glRectiv");
    GLint *v1 = NULL;
    VFL_READ_PTR(rd, (void**)&v1);
    GLint *v2 = NULL;
    VFL_READ_PTR(rd, (void**)&v2);
    if (fn_glRectiv) fn_glRectiv(v1, v2);
}

/* glRects */
static void (*fn_glRects)(GLshort, GLshort, GLshort, GLshort);
static void disp_glRects(VFLStubReader *rd) {
    if (!fn_glRects) fn_glRects = (void(*)(GLshort, GLshort, GLshort, GLshort))VFLGLLookup("glRects");
    GLshort x1;
    VFL_READ_SCALAR(rd, &x1, sizeof(x1));
    GLshort y1;
    VFL_READ_SCALAR(rd, &y1, sizeof(y1));
    GLshort x2;
    VFL_READ_SCALAR(rd, &x2, sizeof(x2));
    GLshort y2;
    VFL_READ_SCALAR(rd, &y2, sizeof(y2));
    if (fn_glRects) fn_glRects(x1, y1, x2, y2);
}

/* glRectsv */
static void (*fn_glRectsv)(GLshort*, GLshort*);
static void disp_glRectsv(VFLStubReader *rd) {
    if (!fn_glRectsv) fn_glRectsv = (void(*)(GLshort*, GLshort*))VFLGLLookup("glRectsv");
    GLshort *v1 = NULL;
    VFL_READ_PTR(rd, (void**)&v1);
    GLshort *v2 = NULL;
    VFL_READ_PTR(rd, (void**)&v2);
    if (fn_glRectsv) fn_glRectsv(v1, v2);
}

/* glRenderMode */
static GLint (*fn_glRenderMode)(GLenum);
static void disp_glRenderMode(VFLStubReader *rd) {
    if (!fn_glRenderMode) fn_glRenderMode = (GLint(*)(GLenum))VFLGLLookup("glRenderMode");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glRenderMode) { GLint _r = fn_glRenderMode(mode); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glRenderbufferStorage */
static void (*fn_glRenderbufferStorage)(GLenum, GLenum, GLsizei, GLsizei);
static void disp_glRenderbufferStorage(VFLStubReader *rd) {
    if (!fn_glRenderbufferStorage) fn_glRenderbufferStorage = (void(*)(GLenum, GLenum, GLsizei, GLsizei))VFLGLLookup("glRenderbufferStorage");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    if (fn_glRenderbufferStorage) fn_glRenderbufferStorage(target, internalformat, width, height);
}

/* glRenderbufferStorageMultisample */
static void (*fn_glRenderbufferStorageMultisample)(GLenum, GLsizei, GLenum, GLsizei, GLsizei);
static void disp_glRenderbufferStorageMultisample(VFLStubReader *rd) {
    if (!fn_glRenderbufferStorageMultisample) fn_glRenderbufferStorageMultisample = (void(*)(GLenum, GLsizei, GLenum, GLsizei, GLsizei))VFLGLLookup("glRenderbufferStorageMultisample");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLsizei samples;
    VFL_READ_SCALAR(rd, &samples, sizeof(samples));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    if (fn_glRenderbufferStorageMultisample) fn_glRenderbufferStorageMultisample(target, samples, internalformat, width, height);
}

/* glRotated */
static void (*fn_glRotated)(GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glRotated(VFLStubReader *rd) {
    if (!fn_glRotated) fn_glRotated = (void(*)(GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glRotated");
    GLdouble angle;
    VFL_READ_SCALAR(rd, &angle, sizeof(angle));
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glRotated) fn_glRotated(angle, x, y, z);
}

/* glRotatef */
static void (*fn_glRotatef)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glRotatef(VFLStubReader *rd) {
    if (!fn_glRotatef) fn_glRotatef = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glRotatef");
    GLfloat angle;
    VFL_READ_SCALAR(rd, &angle, sizeof(angle));
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glRotatef) fn_glRotatef(angle, x, y, z);
}

/* glSampleCoverage */
static void (*fn_glSampleCoverage)(GLfloat, GLboolean);
static void disp_glSampleCoverage(VFLStubReader *rd) {
    if (!fn_glSampleCoverage) fn_glSampleCoverage = (void(*)(GLfloat, GLboolean))VFLGLLookup("glSampleCoverage");
    GLfloat value;
    VFL_READ_SCALAR(rd, &value, sizeof(value));
    GLboolean invert;
    VFL_READ_SCALAR(rd, &invert, sizeof(invert));
    if (fn_glSampleCoverage) fn_glSampleCoverage(value, invert);
}

/* glSampleMaski */
static void (*fn_glSampleMaski)(GLuint, GLbitfield);
static void disp_glSampleMaski(VFLStubReader *rd) {
    if (!fn_glSampleMaski) fn_glSampleMaski = (void(*)(GLuint, GLbitfield))VFLGLLookup("glSampleMaski");
    GLuint maskNumber;
    VFL_READ_SCALAR(rd, &maskNumber, sizeof(maskNumber));
    GLbitfield mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glSampleMaski) fn_glSampleMaski(maskNumber, mask);
}

/* glScaled */
static void (*fn_glScaled)(GLdouble, GLdouble, GLdouble);
static void disp_glScaled(VFLStubReader *rd) {
    if (!fn_glScaled) fn_glScaled = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glScaled");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glScaled) fn_glScaled(x, y, z);
}

/* glScalef */
static void (*fn_glScalef)(GLfloat, GLfloat, GLfloat);
static void disp_glScalef(VFLStubReader *rd) {
    if (!fn_glScalef) fn_glScalef = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glScalef");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glScalef) fn_glScalef(x, y, z);
}

/* glScissor */
static void (*fn_glScissor)(GLint, GLint, GLsizei, GLsizei);
static void disp_glScissor(VFLStubReader *rd) {
    if (!fn_glScissor) fn_glScissor = (void(*)(GLint, GLint, GLsizei, GLsizei))VFLGLLookup("glScissor");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    if (fn_glScissor) fn_glScissor(x, y, width, height);
}

/* glSecondaryColor3b */
static void (*fn_glSecondaryColor3b)(GLbyte, GLbyte, GLbyte);
static void disp_glSecondaryColor3b(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3b) fn_glSecondaryColor3b = (void(*)(GLbyte, GLbyte, GLbyte))VFLGLLookup("glSecondaryColor3b");
    GLbyte red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLbyte green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLbyte blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glSecondaryColor3b) fn_glSecondaryColor3b(red, green, blue);
}

/* glSecondaryColor3bv */
static void (*fn_glSecondaryColor3bv)(GLbyte*);
static void disp_glSecondaryColor3bv(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3bv) fn_glSecondaryColor3bv = (void(*)(GLbyte*))VFLGLLookup("glSecondaryColor3bv");
    GLbyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glSecondaryColor3bv) fn_glSecondaryColor3bv(v);
}

/* glSecondaryColor3d */
static void (*fn_glSecondaryColor3d)(GLdouble, GLdouble, GLdouble);
static void disp_glSecondaryColor3d(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3d) fn_glSecondaryColor3d = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glSecondaryColor3d");
    GLdouble red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLdouble green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLdouble blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glSecondaryColor3d) fn_glSecondaryColor3d(red, green, blue);
}

/* glSecondaryColor3dv */
static void (*fn_glSecondaryColor3dv)(GLdouble*);
static void disp_glSecondaryColor3dv(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3dv) fn_glSecondaryColor3dv = (void(*)(GLdouble*))VFLGLLookup("glSecondaryColor3dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glSecondaryColor3dv) fn_glSecondaryColor3dv(v);
}

/* glSecondaryColor3f */
static void (*fn_glSecondaryColor3f)(GLfloat, GLfloat, GLfloat);
static void disp_glSecondaryColor3f(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3f) fn_glSecondaryColor3f = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glSecondaryColor3f");
    GLfloat red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLfloat green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLfloat blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glSecondaryColor3f) fn_glSecondaryColor3f(red, green, blue);
}

/* glSecondaryColor3fv */
static void (*fn_glSecondaryColor3fv)(GLfloat*);
static void disp_glSecondaryColor3fv(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3fv) fn_glSecondaryColor3fv = (void(*)(GLfloat*))VFLGLLookup("glSecondaryColor3fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glSecondaryColor3fv) fn_glSecondaryColor3fv(v);
}

/* glSecondaryColor3i */
static void (*fn_glSecondaryColor3i)(GLint, GLint, GLint);
static void disp_glSecondaryColor3i(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3i) fn_glSecondaryColor3i = (void(*)(GLint, GLint, GLint))VFLGLLookup("glSecondaryColor3i");
    GLint red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLint green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLint blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glSecondaryColor3i) fn_glSecondaryColor3i(red, green, blue);
}

/* glSecondaryColor3iv */
static void (*fn_glSecondaryColor3iv)(GLint*);
static void disp_glSecondaryColor3iv(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3iv) fn_glSecondaryColor3iv = (void(*)(GLint*))VFLGLLookup("glSecondaryColor3iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glSecondaryColor3iv) fn_glSecondaryColor3iv(v);
}

/* glSecondaryColor3s */
static void (*fn_glSecondaryColor3s)(GLshort, GLshort, GLshort);
static void disp_glSecondaryColor3s(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3s) fn_glSecondaryColor3s = (void(*)(GLshort, GLshort, GLshort))VFLGLLookup("glSecondaryColor3s");
    GLshort red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLshort green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLshort blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glSecondaryColor3s) fn_glSecondaryColor3s(red, green, blue);
}

/* glSecondaryColor3sv */
static void (*fn_glSecondaryColor3sv)(GLshort*);
static void disp_glSecondaryColor3sv(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3sv) fn_glSecondaryColor3sv = (void(*)(GLshort*))VFLGLLookup("glSecondaryColor3sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glSecondaryColor3sv) fn_glSecondaryColor3sv(v);
}

/* glSecondaryColor3ub */
static void (*fn_glSecondaryColor3ub)(GLubyte, GLubyte, GLubyte);
static void disp_glSecondaryColor3ub(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3ub) fn_glSecondaryColor3ub = (void(*)(GLubyte, GLubyte, GLubyte))VFLGLLookup("glSecondaryColor3ub");
    GLubyte red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLubyte green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLubyte blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glSecondaryColor3ub) fn_glSecondaryColor3ub(red, green, blue);
}

/* glSecondaryColor3ubv */
static void (*fn_glSecondaryColor3ubv)(GLubyte*);
static void disp_glSecondaryColor3ubv(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3ubv) fn_glSecondaryColor3ubv = (void(*)(GLubyte*))VFLGLLookup("glSecondaryColor3ubv");
    GLubyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glSecondaryColor3ubv) fn_glSecondaryColor3ubv(v);
}

/* glSecondaryColor3ui */
static void (*fn_glSecondaryColor3ui)(GLuint, GLuint, GLuint);
static void disp_glSecondaryColor3ui(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3ui) fn_glSecondaryColor3ui = (void(*)(GLuint, GLuint, GLuint))VFLGLLookup("glSecondaryColor3ui");
    GLuint red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLuint green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLuint blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glSecondaryColor3ui) fn_glSecondaryColor3ui(red, green, blue);
}

/* glSecondaryColor3uiv */
static void (*fn_glSecondaryColor3uiv)(GLuint*);
static void disp_glSecondaryColor3uiv(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3uiv) fn_glSecondaryColor3uiv = (void(*)(GLuint*))VFLGLLookup("glSecondaryColor3uiv");
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glSecondaryColor3uiv) fn_glSecondaryColor3uiv(v);
}

/* glSecondaryColor3us */
static void (*fn_glSecondaryColor3us)(GLushort, GLushort, GLushort);
static void disp_glSecondaryColor3us(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3us) fn_glSecondaryColor3us = (void(*)(GLushort, GLushort, GLushort))VFLGLLookup("glSecondaryColor3us");
    GLushort red;
    VFL_READ_SCALAR(rd, &red, sizeof(red));
    GLushort green;
    VFL_READ_SCALAR(rd, &green, sizeof(green));
    GLushort blue;
    VFL_READ_SCALAR(rd, &blue, sizeof(blue));
    if (fn_glSecondaryColor3us) fn_glSecondaryColor3us(red, green, blue);
}

/* glSecondaryColor3usv */
static void (*fn_glSecondaryColor3usv)(GLushort*);
static void disp_glSecondaryColor3usv(VFLStubReader *rd) {
    if (!fn_glSecondaryColor3usv) fn_glSecondaryColor3usv = (void(*)(GLushort*))VFLGLLookup("glSecondaryColor3usv");
    GLushort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glSecondaryColor3usv) fn_glSecondaryColor3usv(v);
}

/* glSecondaryColorPointer */
static void (*fn_glSecondaryColorPointer)(GLint, GLenum, GLsizei, GLvoid*);
static void disp_glSecondaryColorPointer(VFLStubReader *rd) {
    if (!fn_glSecondaryColorPointer) fn_glSecondaryColorPointer = (void(*)(GLint, GLenum, GLsizei, GLvoid*))VFLGLLookup("glSecondaryColorPointer");
    GLint size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glSecondaryColorPointer) fn_glSecondaryColorPointer(size, type, stride, pointer);
}

/* glSelectBuffer */
static void (*fn_glSelectBuffer)(GLsizei, GLuint*);
static void disp_glSelectBuffer(VFLStubReader *rd) {
    if (!fn_glSelectBuffer) fn_glSelectBuffer = (void(*)(GLsizei, GLuint*))VFLGLLookup("glSelectBuffer");
    GLsizei size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLuint *buffer = NULL;
    VFL_READ_PTR(rd, (void**)&buffer);
    if (fn_glSelectBuffer) fn_glSelectBuffer(size, buffer);
}

/* glShadeModel */
static void (*fn_glShadeModel)(GLenum);
static void disp_glShadeModel(VFLStubReader *rd) {
    if (!fn_glShadeModel) fn_glShadeModel = (void(*)(GLenum))VFLGLLookup("glShadeModel");
    GLenum mode;
    VFL_READ_SCALAR(rd, &mode, sizeof(mode));
    if (fn_glShadeModel) fn_glShadeModel(mode);
}

/* glShaderSource */
static void (*fn_glShaderSource)(GLuint, GLsizei, GLchar**, GLint*);
static void disp_glShaderSource(VFLStubReader *rd) {
    if (!fn_glShaderSource) fn_glShaderSource = (void(*)(GLuint, GLsizei, GLchar**, GLint*))VFLGLLookup("glShaderSource");
    GLuint shader;
    VFL_READ_SCALAR(rd, &shader, sizeof(shader));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLchar *string = NULL;
    VFL_READ_PTR(rd, (void**)&string);
    GLint *length = NULL;
    VFL_READ_PTR(rd, (void**)&length);
    if (fn_glShaderSource) fn_glShaderSource(shader, count, string, length);
}

/* glStencilFunc */
static void (*fn_glStencilFunc)(GLenum, GLint, GLuint);
static void disp_glStencilFunc(VFLStubReader *rd) {
    if (!fn_glStencilFunc) fn_glStencilFunc = (void(*)(GLenum, GLint, GLuint))VFLGLLookup("glStencilFunc");
    GLenum func;
    VFL_READ_SCALAR(rd, &func, sizeof(func));
    GLint ref;
    VFL_READ_SCALAR(rd, &ref, sizeof(ref));
    GLuint mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glStencilFunc) fn_glStencilFunc(func, ref, mask);
}

/* glStencilFuncSeparate */
static void (*fn_glStencilFuncSeparate)(GLenum, GLenum, GLint, GLuint);
static void disp_glStencilFuncSeparate(VFLStubReader *rd) {
    if (!fn_glStencilFuncSeparate) fn_glStencilFuncSeparate = (void(*)(GLenum, GLenum, GLint, GLuint))VFLGLLookup("glStencilFuncSeparate");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum func;
    VFL_READ_SCALAR(rd, &func, sizeof(func));
    GLint ref;
    VFL_READ_SCALAR(rd, &ref, sizeof(ref));
    GLuint mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glStencilFuncSeparate) fn_glStencilFuncSeparate(face, func, ref, mask);
}

/* glStencilMask */
static void (*fn_glStencilMask)(GLuint);
static void disp_glStencilMask(VFLStubReader *rd) {
    if (!fn_glStencilMask) fn_glStencilMask = (void(*)(GLuint))VFLGLLookup("glStencilMask");
    GLuint mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glStencilMask) fn_glStencilMask(mask);
}

/* glStencilMaskSeparate */
static void (*fn_glStencilMaskSeparate)(GLenum, GLuint);
static void disp_glStencilMaskSeparate(VFLStubReader *rd) {
    if (!fn_glStencilMaskSeparate) fn_glStencilMaskSeparate = (void(*)(GLenum, GLuint))VFLGLLookup("glStencilMaskSeparate");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLuint mask;
    VFL_READ_SCALAR(rd, &mask, sizeof(mask));
    if (fn_glStencilMaskSeparate) fn_glStencilMaskSeparate(face, mask);
}

/* glStencilOp */
static void (*fn_glStencilOp)(GLenum, GLenum, GLenum);
static void disp_glStencilOp(VFLStubReader *rd) {
    if (!fn_glStencilOp) fn_glStencilOp = (void(*)(GLenum, GLenum, GLenum))VFLGLLookup("glStencilOp");
    GLenum fail;
    VFL_READ_SCALAR(rd, &fail, sizeof(fail));
    GLenum zfail;
    VFL_READ_SCALAR(rd, &zfail, sizeof(zfail));
    GLenum zpass;
    VFL_READ_SCALAR(rd, &zpass, sizeof(zpass));
    if (fn_glStencilOp) fn_glStencilOp(fail, zfail, zpass);
}

/* glStencilOpSeparate */
static void (*fn_glStencilOpSeparate)(GLenum, GLenum, GLenum, GLenum);
static void disp_glStencilOpSeparate(VFLStubReader *rd) {
    if (!fn_glStencilOpSeparate) fn_glStencilOpSeparate = (void(*)(GLenum, GLenum, GLenum, GLenum))VFLGLLookup("glStencilOpSeparate");
    GLenum face;
    VFL_READ_SCALAR(rd, &face, sizeof(face));
    GLenum sfail;
    VFL_READ_SCALAR(rd, &sfail, sizeof(sfail));
    GLenum dpfail;
    VFL_READ_SCALAR(rd, &dpfail, sizeof(dpfail));
    GLenum dppass;
    VFL_READ_SCALAR(rd, &dppass, sizeof(dppass));
    if (fn_glStencilOpSeparate) fn_glStencilOpSeparate(face, sfail, dpfail, dppass);
}

/* glTexBuffer */
static void (*fn_glTexBuffer)(GLenum, GLenum, GLuint);
static void disp_glTexBuffer(VFLStubReader *rd) {
    if (!fn_glTexBuffer) fn_glTexBuffer = (void(*)(GLenum, GLenum, GLuint))VFLGLLookup("glTexBuffer");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLuint buffer;
    VFL_READ_SCALAR(rd, &buffer, sizeof(buffer));
    if (fn_glTexBuffer) fn_glTexBuffer(target, internalformat, buffer);
}

/* glTexCoord1d */
static void (*fn_glTexCoord1d)(GLdouble);
static void disp_glTexCoord1d(VFLStubReader *rd) {
    if (!fn_glTexCoord1d) fn_glTexCoord1d = (void(*)(GLdouble))VFLGLLookup("glTexCoord1d");
    GLdouble s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glTexCoord1d) fn_glTexCoord1d(s);
}

/* glTexCoord1dv */
static void (*fn_glTexCoord1dv)(GLdouble*);
static void disp_glTexCoord1dv(VFLStubReader *rd) {
    if (!fn_glTexCoord1dv) fn_glTexCoord1dv = (void(*)(GLdouble*))VFLGLLookup("glTexCoord1dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord1dv) fn_glTexCoord1dv(v);
}

/* glTexCoord1f */
static void (*fn_glTexCoord1f)(GLfloat);
static void disp_glTexCoord1f(VFLStubReader *rd) {
    if (!fn_glTexCoord1f) fn_glTexCoord1f = (void(*)(GLfloat))VFLGLLookup("glTexCoord1f");
    GLfloat s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glTexCoord1f) fn_glTexCoord1f(s);
}

/* glTexCoord1fv */
static void (*fn_glTexCoord1fv)(GLfloat*);
static void disp_glTexCoord1fv(VFLStubReader *rd) {
    if (!fn_glTexCoord1fv) fn_glTexCoord1fv = (void(*)(GLfloat*))VFLGLLookup("glTexCoord1fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord1fv) fn_glTexCoord1fv(v);
}

/* glTexCoord1i */
static void (*fn_glTexCoord1i)(GLint);
static void disp_glTexCoord1i(VFLStubReader *rd) {
    if (!fn_glTexCoord1i) fn_glTexCoord1i = (void(*)(GLint))VFLGLLookup("glTexCoord1i");
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glTexCoord1i) fn_glTexCoord1i(s);
}

/* glTexCoord1iv */
static void (*fn_glTexCoord1iv)(GLint*);
static void disp_glTexCoord1iv(VFLStubReader *rd) {
    if (!fn_glTexCoord1iv) fn_glTexCoord1iv = (void(*)(GLint*))VFLGLLookup("glTexCoord1iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord1iv) fn_glTexCoord1iv(v);
}

/* glTexCoord1s */
static void (*fn_glTexCoord1s)(GLshort);
static void disp_glTexCoord1s(VFLStubReader *rd) {
    if (!fn_glTexCoord1s) fn_glTexCoord1s = (void(*)(GLshort))VFLGLLookup("glTexCoord1s");
    GLshort s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    if (fn_glTexCoord1s) fn_glTexCoord1s(s);
}

/* glTexCoord1sv */
static void (*fn_glTexCoord1sv)(GLshort*);
static void disp_glTexCoord1sv(VFLStubReader *rd) {
    if (!fn_glTexCoord1sv) fn_glTexCoord1sv = (void(*)(GLshort*))VFLGLLookup("glTexCoord1sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord1sv) fn_glTexCoord1sv(v);
}

/* glTexCoord2d */
static void (*fn_glTexCoord2d)(GLdouble, GLdouble);
static void disp_glTexCoord2d(VFLStubReader *rd) {
    if (!fn_glTexCoord2d) fn_glTexCoord2d = (void(*)(GLdouble, GLdouble))VFLGLLookup("glTexCoord2d");
    GLdouble s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLdouble t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    if (fn_glTexCoord2d) fn_glTexCoord2d(s, t);
}

/* glTexCoord2dv */
static void (*fn_glTexCoord2dv)(GLdouble*);
static void disp_glTexCoord2dv(VFLStubReader *rd) {
    if (!fn_glTexCoord2dv) fn_glTexCoord2dv = (void(*)(GLdouble*))VFLGLLookup("glTexCoord2dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord2dv) fn_glTexCoord2dv(v);
}

/* glTexCoord2f */
static void (*fn_glTexCoord2f)(GLfloat, GLfloat);
static void disp_glTexCoord2f(VFLStubReader *rd) {
    if (!fn_glTexCoord2f) fn_glTexCoord2f = (void(*)(GLfloat, GLfloat))VFLGLLookup("glTexCoord2f");
    GLfloat s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLfloat t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    if (fn_glTexCoord2f) fn_glTexCoord2f(s, t);
}

/* glTexCoord2fv */
static void (*fn_glTexCoord2fv)(GLfloat*);
static void disp_glTexCoord2fv(VFLStubReader *rd) {
    if (!fn_glTexCoord2fv) fn_glTexCoord2fv = (void(*)(GLfloat*))VFLGLLookup("glTexCoord2fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord2fv) fn_glTexCoord2fv(v);
}

/* glTexCoord2i */
static void (*fn_glTexCoord2i)(GLint, GLint);
static void disp_glTexCoord2i(VFLStubReader *rd) {
    if (!fn_glTexCoord2i) fn_glTexCoord2i = (void(*)(GLint, GLint))VFLGLLookup("glTexCoord2i");
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLint t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    if (fn_glTexCoord2i) fn_glTexCoord2i(s, t);
}

/* glTexCoord2iv */
static void (*fn_glTexCoord2iv)(GLint*);
static void disp_glTexCoord2iv(VFLStubReader *rd) {
    if (!fn_glTexCoord2iv) fn_glTexCoord2iv = (void(*)(GLint*))VFLGLLookup("glTexCoord2iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord2iv) fn_glTexCoord2iv(v);
}

/* glTexCoord2s */
static void (*fn_glTexCoord2s)(GLshort, GLshort);
static void disp_glTexCoord2s(VFLStubReader *rd) {
    if (!fn_glTexCoord2s) fn_glTexCoord2s = (void(*)(GLshort, GLshort))VFLGLLookup("glTexCoord2s");
    GLshort s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLshort t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    if (fn_glTexCoord2s) fn_glTexCoord2s(s, t);
}

/* glTexCoord2sv */
static void (*fn_glTexCoord2sv)(GLshort*);
static void disp_glTexCoord2sv(VFLStubReader *rd) {
    if (!fn_glTexCoord2sv) fn_glTexCoord2sv = (void(*)(GLshort*))VFLGLLookup("glTexCoord2sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord2sv) fn_glTexCoord2sv(v);
}

/* glTexCoord3d */
static void (*fn_glTexCoord3d)(GLdouble, GLdouble, GLdouble);
static void disp_glTexCoord3d(VFLStubReader *rd) {
    if (!fn_glTexCoord3d) fn_glTexCoord3d = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glTexCoord3d");
    GLdouble s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLdouble t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLdouble r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    if (fn_glTexCoord3d) fn_glTexCoord3d(s, t, r);
}

/* glTexCoord3dv */
static void (*fn_glTexCoord3dv)(GLdouble*);
static void disp_glTexCoord3dv(VFLStubReader *rd) {
    if (!fn_glTexCoord3dv) fn_glTexCoord3dv = (void(*)(GLdouble*))VFLGLLookup("glTexCoord3dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord3dv) fn_glTexCoord3dv(v);
}

/* glTexCoord3f */
static void (*fn_glTexCoord3f)(GLfloat, GLfloat, GLfloat);
static void disp_glTexCoord3f(VFLStubReader *rd) {
    if (!fn_glTexCoord3f) fn_glTexCoord3f = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glTexCoord3f");
    GLfloat s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLfloat t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLfloat r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    if (fn_glTexCoord3f) fn_glTexCoord3f(s, t, r);
}

/* glTexCoord3fv */
static void (*fn_glTexCoord3fv)(GLfloat*);
static void disp_glTexCoord3fv(VFLStubReader *rd) {
    if (!fn_glTexCoord3fv) fn_glTexCoord3fv = (void(*)(GLfloat*))VFLGLLookup("glTexCoord3fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord3fv) fn_glTexCoord3fv(v);
}

/* glTexCoord3i */
static void (*fn_glTexCoord3i)(GLint, GLint, GLint);
static void disp_glTexCoord3i(VFLStubReader *rd) {
    if (!fn_glTexCoord3i) fn_glTexCoord3i = (void(*)(GLint, GLint, GLint))VFLGLLookup("glTexCoord3i");
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLint t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLint r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    if (fn_glTexCoord3i) fn_glTexCoord3i(s, t, r);
}

/* glTexCoord3iv */
static void (*fn_glTexCoord3iv)(GLint*);
static void disp_glTexCoord3iv(VFLStubReader *rd) {
    if (!fn_glTexCoord3iv) fn_glTexCoord3iv = (void(*)(GLint*))VFLGLLookup("glTexCoord3iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord3iv) fn_glTexCoord3iv(v);
}

/* glTexCoord3s */
static void (*fn_glTexCoord3s)(GLshort, GLshort, GLshort);
static void disp_glTexCoord3s(VFLStubReader *rd) {
    if (!fn_glTexCoord3s) fn_glTexCoord3s = (void(*)(GLshort, GLshort, GLshort))VFLGLLookup("glTexCoord3s");
    GLshort s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLshort t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLshort r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    if (fn_glTexCoord3s) fn_glTexCoord3s(s, t, r);
}

/* glTexCoord3sv */
static void (*fn_glTexCoord3sv)(GLshort*);
static void disp_glTexCoord3sv(VFLStubReader *rd) {
    if (!fn_glTexCoord3sv) fn_glTexCoord3sv = (void(*)(GLshort*))VFLGLLookup("glTexCoord3sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord3sv) fn_glTexCoord3sv(v);
}

/* glTexCoord4d */
static void (*fn_glTexCoord4d)(GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glTexCoord4d(VFLStubReader *rd) {
    if (!fn_glTexCoord4d) fn_glTexCoord4d = (void(*)(GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glTexCoord4d");
    GLdouble s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLdouble t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLdouble r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLdouble q;
    VFL_READ_SCALAR(rd, &q, sizeof(q));
    if (fn_glTexCoord4d) fn_glTexCoord4d(s, t, r, q);
}

/* glTexCoord4dv */
static void (*fn_glTexCoord4dv)(GLdouble*);
static void disp_glTexCoord4dv(VFLStubReader *rd) {
    if (!fn_glTexCoord4dv) fn_glTexCoord4dv = (void(*)(GLdouble*))VFLGLLookup("glTexCoord4dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord4dv) fn_glTexCoord4dv(v);
}

/* glTexCoord4f */
static void (*fn_glTexCoord4f)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glTexCoord4f(VFLStubReader *rd) {
    if (!fn_glTexCoord4f) fn_glTexCoord4f = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glTexCoord4f");
    GLfloat s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLfloat t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLfloat r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLfloat q;
    VFL_READ_SCALAR(rd, &q, sizeof(q));
    if (fn_glTexCoord4f) fn_glTexCoord4f(s, t, r, q);
}

/* glTexCoord4fv */
static void (*fn_glTexCoord4fv)(GLfloat*);
static void disp_glTexCoord4fv(VFLStubReader *rd) {
    if (!fn_glTexCoord4fv) fn_glTexCoord4fv = (void(*)(GLfloat*))VFLGLLookup("glTexCoord4fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord4fv) fn_glTexCoord4fv(v);
}

/* glTexCoord4i */
static void (*fn_glTexCoord4i)(GLint, GLint, GLint, GLint);
static void disp_glTexCoord4i(VFLStubReader *rd) {
    if (!fn_glTexCoord4i) fn_glTexCoord4i = (void(*)(GLint, GLint, GLint, GLint))VFLGLLookup("glTexCoord4i");
    GLint s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLint t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLint r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLint q;
    VFL_READ_SCALAR(rd, &q, sizeof(q));
    if (fn_glTexCoord4i) fn_glTexCoord4i(s, t, r, q);
}

/* glTexCoord4iv */
static void (*fn_glTexCoord4iv)(GLint*);
static void disp_glTexCoord4iv(VFLStubReader *rd) {
    if (!fn_glTexCoord4iv) fn_glTexCoord4iv = (void(*)(GLint*))VFLGLLookup("glTexCoord4iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord4iv) fn_glTexCoord4iv(v);
}

/* glTexCoord4s */
static void (*fn_glTexCoord4s)(GLshort, GLshort, GLshort, GLshort);
static void disp_glTexCoord4s(VFLStubReader *rd) {
    if (!fn_glTexCoord4s) fn_glTexCoord4s = (void(*)(GLshort, GLshort, GLshort, GLshort))VFLGLLookup("glTexCoord4s");
    GLshort s;
    VFL_READ_SCALAR(rd, &s, sizeof(s));
    GLshort t;
    VFL_READ_SCALAR(rd, &t, sizeof(t));
    GLshort r;
    VFL_READ_SCALAR(rd, &r, sizeof(r));
    GLshort q;
    VFL_READ_SCALAR(rd, &q, sizeof(q));
    if (fn_glTexCoord4s) fn_glTexCoord4s(s, t, r, q);
}

/* glTexCoord4sv */
static void (*fn_glTexCoord4sv)(GLshort*);
static void disp_glTexCoord4sv(VFLStubReader *rd) {
    if (!fn_glTexCoord4sv) fn_glTexCoord4sv = (void(*)(GLshort*))VFLGLLookup("glTexCoord4sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glTexCoord4sv) fn_glTexCoord4sv(v);
}

/* glTexCoordPointer */
static void (*fn_glTexCoordPointer)(GLint, GLenum, GLsizei, GLvoid*);
static void disp_glTexCoordPointer(VFLStubReader *rd) {
    if (!fn_glTexCoordPointer) fn_glTexCoordPointer = (void(*)(GLint, GLenum, GLsizei, GLvoid*))VFLGLLookup("glTexCoordPointer");
    GLint size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glTexCoordPointer) fn_glTexCoordPointer(size, type, stride, pointer);
}

/* glTexEnvf */
static void (*fn_glTexEnvf)(GLenum, GLenum, GLfloat);
static void disp_glTexEnvf(VFLStubReader *rd) {
    if (!fn_glTexEnvf) fn_glTexEnvf = (void(*)(GLenum, GLenum, GLfloat))VFLGLLookup("glTexEnvf");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glTexEnvf) fn_glTexEnvf(target, pname, param);
}

/* glTexEnvfv */
static void (*fn_glTexEnvfv)(GLenum, GLenum, GLfloat*);
static void disp_glTexEnvfv(VFLStubReader *rd) {
    if (!fn_glTexEnvfv) fn_glTexEnvfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glTexEnvfv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexEnvfv) fn_glTexEnvfv(target, pname, params);
}

/* glTexEnvi */
static void (*fn_glTexEnvi)(GLenum, GLenum, GLint);
static void disp_glTexEnvi(VFLStubReader *rd) {
    if (!fn_glTexEnvi) fn_glTexEnvi = (void(*)(GLenum, GLenum, GLint))VFLGLLookup("glTexEnvi");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glTexEnvi) fn_glTexEnvi(target, pname, param);
}

/* glTexEnviv */
static void (*fn_glTexEnviv)(GLenum, GLenum, GLint*);
static void disp_glTexEnviv(VFLStubReader *rd) {
    if (!fn_glTexEnviv) fn_glTexEnviv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glTexEnviv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexEnviv) fn_glTexEnviv(target, pname, params);
}

/* glTexGend */
static void (*fn_glTexGend)(GLenum, GLenum, GLdouble);
static void disp_glTexGend(VFLStubReader *rd) {
    if (!fn_glTexGend) fn_glTexGend = (void(*)(GLenum, GLenum, GLdouble))VFLGLLookup("glTexGend");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLdouble param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glTexGend) fn_glTexGend(coord, pname, param);
}

/* glTexGendv */
static void (*fn_glTexGendv)(GLenum, GLenum, GLdouble*);
static void disp_glTexGendv(VFLStubReader *rd) {
    if (!fn_glTexGendv) fn_glTexGendv = (void(*)(GLenum, GLenum, GLdouble*))VFLGLLookup("glTexGendv");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLdouble *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexGendv) fn_glTexGendv(coord, pname, params);
}

/* glTexGenf */
static void (*fn_glTexGenf)(GLenum, GLenum, GLfloat);
static void disp_glTexGenf(VFLStubReader *rd) {
    if (!fn_glTexGenf) fn_glTexGenf = (void(*)(GLenum, GLenum, GLfloat))VFLGLLookup("glTexGenf");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glTexGenf) fn_glTexGenf(coord, pname, param);
}

/* glTexGenfv */
static void (*fn_glTexGenfv)(GLenum, GLenum, GLfloat*);
static void disp_glTexGenfv(VFLStubReader *rd) {
    if (!fn_glTexGenfv) fn_glTexGenfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glTexGenfv");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexGenfv) fn_glTexGenfv(coord, pname, params);
}

/* glTexGeni */
static void (*fn_glTexGeni)(GLenum, GLenum, GLint);
static void disp_glTexGeni(VFLStubReader *rd) {
    if (!fn_glTexGeni) fn_glTexGeni = (void(*)(GLenum, GLenum, GLint))VFLGLLookup("glTexGeni");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glTexGeni) fn_glTexGeni(coord, pname, param);
}

/* glTexGeniv */
static void (*fn_glTexGeniv)(GLenum, GLenum, GLint*);
static void disp_glTexGeniv(VFLStubReader *rd) {
    if (!fn_glTexGeniv) fn_glTexGeniv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glTexGeniv");
    GLenum coord;
    VFL_READ_SCALAR(rd, &coord, sizeof(coord));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexGeniv) fn_glTexGeniv(coord, pname, params);
}

/* glTexImage1D */
static void (*fn_glTexImage1D)(GLenum, GLint, GLint, GLsizei, GLint, GLenum, GLenum, GLvoid*);
static void disp_glTexImage1D(VFLStubReader *rd) {
    if (!fn_glTexImage1D) fn_glTexImage1D = (void(*)(GLenum, GLint, GLint, GLsizei, GLint, GLenum, GLenum, GLvoid*))VFLGLLookup("glTexImage1D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLint border;
    VFL_READ_SCALAR(rd, &border, sizeof(border));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glTexImage1D) fn_glTexImage1D(target, level, internalformat, width, border, format, type, pixels);
}

/* glTexImage2D */
static void (*fn_glTexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, GLvoid*);
static void disp_glTexImage2D(VFLStubReader *rd) {
    if (!fn_glTexImage2D) fn_glTexImage2D = (void(*)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, GLvoid*))VFLGLLookup("glTexImage2D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLint border;
    VFL_READ_SCALAR(rd, &border, sizeof(border));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glTexImage2D) fn_glTexImage2D(target, level, internalformat, width, height, border, format, type, pixels);
}

/* glTexImage2DMultisample */
static void (*fn_glTexImage2DMultisample)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLboolean);
static void disp_glTexImage2DMultisample(VFLStubReader *rd) {
    if (!fn_glTexImage2DMultisample) fn_glTexImage2DMultisample = (void(*)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLboolean))VFLGLLookup("glTexImage2DMultisample");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLsizei samples;
    VFL_READ_SCALAR(rd, &samples, sizeof(samples));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLboolean fixedsamplelocations;
    VFL_READ_SCALAR(rd, &fixedsamplelocations, sizeof(fixedsamplelocations));
    if (fn_glTexImage2DMultisample) fn_glTexImage2DMultisample(target, samples, internalformat, width, height, fixedsamplelocations);
}

/* glTexImage3D */
static void (*fn_glTexImage3D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLsizei, GLint, GLenum, GLenum, GLvoid*);
static void disp_glTexImage3D(VFLStubReader *rd) {
    if (!fn_glTexImage3D) fn_glTexImage3D = (void(*)(GLenum, GLint, GLint, GLsizei, GLsizei, GLsizei, GLint, GLenum, GLenum, GLvoid*))VFLGLLookup("glTexImage3D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLsizei depth;
    VFL_READ_SCALAR(rd, &depth, sizeof(depth));
    GLint border;
    VFL_READ_SCALAR(rd, &border, sizeof(border));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glTexImage3D) fn_glTexImage3D(target, level, internalformat, width, height, depth, border, format, type, pixels);
}

/* glTexImage3DMultisample */
static void (*fn_glTexImage3DMultisample)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLsizei, GLboolean);
static void disp_glTexImage3DMultisample(VFLStubReader *rd) {
    if (!fn_glTexImage3DMultisample) fn_glTexImage3DMultisample = (void(*)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLsizei, GLboolean))VFLGLLookup("glTexImage3DMultisample");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLsizei samples;
    VFL_READ_SCALAR(rd, &samples, sizeof(samples));
    GLenum internalformat;
    VFL_READ_SCALAR(rd, &internalformat, sizeof(internalformat));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLsizei depth;
    VFL_READ_SCALAR(rd, &depth, sizeof(depth));
    GLboolean fixedsamplelocations;
    VFL_READ_SCALAR(rd, &fixedsamplelocations, sizeof(fixedsamplelocations));
    if (fn_glTexImage3DMultisample) fn_glTexImage3DMultisample(target, samples, internalformat, width, height, depth, fixedsamplelocations);
}

/* glTexParameterIiv */
static void (*fn_glTexParameterIiv)(GLenum, GLenum, GLint*);
static void disp_glTexParameterIiv(VFLStubReader *rd) {
    if (!fn_glTexParameterIiv) fn_glTexParameterIiv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glTexParameterIiv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexParameterIiv) fn_glTexParameterIiv(target, pname, params);
}

/* glTexParameterIuiv */
static void (*fn_glTexParameterIuiv)(GLenum, GLenum, GLuint*);
static void disp_glTexParameterIuiv(VFLStubReader *rd) {
    if (!fn_glTexParameterIuiv) fn_glTexParameterIuiv = (void(*)(GLenum, GLenum, GLuint*))VFLGLLookup("glTexParameterIuiv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLuint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexParameterIuiv) fn_glTexParameterIuiv(target, pname, params);
}

/* glTexParameterf */
static void (*fn_glTexParameterf)(GLenum, GLenum, GLfloat);
static void disp_glTexParameterf(VFLStubReader *rd) {
    if (!fn_glTexParameterf) fn_glTexParameterf = (void(*)(GLenum, GLenum, GLfloat))VFLGLLookup("glTexParameterf");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glTexParameterf) fn_glTexParameterf(target, pname, param);
}

/* glTexParameterfv */
static void (*fn_glTexParameterfv)(GLenum, GLenum, GLfloat*);
static void disp_glTexParameterfv(VFLStubReader *rd) {
    if (!fn_glTexParameterfv) fn_glTexParameterfv = (void(*)(GLenum, GLenum, GLfloat*))VFLGLLookup("glTexParameterfv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLfloat *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexParameterfv) fn_glTexParameterfv(target, pname, params);
}

/* glTexParameteri */
static void (*fn_glTexParameteri)(GLenum, GLenum, GLint);
static void disp_glTexParameteri(VFLStubReader *rd) {
    if (!fn_glTexParameteri) fn_glTexParameteri = (void(*)(GLenum, GLenum, GLint))VFLGLLookup("glTexParameteri");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint param;
    VFL_READ_SCALAR(rd, &param, sizeof(param));
    if (fn_glTexParameteri) fn_glTexParameteri(target, pname, param);
}

/* glTexParameteriv */
static void (*fn_glTexParameteriv)(GLenum, GLenum, GLint*);
static void disp_glTexParameteriv(VFLStubReader *rd) {
    if (!fn_glTexParameteriv) fn_glTexParameteriv = (void(*)(GLenum, GLenum, GLint*))VFLGLLookup("glTexParameteriv");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLenum pname;
    VFL_READ_SCALAR(rd, &pname, sizeof(pname));
    GLint *params = NULL;
    VFL_READ_PTR(rd, (void**)&params);
    if (fn_glTexParameteriv) fn_glTexParameteriv(target, pname, params);
}

/* glTexSubImage1D */
static void (*fn_glTexSubImage1D)(GLenum, GLint, GLint, GLsizei, GLenum, GLenum, GLvoid*);
static void disp_glTexSubImage1D(VFLStubReader *rd) {
    if (!fn_glTexSubImage1D) fn_glTexSubImage1D = (void(*)(GLenum, GLint, GLint, GLsizei, GLenum, GLenum, GLvoid*))VFLGLLookup("glTexSubImage1D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glTexSubImage1D) fn_glTexSubImage1D(target, level, xoffset, width, format, type, pixels);
}

/* glTexSubImage2D */
static void (*fn_glTexSubImage2D)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, GLvoid*);
static void disp_glTexSubImage2D(VFLStubReader *rd) {
    if (!fn_glTexSubImage2D) fn_glTexSubImage2D = (void(*)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, GLvoid*))VFLGLLookup("glTexSubImage2D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLint yoffset;
    VFL_READ_SCALAR(rd, &yoffset, sizeof(yoffset));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glTexSubImage2D) fn_glTexSubImage2D(target, level, xoffset, yoffset, width, height, format, type, pixels);
}

/* glTexSubImage3D */
static void (*fn_glTexSubImage3D)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLenum, GLvoid*);
static void disp_glTexSubImage3D(VFLStubReader *rd) {
    if (!fn_glTexSubImage3D) fn_glTexSubImage3D = (void(*)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLenum, GLvoid*))VFLGLLookup("glTexSubImage3D");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    GLint level;
    VFL_READ_SCALAR(rd, &level, sizeof(level));
    GLint xoffset;
    VFL_READ_SCALAR(rd, &xoffset, sizeof(xoffset));
    GLint yoffset;
    VFL_READ_SCALAR(rd, &yoffset, sizeof(yoffset));
    GLint zoffset;
    VFL_READ_SCALAR(rd, &zoffset, sizeof(zoffset));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    GLsizei depth;
    VFL_READ_SCALAR(rd, &depth, sizeof(depth));
    GLenum format;
    VFL_READ_SCALAR(rd, &format, sizeof(format));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLvoid *pixels = NULL;
    VFL_READ_PTR(rd, (void**)&pixels);
    if (fn_glTexSubImage3D) fn_glTexSubImage3D(target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, pixels);
}

/* glTransformFeedbackVaryings */
static void (*fn_glTransformFeedbackVaryings)(GLuint, GLsizei, GLchar**, GLenum);
static void disp_glTransformFeedbackVaryings(VFLStubReader *rd) {
    if (!fn_glTransformFeedbackVaryings) fn_glTransformFeedbackVaryings = (void(*)(GLuint, GLsizei, GLchar**, GLenum))VFLGLLookup("glTransformFeedbackVaryings");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLchar *varyings = NULL;
    VFL_READ_PTR(rd, (void**)&varyings);
    GLenum bufferMode;
    VFL_READ_SCALAR(rd, &bufferMode, sizeof(bufferMode));
    if (fn_glTransformFeedbackVaryings) fn_glTransformFeedbackVaryings(program, count, varyings, bufferMode);
}

/* glTranslated */
static void (*fn_glTranslated)(GLdouble, GLdouble, GLdouble);
static void disp_glTranslated(VFLStubReader *rd) {
    if (!fn_glTranslated) fn_glTranslated = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glTranslated");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glTranslated) fn_glTranslated(x, y, z);
}

/* glTranslatef */
static void (*fn_glTranslatef)(GLfloat, GLfloat, GLfloat);
static void disp_glTranslatef(VFLStubReader *rd) {
    if (!fn_glTranslatef) fn_glTranslatef = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glTranslatef");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glTranslatef) fn_glTranslatef(x, y, z);
}

/* glUniform1f */
static void (*fn_glUniform1f)(GLint, GLfloat);
static void disp_glUniform1f(VFLStubReader *rd) {
    if (!fn_glUniform1f) fn_glUniform1f = (void(*)(GLint, GLfloat))VFLGLLookup("glUniform1f");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLfloat v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    if (fn_glUniform1f) fn_glUniform1f(location, v0);
}

/* glUniform1fv */
static void (*fn_glUniform1fv)(GLint, GLsizei, GLfloat*);
static void disp_glUniform1fv(VFLStubReader *rd) {
    if (!fn_glUniform1fv) fn_glUniform1fv = (void(*)(GLint, GLsizei, GLfloat*))VFLGLLookup("glUniform1fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform1fv) fn_glUniform1fv(location, count, value);
}

/* glUniform1i */
static void (*fn_glUniform1i)(GLint, GLint);
static void disp_glUniform1i(VFLStubReader *rd) {
    if (!fn_glUniform1i) fn_glUniform1i = (void(*)(GLint, GLint))VFLGLLookup("glUniform1i");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLint v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    if (fn_glUniform1i) fn_glUniform1i(location, v0);
}

/* glUniform1iv */
static void (*fn_glUniform1iv)(GLint, GLsizei, GLint*);
static void disp_glUniform1iv(VFLStubReader *rd) {
    if (!fn_glUniform1iv) fn_glUniform1iv = (void(*)(GLint, GLsizei, GLint*))VFLGLLookup("glUniform1iv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform1iv) fn_glUniform1iv(location, count, value);
}

/* glUniform1ui */
static void (*fn_glUniform1ui)(GLint, GLuint);
static void disp_glUniform1ui(VFLStubReader *rd) {
    if (!fn_glUniform1ui) fn_glUniform1ui = (void(*)(GLint, GLuint))VFLGLLookup("glUniform1ui");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLuint v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    if (fn_glUniform1ui) fn_glUniform1ui(location, v0);
}

/* glUniform1uiv */
static void (*fn_glUniform1uiv)(GLint, GLsizei, GLuint*);
static void disp_glUniform1uiv(VFLStubReader *rd) {
    if (!fn_glUniform1uiv) fn_glUniform1uiv = (void(*)(GLint, GLsizei, GLuint*))VFLGLLookup("glUniform1uiv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLuint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform1uiv) fn_glUniform1uiv(location, count, value);
}

/* glUniform2f */
static void (*fn_glUniform2f)(GLint, GLfloat, GLfloat);
static void disp_glUniform2f(VFLStubReader *rd) {
    if (!fn_glUniform2f) fn_glUniform2f = (void(*)(GLint, GLfloat, GLfloat))VFLGLLookup("glUniform2f");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLfloat v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLfloat v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    if (fn_glUniform2f) fn_glUniform2f(location, v0, v1);
}

/* glUniform2fv */
static void (*fn_glUniform2fv)(GLint, GLsizei, GLfloat*);
static void disp_glUniform2fv(VFLStubReader *rd) {
    if (!fn_glUniform2fv) fn_glUniform2fv = (void(*)(GLint, GLsizei, GLfloat*))VFLGLLookup("glUniform2fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform2fv) fn_glUniform2fv(location, count, value);
}

/* glUniform2i */
static void (*fn_glUniform2i)(GLint, GLint, GLint);
static void disp_glUniform2i(VFLStubReader *rd) {
    if (!fn_glUniform2i) fn_glUniform2i = (void(*)(GLint, GLint, GLint))VFLGLLookup("glUniform2i");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLint v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLint v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    if (fn_glUniform2i) fn_glUniform2i(location, v0, v1);
}

/* glUniform2iv */
static void (*fn_glUniform2iv)(GLint, GLsizei, GLint*);
static void disp_glUniform2iv(VFLStubReader *rd) {
    if (!fn_glUniform2iv) fn_glUniform2iv = (void(*)(GLint, GLsizei, GLint*))VFLGLLookup("glUniform2iv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform2iv) fn_glUniform2iv(location, count, value);
}

/* glUniform2ui */
static void (*fn_glUniform2ui)(GLint, GLuint, GLuint);
static void disp_glUniform2ui(VFLStubReader *rd) {
    if (!fn_glUniform2ui) fn_glUniform2ui = (void(*)(GLint, GLuint, GLuint))VFLGLLookup("glUniform2ui");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLuint v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLuint v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    if (fn_glUniform2ui) fn_glUniform2ui(location, v0, v1);
}

/* glUniform2uiv */
static void (*fn_glUniform2uiv)(GLint, GLsizei, GLuint*);
static void disp_glUniform2uiv(VFLStubReader *rd) {
    if (!fn_glUniform2uiv) fn_glUniform2uiv = (void(*)(GLint, GLsizei, GLuint*))VFLGLLookup("glUniform2uiv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLuint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform2uiv) fn_glUniform2uiv(location, count, value);
}

/* glUniform3f */
static void (*fn_glUniform3f)(GLint, GLfloat, GLfloat, GLfloat);
static void disp_glUniform3f(VFLStubReader *rd) {
    if (!fn_glUniform3f) fn_glUniform3f = (void(*)(GLint, GLfloat, GLfloat, GLfloat))VFLGLLookup("glUniform3f");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLfloat v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLfloat v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLfloat v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    if (fn_glUniform3f) fn_glUniform3f(location, v0, v1, v2);
}

/* glUniform3fv */
static void (*fn_glUniform3fv)(GLint, GLsizei, GLfloat*);
static void disp_glUniform3fv(VFLStubReader *rd) {
    if (!fn_glUniform3fv) fn_glUniform3fv = (void(*)(GLint, GLsizei, GLfloat*))VFLGLLookup("glUniform3fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform3fv) fn_glUniform3fv(location, count, value);
}

/* glUniform3i */
static void (*fn_glUniform3i)(GLint, GLint, GLint, GLint);
static void disp_glUniform3i(VFLStubReader *rd) {
    if (!fn_glUniform3i) fn_glUniform3i = (void(*)(GLint, GLint, GLint, GLint))VFLGLLookup("glUniform3i");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLint v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLint v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLint v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    if (fn_glUniform3i) fn_glUniform3i(location, v0, v1, v2);
}

/* glUniform3iv */
static void (*fn_glUniform3iv)(GLint, GLsizei, GLint*);
static void disp_glUniform3iv(VFLStubReader *rd) {
    if (!fn_glUniform3iv) fn_glUniform3iv = (void(*)(GLint, GLsizei, GLint*))VFLGLLookup("glUniform3iv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform3iv) fn_glUniform3iv(location, count, value);
}

/* glUniform3ui */
static void (*fn_glUniform3ui)(GLint, GLuint, GLuint, GLuint);
static void disp_glUniform3ui(VFLStubReader *rd) {
    if (!fn_glUniform3ui) fn_glUniform3ui = (void(*)(GLint, GLuint, GLuint, GLuint))VFLGLLookup("glUniform3ui");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLuint v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLuint v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLuint v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    if (fn_glUniform3ui) fn_glUniform3ui(location, v0, v1, v2);
}

/* glUniform3uiv */
static void (*fn_glUniform3uiv)(GLint, GLsizei, GLuint*);
static void disp_glUniform3uiv(VFLStubReader *rd) {
    if (!fn_glUniform3uiv) fn_glUniform3uiv = (void(*)(GLint, GLsizei, GLuint*))VFLGLLookup("glUniform3uiv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLuint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform3uiv) fn_glUniform3uiv(location, count, value);
}

/* glUniform4f */
static void (*fn_glUniform4f)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glUniform4f(VFLStubReader *rd) {
    if (!fn_glUniform4f) fn_glUniform4f = (void(*)(GLint, GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glUniform4f");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLfloat v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLfloat v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLfloat v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    GLfloat v3;
    VFL_READ_SCALAR(rd, &v3, sizeof(v3));
    if (fn_glUniform4f) fn_glUniform4f(location, v0, v1, v2, v3);
}

/* glUniform4fv */
static void (*fn_glUniform4fv)(GLint, GLsizei, GLfloat*);
static void disp_glUniform4fv(VFLStubReader *rd) {
    if (!fn_glUniform4fv) fn_glUniform4fv = (void(*)(GLint, GLsizei, GLfloat*))VFLGLLookup("glUniform4fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform4fv) fn_glUniform4fv(location, count, value);
}

/* glUniform4i */
static void (*fn_glUniform4i)(GLint, GLint, GLint, GLint, GLint);
static void disp_glUniform4i(VFLStubReader *rd) {
    if (!fn_glUniform4i) fn_glUniform4i = (void(*)(GLint, GLint, GLint, GLint, GLint))VFLGLLookup("glUniform4i");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLint v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLint v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLint v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    GLint v3;
    VFL_READ_SCALAR(rd, &v3, sizeof(v3));
    if (fn_glUniform4i) fn_glUniform4i(location, v0, v1, v2, v3);
}

/* glUniform4iv */
static void (*fn_glUniform4iv)(GLint, GLsizei, GLint*);
static void disp_glUniform4iv(VFLStubReader *rd) {
    if (!fn_glUniform4iv) fn_glUniform4iv = (void(*)(GLint, GLsizei, GLint*))VFLGLLookup("glUniform4iv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform4iv) fn_glUniform4iv(location, count, value);
}

/* glUniform4ui */
static void (*fn_glUniform4ui)(GLint, GLuint, GLuint, GLuint, GLuint);
static void disp_glUniform4ui(VFLStubReader *rd) {
    if (!fn_glUniform4ui) fn_glUniform4ui = (void(*)(GLint, GLuint, GLuint, GLuint, GLuint))VFLGLLookup("glUniform4ui");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLuint v0;
    VFL_READ_SCALAR(rd, &v0, sizeof(v0));
    GLuint v1;
    VFL_READ_SCALAR(rd, &v1, sizeof(v1));
    GLuint v2;
    VFL_READ_SCALAR(rd, &v2, sizeof(v2));
    GLuint v3;
    VFL_READ_SCALAR(rd, &v3, sizeof(v3));
    if (fn_glUniform4ui) fn_glUniform4ui(location, v0, v1, v2, v3);
}

/* glUniform4uiv */
static void (*fn_glUniform4uiv)(GLint, GLsizei, GLuint*);
static void disp_glUniform4uiv(VFLStubReader *rd) {
    if (!fn_glUniform4uiv) fn_glUniform4uiv = (void(*)(GLint, GLsizei, GLuint*))VFLGLLookup("glUniform4uiv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLuint *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniform4uiv) fn_glUniform4uiv(location, count, value);
}

/* glUniformBlockBinding */
static void (*fn_glUniformBlockBinding)(GLuint, GLuint, GLuint);
static void disp_glUniformBlockBinding(VFLStubReader *rd) {
    if (!fn_glUniformBlockBinding) fn_glUniformBlockBinding = (void(*)(GLuint, GLuint, GLuint))VFLGLLookup("glUniformBlockBinding");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    GLuint uniformBlockIndex;
    VFL_READ_SCALAR(rd, &uniformBlockIndex, sizeof(uniformBlockIndex));
    GLuint uniformBlockBinding;
    VFL_READ_SCALAR(rd, &uniformBlockBinding, sizeof(uniformBlockBinding));
    if (fn_glUniformBlockBinding) fn_glUniformBlockBinding(program, uniformBlockIndex, uniformBlockBinding);
}

/* glUniformMatrix2fv */
static void (*fn_glUniformMatrix2fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix2fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix2fv) fn_glUniformMatrix2fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix2fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix2fv) fn_glUniformMatrix2fv(location, count, transpose, value);
}

/* glUniformMatrix2x3fv */
static void (*fn_glUniformMatrix2x3fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix2x3fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix2x3fv) fn_glUniformMatrix2x3fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix2x3fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix2x3fv) fn_glUniformMatrix2x3fv(location, count, transpose, value);
}

/* glUniformMatrix2x4fv */
static void (*fn_glUniformMatrix2x4fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix2x4fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix2x4fv) fn_glUniformMatrix2x4fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix2x4fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix2x4fv) fn_glUniformMatrix2x4fv(location, count, transpose, value);
}

/* glUniformMatrix3fv */
static void (*fn_glUniformMatrix3fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix3fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix3fv) fn_glUniformMatrix3fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix3fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix3fv) fn_glUniformMatrix3fv(location, count, transpose, value);
}

/* glUniformMatrix3x2fv */
static void (*fn_glUniformMatrix3x2fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix3x2fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix3x2fv) fn_glUniformMatrix3x2fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix3x2fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix3x2fv) fn_glUniformMatrix3x2fv(location, count, transpose, value);
}

/* glUniformMatrix3x4fv */
static void (*fn_glUniformMatrix3x4fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix3x4fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix3x4fv) fn_glUniformMatrix3x4fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix3x4fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix3x4fv) fn_glUniformMatrix3x4fv(location, count, transpose, value);
}

/* glUniformMatrix4fv */
static void (*fn_glUniformMatrix4fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix4fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix4fv) fn_glUniformMatrix4fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix4fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix4fv) fn_glUniformMatrix4fv(location, count, transpose, value);
}

/* glUniformMatrix4x2fv */
static void (*fn_glUniformMatrix4x2fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix4x2fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix4x2fv) fn_glUniformMatrix4x2fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix4x2fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix4x2fv) fn_glUniformMatrix4x2fv(location, count, transpose, value);
}

/* glUniformMatrix4x3fv */
static void (*fn_glUniformMatrix4x3fv)(GLint, GLsizei, GLboolean, GLfloat*);
static void disp_glUniformMatrix4x3fv(VFLStubReader *rd) {
    if (!fn_glUniformMatrix4x3fv) fn_glUniformMatrix4x3fv = (void(*)(GLint, GLsizei, GLboolean, GLfloat*))VFLGLLookup("glUniformMatrix4x3fv");
    GLint location;
    VFL_READ_SCALAR(rd, &location, sizeof(location));
    GLsizei count;
    VFL_READ_SCALAR(rd, &count, sizeof(count));
    GLboolean transpose;
    VFL_READ_SCALAR(rd, &transpose, sizeof(transpose));
    GLfloat *value = NULL;
    VFL_READ_PTR(rd, (void**)&value);
    if (fn_glUniformMatrix4x3fv) fn_glUniformMatrix4x3fv(location, count, transpose, value);
}

/* glUnmapBuffer */
static GLboolean (*fn_glUnmapBuffer)(GLenum);
static void disp_glUnmapBuffer(VFLStubReader *rd) {
    if (!fn_glUnmapBuffer) fn_glUnmapBuffer = (GLboolean(*)(GLenum))VFLGLLookup("glUnmapBuffer");
    GLenum target;
    VFL_READ_SCALAR(rd, &target, sizeof(target));
    if (fn_glUnmapBuffer) { GLboolean _r = fn_glUnmapBuffer(target); VFL_SET_RESULT(&_r, sizeof(_r)); }
}

/* glUseProgram */
static void (*fn_glUseProgram)(GLuint);
static void disp_glUseProgram(VFLStubReader *rd) {
    if (!fn_glUseProgram) fn_glUseProgram = (void(*)(GLuint))VFLGLLookup("glUseProgram");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    if (fn_glUseProgram) fn_glUseProgram(program);
}

/* glValidateProgram */
static void (*fn_glValidateProgram)(GLuint);
static void disp_glValidateProgram(VFLStubReader *rd) {
    if (!fn_glValidateProgram) fn_glValidateProgram = (void(*)(GLuint))VFLGLLookup("glValidateProgram");
    GLuint program;
    VFL_READ_SCALAR(rd, &program, sizeof(program));
    if (fn_glValidateProgram) fn_glValidateProgram(program);
}

/* glVertex2d */
static void (*fn_glVertex2d)(GLdouble, GLdouble);
static void disp_glVertex2d(VFLStubReader *rd) {
    if (!fn_glVertex2d) fn_glVertex2d = (void(*)(GLdouble, GLdouble))VFLGLLookup("glVertex2d");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertex2d) fn_glVertex2d(x, y);
}

/* glVertex2dv */
static void (*fn_glVertex2dv)(GLdouble*);
static void disp_glVertex2dv(VFLStubReader *rd) {
    if (!fn_glVertex2dv) fn_glVertex2dv = (void(*)(GLdouble*))VFLGLLookup("glVertex2dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex2dv) fn_glVertex2dv(v);
}

/* glVertex2f */
static void (*fn_glVertex2f)(GLfloat, GLfloat);
static void disp_glVertex2f(VFLStubReader *rd) {
    if (!fn_glVertex2f) fn_glVertex2f = (void(*)(GLfloat, GLfloat))VFLGLLookup("glVertex2f");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertex2f) fn_glVertex2f(x, y);
}

/* glVertex2fv */
static void (*fn_glVertex2fv)(GLfloat*);
static void disp_glVertex2fv(VFLStubReader *rd) {
    if (!fn_glVertex2fv) fn_glVertex2fv = (void(*)(GLfloat*))VFLGLLookup("glVertex2fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex2fv) fn_glVertex2fv(v);
}

/* glVertex2i */
static void (*fn_glVertex2i)(GLint, GLint);
static void disp_glVertex2i(VFLStubReader *rd) {
    if (!fn_glVertex2i) fn_glVertex2i = (void(*)(GLint, GLint))VFLGLLookup("glVertex2i");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertex2i) fn_glVertex2i(x, y);
}

/* glVertex2iv */
static void (*fn_glVertex2iv)(GLint*);
static void disp_glVertex2iv(VFLStubReader *rd) {
    if (!fn_glVertex2iv) fn_glVertex2iv = (void(*)(GLint*))VFLGLLookup("glVertex2iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex2iv) fn_glVertex2iv(v);
}

/* glVertex2s */
static void (*fn_glVertex2s)(GLshort, GLshort);
static void disp_glVertex2s(VFLStubReader *rd) {
    if (!fn_glVertex2s) fn_glVertex2s = (void(*)(GLshort, GLshort))VFLGLLookup("glVertex2s");
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertex2s) fn_glVertex2s(x, y);
}

/* glVertex2sv */
static void (*fn_glVertex2sv)(GLshort*);
static void disp_glVertex2sv(VFLStubReader *rd) {
    if (!fn_glVertex2sv) fn_glVertex2sv = (void(*)(GLshort*))VFLGLLookup("glVertex2sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex2sv) fn_glVertex2sv(v);
}

/* glVertex3d */
static void (*fn_glVertex3d)(GLdouble, GLdouble, GLdouble);
static void disp_glVertex3d(VFLStubReader *rd) {
    if (!fn_glVertex3d) fn_glVertex3d = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glVertex3d");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertex3d) fn_glVertex3d(x, y, z);
}

/* glVertex3dv */
static void (*fn_glVertex3dv)(GLdouble*);
static void disp_glVertex3dv(VFLStubReader *rd) {
    if (!fn_glVertex3dv) fn_glVertex3dv = (void(*)(GLdouble*))VFLGLLookup("glVertex3dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex3dv) fn_glVertex3dv(v);
}

/* glVertex3f */
static void (*fn_glVertex3f)(GLfloat, GLfloat, GLfloat);
static void disp_glVertex3f(VFLStubReader *rd) {
    if (!fn_glVertex3f) fn_glVertex3f = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glVertex3f");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertex3f) fn_glVertex3f(x, y, z);
}

/* glVertex3fv */
static void (*fn_glVertex3fv)(GLfloat*);
static void disp_glVertex3fv(VFLStubReader *rd) {
    if (!fn_glVertex3fv) fn_glVertex3fv = (void(*)(GLfloat*))VFLGLLookup("glVertex3fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex3fv) fn_glVertex3fv(v);
}

/* glVertex3i */
static void (*fn_glVertex3i)(GLint, GLint, GLint);
static void disp_glVertex3i(VFLStubReader *rd) {
    if (!fn_glVertex3i) fn_glVertex3i = (void(*)(GLint, GLint, GLint))VFLGLLookup("glVertex3i");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertex3i) fn_glVertex3i(x, y, z);
}

/* glVertex3iv */
static void (*fn_glVertex3iv)(GLint*);
static void disp_glVertex3iv(VFLStubReader *rd) {
    if (!fn_glVertex3iv) fn_glVertex3iv = (void(*)(GLint*))VFLGLLookup("glVertex3iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex3iv) fn_glVertex3iv(v);
}

/* glVertex3s */
static void (*fn_glVertex3s)(GLshort, GLshort, GLshort);
static void disp_glVertex3s(VFLStubReader *rd) {
    if (!fn_glVertex3s) fn_glVertex3s = (void(*)(GLshort, GLshort, GLshort))VFLGLLookup("glVertex3s");
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLshort z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertex3s) fn_glVertex3s(x, y, z);
}

/* glVertex3sv */
static void (*fn_glVertex3sv)(GLshort*);
static void disp_glVertex3sv(VFLStubReader *rd) {
    if (!fn_glVertex3sv) fn_glVertex3sv = (void(*)(GLshort*))VFLGLLookup("glVertex3sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex3sv) fn_glVertex3sv(v);
}

/* glVertex4d */
static void (*fn_glVertex4d)(GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glVertex4d(VFLStubReader *rd) {
    if (!fn_glVertex4d) fn_glVertex4d = (void(*)(GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glVertex4d");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLdouble w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertex4d) fn_glVertex4d(x, y, z, w);
}

/* glVertex4dv */
static void (*fn_glVertex4dv)(GLdouble*);
static void disp_glVertex4dv(VFLStubReader *rd) {
    if (!fn_glVertex4dv) fn_glVertex4dv = (void(*)(GLdouble*))VFLGLLookup("glVertex4dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex4dv) fn_glVertex4dv(v);
}

/* glVertex4f */
static void (*fn_glVertex4f)(GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glVertex4f(VFLStubReader *rd) {
    if (!fn_glVertex4f) fn_glVertex4f = (void(*)(GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glVertex4f");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLfloat w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertex4f) fn_glVertex4f(x, y, z, w);
}

/* glVertex4fv */
static void (*fn_glVertex4fv)(GLfloat*);
static void disp_glVertex4fv(VFLStubReader *rd) {
    if (!fn_glVertex4fv) fn_glVertex4fv = (void(*)(GLfloat*))VFLGLLookup("glVertex4fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex4fv) fn_glVertex4fv(v);
}

/* glVertex4i */
static void (*fn_glVertex4i)(GLint, GLint, GLint, GLint);
static void disp_glVertex4i(VFLStubReader *rd) {
    if (!fn_glVertex4i) fn_glVertex4i = (void(*)(GLint, GLint, GLint, GLint))VFLGLLookup("glVertex4i");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLint w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertex4i) fn_glVertex4i(x, y, z, w);
}

/* glVertex4iv */
static void (*fn_glVertex4iv)(GLint*);
static void disp_glVertex4iv(VFLStubReader *rd) {
    if (!fn_glVertex4iv) fn_glVertex4iv = (void(*)(GLint*))VFLGLLookup("glVertex4iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex4iv) fn_glVertex4iv(v);
}

/* glVertex4s */
static void (*fn_glVertex4s)(GLshort, GLshort, GLshort, GLshort);
static void disp_glVertex4s(VFLStubReader *rd) {
    if (!fn_glVertex4s) fn_glVertex4s = (void(*)(GLshort, GLshort, GLshort, GLshort))VFLGLLookup("glVertex4s");
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLshort z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLshort w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertex4s) fn_glVertex4s(x, y, z, w);
}

/* glVertex4sv */
static void (*fn_glVertex4sv)(GLshort*);
static void disp_glVertex4sv(VFLStubReader *rd) {
    if (!fn_glVertex4sv) fn_glVertex4sv = (void(*)(GLshort*))VFLGLLookup("glVertex4sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertex4sv) fn_glVertex4sv(v);
}

/* glVertexAttrib1d */
static void (*fn_glVertexAttrib1d)(GLuint, GLdouble);
static void disp_glVertexAttrib1d(VFLStubReader *rd) {
    if (!fn_glVertexAttrib1d) fn_glVertexAttrib1d = (void(*)(GLuint, GLdouble))VFLGLLookup("glVertexAttrib1d");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    if (fn_glVertexAttrib1d) fn_glVertexAttrib1d(index, x);
}

/* glVertexAttrib1dv */
static void (*fn_glVertexAttrib1dv)(GLuint, GLdouble*);
static void disp_glVertexAttrib1dv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib1dv) fn_glVertexAttrib1dv = (void(*)(GLuint, GLdouble*))VFLGLLookup("glVertexAttrib1dv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib1dv) fn_glVertexAttrib1dv(index, v);
}

/* glVertexAttrib1f */
static void (*fn_glVertexAttrib1f)(GLuint, GLfloat);
static void disp_glVertexAttrib1f(VFLStubReader *rd) {
    if (!fn_glVertexAttrib1f) fn_glVertexAttrib1f = (void(*)(GLuint, GLfloat))VFLGLLookup("glVertexAttrib1f");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    if (fn_glVertexAttrib1f) fn_glVertexAttrib1f(index, x);
}

/* glVertexAttrib1fv */
static void (*fn_glVertexAttrib1fv)(GLuint, GLfloat*);
static void disp_glVertexAttrib1fv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib1fv) fn_glVertexAttrib1fv = (void(*)(GLuint, GLfloat*))VFLGLLookup("glVertexAttrib1fv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib1fv) fn_glVertexAttrib1fv(index, v);
}

/* glVertexAttrib1s */
static void (*fn_glVertexAttrib1s)(GLuint, GLshort);
static void disp_glVertexAttrib1s(VFLStubReader *rd) {
    if (!fn_glVertexAttrib1s) fn_glVertexAttrib1s = (void(*)(GLuint, GLshort))VFLGLLookup("glVertexAttrib1s");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    if (fn_glVertexAttrib1s) fn_glVertexAttrib1s(index, x);
}

/* glVertexAttrib1sv */
static void (*fn_glVertexAttrib1sv)(GLuint, GLshort*);
static void disp_glVertexAttrib1sv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib1sv) fn_glVertexAttrib1sv = (void(*)(GLuint, GLshort*))VFLGLLookup("glVertexAttrib1sv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib1sv) fn_glVertexAttrib1sv(index, v);
}

/* glVertexAttrib2d */
static void (*fn_glVertexAttrib2d)(GLuint, GLdouble, GLdouble);
static void disp_glVertexAttrib2d(VFLStubReader *rd) {
    if (!fn_glVertexAttrib2d) fn_glVertexAttrib2d = (void(*)(GLuint, GLdouble, GLdouble))VFLGLLookup("glVertexAttrib2d");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertexAttrib2d) fn_glVertexAttrib2d(index, x, y);
}

/* glVertexAttrib2dv */
static void (*fn_glVertexAttrib2dv)(GLuint, GLdouble*);
static void disp_glVertexAttrib2dv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib2dv) fn_glVertexAttrib2dv = (void(*)(GLuint, GLdouble*))VFLGLLookup("glVertexAttrib2dv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib2dv) fn_glVertexAttrib2dv(index, v);
}

/* glVertexAttrib2f */
static void (*fn_glVertexAttrib2f)(GLuint, GLfloat, GLfloat);
static void disp_glVertexAttrib2f(VFLStubReader *rd) {
    if (!fn_glVertexAttrib2f) fn_glVertexAttrib2f = (void(*)(GLuint, GLfloat, GLfloat))VFLGLLookup("glVertexAttrib2f");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertexAttrib2f) fn_glVertexAttrib2f(index, x, y);
}

/* glVertexAttrib2fv */
static void (*fn_glVertexAttrib2fv)(GLuint, GLfloat*);
static void disp_glVertexAttrib2fv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib2fv) fn_glVertexAttrib2fv = (void(*)(GLuint, GLfloat*))VFLGLLookup("glVertexAttrib2fv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib2fv) fn_glVertexAttrib2fv(index, v);
}

/* glVertexAttrib2s */
static void (*fn_glVertexAttrib2s)(GLuint, GLshort, GLshort);
static void disp_glVertexAttrib2s(VFLStubReader *rd) {
    if (!fn_glVertexAttrib2s) fn_glVertexAttrib2s = (void(*)(GLuint, GLshort, GLshort))VFLGLLookup("glVertexAttrib2s");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertexAttrib2s) fn_glVertexAttrib2s(index, x, y);
}

/* glVertexAttrib2sv */
static void (*fn_glVertexAttrib2sv)(GLuint, GLshort*);
static void disp_glVertexAttrib2sv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib2sv) fn_glVertexAttrib2sv = (void(*)(GLuint, GLshort*))VFLGLLookup("glVertexAttrib2sv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib2sv) fn_glVertexAttrib2sv(index, v);
}

/* glVertexAttrib3d */
static void (*fn_glVertexAttrib3d)(GLuint, GLdouble, GLdouble, GLdouble);
static void disp_glVertexAttrib3d(VFLStubReader *rd) {
    if (!fn_glVertexAttrib3d) fn_glVertexAttrib3d = (void(*)(GLuint, GLdouble, GLdouble, GLdouble))VFLGLLookup("glVertexAttrib3d");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertexAttrib3d) fn_glVertexAttrib3d(index, x, y, z);
}

/* glVertexAttrib3dv */
static void (*fn_glVertexAttrib3dv)(GLuint, GLdouble*);
static void disp_glVertexAttrib3dv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib3dv) fn_glVertexAttrib3dv = (void(*)(GLuint, GLdouble*))VFLGLLookup("glVertexAttrib3dv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib3dv) fn_glVertexAttrib3dv(index, v);
}

/* glVertexAttrib3f */
static void (*fn_glVertexAttrib3f)(GLuint, GLfloat, GLfloat, GLfloat);
static void disp_glVertexAttrib3f(VFLStubReader *rd) {
    if (!fn_glVertexAttrib3f) fn_glVertexAttrib3f = (void(*)(GLuint, GLfloat, GLfloat, GLfloat))VFLGLLookup("glVertexAttrib3f");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertexAttrib3f) fn_glVertexAttrib3f(index, x, y, z);
}

/* glVertexAttrib3fv */
static void (*fn_glVertexAttrib3fv)(GLuint, GLfloat*);
static void disp_glVertexAttrib3fv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib3fv) fn_glVertexAttrib3fv = (void(*)(GLuint, GLfloat*))VFLGLLookup("glVertexAttrib3fv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib3fv) fn_glVertexAttrib3fv(index, v);
}

/* glVertexAttrib3s */
static void (*fn_glVertexAttrib3s)(GLuint, GLshort, GLshort, GLshort);
static void disp_glVertexAttrib3s(VFLStubReader *rd) {
    if (!fn_glVertexAttrib3s) fn_glVertexAttrib3s = (void(*)(GLuint, GLshort, GLshort, GLshort))VFLGLLookup("glVertexAttrib3s");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLshort z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertexAttrib3s) fn_glVertexAttrib3s(index, x, y, z);
}

/* glVertexAttrib3sv */
static void (*fn_glVertexAttrib3sv)(GLuint, GLshort*);
static void disp_glVertexAttrib3sv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib3sv) fn_glVertexAttrib3sv = (void(*)(GLuint, GLshort*))VFLGLLookup("glVertexAttrib3sv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib3sv) fn_glVertexAttrib3sv(index, v);
}

/* glVertexAttrib4Nbv */
static void (*fn_glVertexAttrib4Nbv)(GLuint, GLbyte*);
static void disp_glVertexAttrib4Nbv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4Nbv) fn_glVertexAttrib4Nbv = (void(*)(GLuint, GLbyte*))VFLGLLookup("glVertexAttrib4Nbv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLbyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4Nbv) fn_glVertexAttrib4Nbv(index, v);
}

/* glVertexAttrib4Niv */
static void (*fn_glVertexAttrib4Niv)(GLuint, GLint*);
static void disp_glVertexAttrib4Niv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4Niv) fn_glVertexAttrib4Niv = (void(*)(GLuint, GLint*))VFLGLLookup("glVertexAttrib4Niv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4Niv) fn_glVertexAttrib4Niv(index, v);
}

/* glVertexAttrib4Nsv */
static void (*fn_glVertexAttrib4Nsv)(GLuint, GLshort*);
static void disp_glVertexAttrib4Nsv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4Nsv) fn_glVertexAttrib4Nsv = (void(*)(GLuint, GLshort*))VFLGLLookup("glVertexAttrib4Nsv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4Nsv) fn_glVertexAttrib4Nsv(index, v);
}

/* glVertexAttrib4Nub */
static void (*fn_glVertexAttrib4Nub)(GLuint, GLubyte, GLubyte, GLubyte, GLubyte);
static void disp_glVertexAttrib4Nub(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4Nub) fn_glVertexAttrib4Nub = (void(*)(GLuint, GLubyte, GLubyte, GLubyte, GLubyte))VFLGLLookup("glVertexAttrib4Nub");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLubyte x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLubyte y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLubyte z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLubyte w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertexAttrib4Nub) fn_glVertexAttrib4Nub(index, x, y, z, w);
}

/* glVertexAttrib4Nubv */
static void (*fn_glVertexAttrib4Nubv)(GLuint, GLubyte*);
static void disp_glVertexAttrib4Nubv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4Nubv) fn_glVertexAttrib4Nubv = (void(*)(GLuint, GLubyte*))VFLGLLookup("glVertexAttrib4Nubv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLubyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4Nubv) fn_glVertexAttrib4Nubv(index, v);
}

/* glVertexAttrib4Nuiv */
static void (*fn_glVertexAttrib4Nuiv)(GLuint, GLuint*);
static void disp_glVertexAttrib4Nuiv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4Nuiv) fn_glVertexAttrib4Nuiv = (void(*)(GLuint, GLuint*))VFLGLLookup("glVertexAttrib4Nuiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4Nuiv) fn_glVertexAttrib4Nuiv(index, v);
}

/* glVertexAttrib4Nusv */
static void (*fn_glVertexAttrib4Nusv)(GLuint, GLushort*);
static void disp_glVertexAttrib4Nusv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4Nusv) fn_glVertexAttrib4Nusv = (void(*)(GLuint, GLushort*))VFLGLLookup("glVertexAttrib4Nusv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLushort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4Nusv) fn_glVertexAttrib4Nusv(index, v);
}

/* glVertexAttrib4bv */
static void (*fn_glVertexAttrib4bv)(GLuint, GLbyte*);
static void disp_glVertexAttrib4bv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4bv) fn_glVertexAttrib4bv = (void(*)(GLuint, GLbyte*))VFLGLLookup("glVertexAttrib4bv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLbyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4bv) fn_glVertexAttrib4bv(index, v);
}

/* glVertexAttrib4d */
static void (*fn_glVertexAttrib4d)(GLuint, GLdouble, GLdouble, GLdouble, GLdouble);
static void disp_glVertexAttrib4d(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4d) fn_glVertexAttrib4d = (void(*)(GLuint, GLdouble, GLdouble, GLdouble, GLdouble))VFLGLLookup("glVertexAttrib4d");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLdouble w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertexAttrib4d) fn_glVertexAttrib4d(index, x, y, z, w);
}

/* glVertexAttrib4dv */
static void (*fn_glVertexAttrib4dv)(GLuint, GLdouble*);
static void disp_glVertexAttrib4dv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4dv) fn_glVertexAttrib4dv = (void(*)(GLuint, GLdouble*))VFLGLLookup("glVertexAttrib4dv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4dv) fn_glVertexAttrib4dv(index, v);
}

/* glVertexAttrib4f */
static void (*fn_glVertexAttrib4f)(GLuint, GLfloat, GLfloat, GLfloat, GLfloat);
static void disp_glVertexAttrib4f(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4f) fn_glVertexAttrib4f = (void(*)(GLuint, GLfloat, GLfloat, GLfloat, GLfloat))VFLGLLookup("glVertexAttrib4f");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLfloat w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertexAttrib4f) fn_glVertexAttrib4f(index, x, y, z, w);
}

/* glVertexAttrib4fv */
static void (*fn_glVertexAttrib4fv)(GLuint, GLfloat*);
static void disp_glVertexAttrib4fv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4fv) fn_glVertexAttrib4fv = (void(*)(GLuint, GLfloat*))VFLGLLookup("glVertexAttrib4fv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4fv) fn_glVertexAttrib4fv(index, v);
}

/* glVertexAttrib4iv */
static void (*fn_glVertexAttrib4iv)(GLuint, GLint*);
static void disp_glVertexAttrib4iv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4iv) fn_glVertexAttrib4iv = (void(*)(GLuint, GLint*))VFLGLLookup("glVertexAttrib4iv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4iv) fn_glVertexAttrib4iv(index, v);
}

/* glVertexAttrib4s */
static void (*fn_glVertexAttrib4s)(GLuint, GLshort, GLshort, GLshort, GLshort);
static void disp_glVertexAttrib4s(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4s) fn_glVertexAttrib4s = (void(*)(GLuint, GLshort, GLshort, GLshort, GLshort))VFLGLLookup("glVertexAttrib4s");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLshort z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLshort w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertexAttrib4s) fn_glVertexAttrib4s(index, x, y, z, w);
}

/* glVertexAttrib4sv */
static void (*fn_glVertexAttrib4sv)(GLuint, GLshort*);
static void disp_glVertexAttrib4sv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4sv) fn_glVertexAttrib4sv = (void(*)(GLuint, GLshort*))VFLGLLookup("glVertexAttrib4sv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4sv) fn_glVertexAttrib4sv(index, v);
}

/* glVertexAttrib4ubv */
static void (*fn_glVertexAttrib4ubv)(GLuint, GLubyte*);
static void disp_glVertexAttrib4ubv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4ubv) fn_glVertexAttrib4ubv = (void(*)(GLuint, GLubyte*))VFLGLLookup("glVertexAttrib4ubv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLubyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4ubv) fn_glVertexAttrib4ubv(index, v);
}

/* glVertexAttrib4uiv */
static void (*fn_glVertexAttrib4uiv)(GLuint, GLuint*);
static void disp_glVertexAttrib4uiv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4uiv) fn_glVertexAttrib4uiv = (void(*)(GLuint, GLuint*))VFLGLLookup("glVertexAttrib4uiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4uiv) fn_glVertexAttrib4uiv(index, v);
}

/* glVertexAttrib4usv */
static void (*fn_glVertexAttrib4usv)(GLuint, GLushort*);
static void disp_glVertexAttrib4usv(VFLStubReader *rd) {
    if (!fn_glVertexAttrib4usv) fn_glVertexAttrib4usv = (void(*)(GLuint, GLushort*))VFLGLLookup("glVertexAttrib4usv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLushort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttrib4usv) fn_glVertexAttrib4usv(index, v);
}

/* glVertexAttribI1i */
static void (*fn_glVertexAttribI1i)(GLuint, GLint);
static void disp_glVertexAttribI1i(VFLStubReader *rd) {
    if (!fn_glVertexAttribI1i) fn_glVertexAttribI1i = (void(*)(GLuint, GLint))VFLGLLookup("glVertexAttribI1i");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    if (fn_glVertexAttribI1i) fn_glVertexAttribI1i(index, x);
}

/* glVertexAttribI1iv */
static void (*fn_glVertexAttribI1iv)(GLuint, GLint*);
static void disp_glVertexAttribI1iv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI1iv) fn_glVertexAttribI1iv = (void(*)(GLuint, GLint*))VFLGLLookup("glVertexAttribI1iv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI1iv) fn_glVertexAttribI1iv(index, v);
}

/* glVertexAttribI1ui */
static void (*fn_glVertexAttribI1ui)(GLuint, GLuint);
static void disp_glVertexAttribI1ui(VFLStubReader *rd) {
    if (!fn_glVertexAttribI1ui) fn_glVertexAttribI1ui = (void(*)(GLuint, GLuint))VFLGLLookup("glVertexAttribI1ui");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    if (fn_glVertexAttribI1ui) fn_glVertexAttribI1ui(index, x);
}

/* glVertexAttribI1uiv */
static void (*fn_glVertexAttribI1uiv)(GLuint, GLuint*);
static void disp_glVertexAttribI1uiv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI1uiv) fn_glVertexAttribI1uiv = (void(*)(GLuint, GLuint*))VFLGLLookup("glVertexAttribI1uiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI1uiv) fn_glVertexAttribI1uiv(index, v);
}

/* glVertexAttribI2i */
static void (*fn_glVertexAttribI2i)(GLuint, GLint, GLint);
static void disp_glVertexAttribI2i(VFLStubReader *rd) {
    if (!fn_glVertexAttribI2i) fn_glVertexAttribI2i = (void(*)(GLuint, GLint, GLint))VFLGLLookup("glVertexAttribI2i");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertexAttribI2i) fn_glVertexAttribI2i(index, x, y);
}

/* glVertexAttribI2iv */
static void (*fn_glVertexAttribI2iv)(GLuint, GLint*);
static void disp_glVertexAttribI2iv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI2iv) fn_glVertexAttribI2iv = (void(*)(GLuint, GLint*))VFLGLLookup("glVertexAttribI2iv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI2iv) fn_glVertexAttribI2iv(index, v);
}

/* glVertexAttribI2ui */
static void (*fn_glVertexAttribI2ui)(GLuint, GLuint, GLuint);
static void disp_glVertexAttribI2ui(VFLStubReader *rd) {
    if (!fn_glVertexAttribI2ui) fn_glVertexAttribI2ui = (void(*)(GLuint, GLuint, GLuint))VFLGLLookup("glVertexAttribI2ui");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLuint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glVertexAttribI2ui) fn_glVertexAttribI2ui(index, x, y);
}

/* glVertexAttribI2uiv */
static void (*fn_glVertexAttribI2uiv)(GLuint, GLuint*);
static void disp_glVertexAttribI2uiv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI2uiv) fn_glVertexAttribI2uiv = (void(*)(GLuint, GLuint*))VFLGLLookup("glVertexAttribI2uiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI2uiv) fn_glVertexAttribI2uiv(index, v);
}

/* glVertexAttribI3i */
static void (*fn_glVertexAttribI3i)(GLuint, GLint, GLint, GLint);
static void disp_glVertexAttribI3i(VFLStubReader *rd) {
    if (!fn_glVertexAttribI3i) fn_glVertexAttribI3i = (void(*)(GLuint, GLint, GLint, GLint))VFLGLLookup("glVertexAttribI3i");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertexAttribI3i) fn_glVertexAttribI3i(index, x, y, z);
}

/* glVertexAttribI3iv */
static void (*fn_glVertexAttribI3iv)(GLuint, GLint*);
static void disp_glVertexAttribI3iv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI3iv) fn_glVertexAttribI3iv = (void(*)(GLuint, GLint*))VFLGLLookup("glVertexAttribI3iv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI3iv) fn_glVertexAttribI3iv(index, v);
}

/* glVertexAttribI3ui */
static void (*fn_glVertexAttribI3ui)(GLuint, GLuint, GLuint, GLuint);
static void disp_glVertexAttribI3ui(VFLStubReader *rd) {
    if (!fn_glVertexAttribI3ui) fn_glVertexAttribI3ui = (void(*)(GLuint, GLuint, GLuint, GLuint))VFLGLLookup("glVertexAttribI3ui");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLuint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLuint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glVertexAttribI3ui) fn_glVertexAttribI3ui(index, x, y, z);
}

/* glVertexAttribI3uiv */
static void (*fn_glVertexAttribI3uiv)(GLuint, GLuint*);
static void disp_glVertexAttribI3uiv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI3uiv) fn_glVertexAttribI3uiv = (void(*)(GLuint, GLuint*))VFLGLLookup("glVertexAttribI3uiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI3uiv) fn_glVertexAttribI3uiv(index, v);
}

/* glVertexAttribI4bv */
static void (*fn_glVertexAttribI4bv)(GLuint, GLbyte*);
static void disp_glVertexAttribI4bv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI4bv) fn_glVertexAttribI4bv = (void(*)(GLuint, GLbyte*))VFLGLLookup("glVertexAttribI4bv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLbyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI4bv) fn_glVertexAttribI4bv(index, v);
}

/* glVertexAttribI4i */
static void (*fn_glVertexAttribI4i)(GLuint, GLint, GLint, GLint, GLint);
static void disp_glVertexAttribI4i(VFLStubReader *rd) {
    if (!fn_glVertexAttribI4i) fn_glVertexAttribI4i = (void(*)(GLuint, GLint, GLint, GLint, GLint))VFLGLLookup("glVertexAttribI4i");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLint w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertexAttribI4i) fn_glVertexAttribI4i(index, x, y, z, w);
}

/* glVertexAttribI4iv */
static void (*fn_glVertexAttribI4iv)(GLuint, GLint*);
static void disp_glVertexAttribI4iv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI4iv) fn_glVertexAttribI4iv = (void(*)(GLuint, GLint*))VFLGLLookup("glVertexAttribI4iv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI4iv) fn_glVertexAttribI4iv(index, v);
}

/* glVertexAttribI4sv */
static void (*fn_glVertexAttribI4sv)(GLuint, GLshort*);
static void disp_glVertexAttribI4sv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI4sv) fn_glVertexAttribI4sv = (void(*)(GLuint, GLshort*))VFLGLLookup("glVertexAttribI4sv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI4sv) fn_glVertexAttribI4sv(index, v);
}

/* glVertexAttribI4ubv */
static void (*fn_glVertexAttribI4ubv)(GLuint, GLubyte*);
static void disp_glVertexAttribI4ubv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI4ubv) fn_glVertexAttribI4ubv = (void(*)(GLuint, GLubyte*))VFLGLLookup("glVertexAttribI4ubv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLubyte *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI4ubv) fn_glVertexAttribI4ubv(index, v);
}

/* glVertexAttribI4ui */
static void (*fn_glVertexAttribI4ui)(GLuint, GLuint, GLuint, GLuint, GLuint);
static void disp_glVertexAttribI4ui(VFLStubReader *rd) {
    if (!fn_glVertexAttribI4ui) fn_glVertexAttribI4ui = (void(*)(GLuint, GLuint, GLuint, GLuint, GLuint))VFLGLLookup("glVertexAttribI4ui");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLuint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLuint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    GLuint w;
    VFL_READ_SCALAR(rd, &w, sizeof(w));
    if (fn_glVertexAttribI4ui) fn_glVertexAttribI4ui(index, x, y, z, w);
}

/* glVertexAttribI4uiv */
static void (*fn_glVertexAttribI4uiv)(GLuint, GLuint*);
static void disp_glVertexAttribI4uiv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI4uiv) fn_glVertexAttribI4uiv = (void(*)(GLuint, GLuint*))VFLGLLookup("glVertexAttribI4uiv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLuint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI4uiv) fn_glVertexAttribI4uiv(index, v);
}

/* glVertexAttribI4usv */
static void (*fn_glVertexAttribI4usv)(GLuint, GLushort*);
static void disp_glVertexAttribI4usv(VFLStubReader *rd) {
    if (!fn_glVertexAttribI4usv) fn_glVertexAttribI4usv = (void(*)(GLuint, GLushort*))VFLGLLookup("glVertexAttribI4usv");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLushort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glVertexAttribI4usv) fn_glVertexAttribI4usv(index, v);
}

/* glVertexAttribIPointer */
static void (*fn_glVertexAttribIPointer)(GLuint, GLint, GLenum, GLsizei, GLvoid*);
static void disp_glVertexAttribIPointer(VFLStubReader *rd) {
    if (!fn_glVertexAttribIPointer) fn_glVertexAttribIPointer = (void(*)(GLuint, GLint, GLenum, GLsizei, GLvoid*))VFLGLLookup("glVertexAttribIPointer");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glVertexAttribIPointer) fn_glVertexAttribIPointer(index, size, type, stride, pointer);
}

/* glVertexAttribPointer */
static void (*fn_glVertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, GLvoid*);
static void disp_glVertexAttribPointer(VFLStubReader *rd) {
    if (!fn_glVertexAttribPointer) fn_glVertexAttribPointer = (void(*)(GLuint, GLint, GLenum, GLboolean, GLsizei, GLvoid*))VFLGLLookup("glVertexAttribPointer");
    GLuint index;
    VFL_READ_SCALAR(rd, &index, sizeof(index));
    GLint size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLboolean normalized;
    VFL_READ_SCALAR(rd, &normalized, sizeof(normalized));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glVertexAttribPointer) fn_glVertexAttribPointer(index, size, type, normalized, stride, pointer);
}

/* glVertexPointer */
static void (*fn_glVertexPointer)(GLint, GLenum, GLsizei, GLvoid*);
static void disp_glVertexPointer(VFLStubReader *rd) {
    if (!fn_glVertexPointer) fn_glVertexPointer = (void(*)(GLint, GLenum, GLsizei, GLvoid*))VFLGLLookup("glVertexPointer");
    GLint size;
    VFL_READ_SCALAR(rd, &size, sizeof(size));
    GLenum type;
    VFL_READ_SCALAR(rd, &type, sizeof(type));
    GLsizei stride;
    VFL_READ_SCALAR(rd, &stride, sizeof(stride));
    GLvoid *pointer = NULL;
    VFL_READ_PTR(rd, (void**)&pointer);
    if (fn_glVertexPointer) fn_glVertexPointer(size, type, stride, pointer);
}

/* glViewport */
static void (*fn_glViewport)(GLint, GLint, GLsizei, GLsizei);
static void disp_glViewport(VFLStubReader *rd) {
    if (!fn_glViewport) fn_glViewport = (void(*)(GLint, GLint, GLsizei, GLsizei))VFLGLLookup("glViewport");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLsizei width;
    VFL_READ_SCALAR(rd, &width, sizeof(width));
    GLsizei height;
    VFL_READ_SCALAR(rd, &height, sizeof(height));
    if (fn_glViewport) fn_glViewport(x, y, width, height);
}

/* glWaitSync */
static void (*fn_glWaitSync)(GLsync, GLbitfield, GLuint64);
static void disp_glWaitSync(VFLStubReader *rd) {
    if (!fn_glWaitSync) fn_glWaitSync = (void(*)(GLsync, GLbitfield, GLuint64))VFLGLLookup("glWaitSync");
    GLsync sync;
    VFL_READ_SCALAR(rd, &sync, sizeof(sync));
    GLbitfield flags;
    VFL_READ_SCALAR(rd, &flags, sizeof(flags));
    GLuint64 timeout;
    VFL_READ_SCALAR(rd, &timeout, sizeof(timeout));
    if (fn_glWaitSync) fn_glWaitSync(sync, flags, timeout);
}

/* glWindowPos2d */
static void (*fn_glWindowPos2d)(GLdouble, GLdouble);
static void disp_glWindowPos2d(VFLStubReader *rd) {
    if (!fn_glWindowPos2d) fn_glWindowPos2d = (void(*)(GLdouble, GLdouble))VFLGLLookup("glWindowPos2d");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glWindowPos2d) fn_glWindowPos2d(x, y);
}

/* glWindowPos2dv */
static void (*fn_glWindowPos2dv)(GLdouble*);
static void disp_glWindowPos2dv(VFLStubReader *rd) {
    if (!fn_glWindowPos2dv) fn_glWindowPos2dv = (void(*)(GLdouble*))VFLGLLookup("glWindowPos2dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glWindowPos2dv) fn_glWindowPos2dv(v);
}

/* glWindowPos2f */
static void (*fn_glWindowPos2f)(GLfloat, GLfloat);
static void disp_glWindowPos2f(VFLStubReader *rd) {
    if (!fn_glWindowPos2f) fn_glWindowPos2f = (void(*)(GLfloat, GLfloat))VFLGLLookup("glWindowPos2f");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glWindowPos2f) fn_glWindowPos2f(x, y);
}

/* glWindowPos2fv */
static void (*fn_glWindowPos2fv)(GLfloat*);
static void disp_glWindowPos2fv(VFLStubReader *rd) {
    if (!fn_glWindowPos2fv) fn_glWindowPos2fv = (void(*)(GLfloat*))VFLGLLookup("glWindowPos2fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glWindowPos2fv) fn_glWindowPos2fv(v);
}

/* glWindowPos2i */
static void (*fn_glWindowPos2i)(GLint, GLint);
static void disp_glWindowPos2i(VFLStubReader *rd) {
    if (!fn_glWindowPos2i) fn_glWindowPos2i = (void(*)(GLint, GLint))VFLGLLookup("glWindowPos2i");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glWindowPos2i) fn_glWindowPos2i(x, y);
}

/* glWindowPos2iv */
static void (*fn_glWindowPos2iv)(GLint*);
static void disp_glWindowPos2iv(VFLStubReader *rd) {
    if (!fn_glWindowPos2iv) fn_glWindowPos2iv = (void(*)(GLint*))VFLGLLookup("glWindowPos2iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glWindowPos2iv) fn_glWindowPos2iv(v);
}

/* glWindowPos2s */
static void (*fn_glWindowPos2s)(GLshort, GLshort);
static void disp_glWindowPos2s(VFLStubReader *rd) {
    if (!fn_glWindowPos2s) fn_glWindowPos2s = (void(*)(GLshort, GLshort))VFLGLLookup("glWindowPos2s");
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    if (fn_glWindowPos2s) fn_glWindowPos2s(x, y);
}

/* glWindowPos2sv */
static void (*fn_glWindowPos2sv)(GLshort*);
static void disp_glWindowPos2sv(VFLStubReader *rd) {
    if (!fn_glWindowPos2sv) fn_glWindowPos2sv = (void(*)(GLshort*))VFLGLLookup("glWindowPos2sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glWindowPos2sv) fn_glWindowPos2sv(v);
}

/* glWindowPos3d */
static void (*fn_glWindowPos3d)(GLdouble, GLdouble, GLdouble);
static void disp_glWindowPos3d(VFLStubReader *rd) {
    if (!fn_glWindowPos3d) fn_glWindowPos3d = (void(*)(GLdouble, GLdouble, GLdouble))VFLGLLookup("glWindowPos3d");
    GLdouble x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLdouble y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLdouble z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glWindowPos3d) fn_glWindowPos3d(x, y, z);
}

/* glWindowPos3dv */
static void (*fn_glWindowPos3dv)(GLdouble*);
static void disp_glWindowPos3dv(VFLStubReader *rd) {
    if (!fn_glWindowPos3dv) fn_glWindowPos3dv = (void(*)(GLdouble*))VFLGLLookup("glWindowPos3dv");
    GLdouble *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glWindowPos3dv) fn_glWindowPos3dv(v);
}

/* glWindowPos3f */
static void (*fn_glWindowPos3f)(GLfloat, GLfloat, GLfloat);
static void disp_glWindowPos3f(VFLStubReader *rd) {
    if (!fn_glWindowPos3f) fn_glWindowPos3f = (void(*)(GLfloat, GLfloat, GLfloat))VFLGLLookup("glWindowPos3f");
    GLfloat x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLfloat y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLfloat z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glWindowPos3f) fn_glWindowPos3f(x, y, z);
}

/* glWindowPos3fv */
static void (*fn_glWindowPos3fv)(GLfloat*);
static void disp_glWindowPos3fv(VFLStubReader *rd) {
    if (!fn_glWindowPos3fv) fn_glWindowPos3fv = (void(*)(GLfloat*))VFLGLLookup("glWindowPos3fv");
    GLfloat *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glWindowPos3fv) fn_glWindowPos3fv(v);
}

/* glWindowPos3i */
static void (*fn_glWindowPos3i)(GLint, GLint, GLint);
static void disp_glWindowPos3i(VFLStubReader *rd) {
    if (!fn_glWindowPos3i) fn_glWindowPos3i = (void(*)(GLint, GLint, GLint))VFLGLLookup("glWindowPos3i");
    GLint x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLint y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLint z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glWindowPos3i) fn_glWindowPos3i(x, y, z);
}

/* glWindowPos3iv */
static void (*fn_glWindowPos3iv)(GLint*);
static void disp_glWindowPos3iv(VFLStubReader *rd) {
    if (!fn_glWindowPos3iv) fn_glWindowPos3iv = (void(*)(GLint*))VFLGLLookup("glWindowPos3iv");
    GLint *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glWindowPos3iv) fn_glWindowPos3iv(v);
}

/* glWindowPos3s */
static void (*fn_glWindowPos3s)(GLshort, GLshort, GLshort);
static void disp_glWindowPos3s(VFLStubReader *rd) {
    if (!fn_glWindowPos3s) fn_glWindowPos3s = (void(*)(GLshort, GLshort, GLshort))VFLGLLookup("glWindowPos3s");
    GLshort x;
    VFL_READ_SCALAR(rd, &x, sizeof(x));
    GLshort y;
    VFL_READ_SCALAR(rd, &y, sizeof(y));
    GLshort z;
    VFL_READ_SCALAR(rd, &z, sizeof(z));
    if (fn_glWindowPos3s) fn_glWindowPos3s(x, y, z);
}

/* glWindowPos3sv */
static void (*fn_glWindowPos3sv)(GLshort*);
static void disp_glWindowPos3sv(VFLStubReader *rd) {
    if (!fn_glWindowPos3sv) fn_glWindowPos3sv = (void(*)(GLshort*))VFLGLLookup("glWindowPos3sv");
    GLshort *v = NULL;
    VFL_READ_PTR(rd, (void**)&v);
    if (fn_glWindowPos3sv) fn_glWindowPos3sv(v);
}

const VFLGLDispatchFn gVFLGLDispatch[] = {
    disp_glAccum,
    disp_glActiveTexture,
    disp_glAlphaFunc,
    disp_glAreTexturesResident,
    disp_glArrayElement,
    disp_glAttachShader,
    disp_glBegin,
    disp_glBeginConditionalRender,
    disp_glBeginQuery,
    disp_glBeginTransformFeedback,
    disp_glBindAttribLocation,
    disp_glBindBuffer,
    disp_glBindBufferBase,
    disp_glBindBufferRange,
    disp_glBindFragDataLocation,
    disp_glBindFramebuffer,
    disp_glBindRenderbuffer,
    disp_glBindTexture,
    disp_glBindVertexArray,
    disp_glBitmap,
    disp_glBlendColor,
    disp_glBlendEquation,
    disp_glBlendEquationSeparate,
    disp_glBlendFunc,
    disp_glBlendFuncSeparate,
    disp_glBlitFramebuffer,
    disp_glBufferData,
    disp_glBufferSubData,
    disp_glCallList,
    disp_glCallLists,
    disp_glCheckFramebufferStatus,
    disp_glClampColor,
    disp_glClear,
    disp_glClearAccum,
    disp_glClearBufferfi,
    disp_glClearBufferfv,
    disp_glClearBufferiv,
    disp_glClearBufferuiv,
    disp_glClearColor,
    disp_glClearDepth,
    disp_glClearIndex,
    disp_glClearStencil,
    disp_glClientActiveTexture,
    disp_glClientWaitSync,
    disp_glClipPlane,
    disp_glColor3b,
    disp_glColor3bv,
    disp_glColor3d,
    disp_glColor3dv,
    disp_glColor3f,
    disp_glColor3fv,
    disp_glColor3i,
    disp_glColor3iv,
    disp_glColor3s,
    disp_glColor3sv,
    disp_glColor3ub,
    disp_glColor3ubv,
    disp_glColor3ui,
    disp_glColor3uiv,
    disp_glColor3us,
    disp_glColor3usv,
    disp_glColor4b,
    disp_glColor4bv,
    disp_glColor4d,
    disp_glColor4dv,
    disp_glColor4f,
    disp_glColor4fv,
    disp_glColor4i,
    disp_glColor4iv,
    disp_glColor4s,
    disp_glColor4sv,
    disp_glColor4ub,
    disp_glColor4ubv,
    disp_glColor4ui,
    disp_glColor4uiv,
    disp_glColor4us,
    disp_glColor4usv,
    disp_glColorMask,
    disp_glColorMaski,
    disp_glColorMaterial,
    disp_glColorPointer,
    disp_glCompileShader,
    disp_glCompressedTexImage1D,
    disp_glCompressedTexImage2D,
    disp_glCompressedTexImage3D,
    disp_glCompressedTexSubImage1D,
    disp_glCompressedTexSubImage2D,
    disp_glCompressedTexSubImage3D,
    disp_glCopyBufferSubData,
    disp_glCopyPixels,
    disp_glCopyTexImage1D,
    disp_glCopyTexImage2D,
    disp_glCopyTexSubImage1D,
    disp_glCopyTexSubImage2D,
    disp_glCopyTexSubImage3D,
    disp_glCreateProgram,
    disp_glCreateShader,
    disp_glCullFace,
    disp_glDeleteBuffers,
    disp_glDeleteFramebuffers,
    disp_glDeleteLists,
    disp_glDeleteProgram,
    disp_glDeleteQueries,
    disp_glDeleteRenderbuffers,
    disp_glDeleteShader,
    disp_glDeleteSync,
    disp_glDeleteTextures,
    disp_glDeleteVertexArrays,
    disp_glDepthFunc,
    disp_glDepthMask,
    disp_glDepthRange,
    disp_glDetachShader,
    disp_glDisable,
    disp_glDisableClientState,
    disp_glDisableVertexAttribArray,
    disp_glDisablei,
    disp_glDrawArrays,
    disp_glDrawArraysInstanced,
    disp_glDrawBuffer,
    disp_glDrawBuffers,
    disp_glDrawElements,
    disp_glDrawElementsBaseVertex,
    disp_glDrawElementsInstanced,
    disp_glDrawElementsInstancedBaseVertex,
    disp_glDrawPixels,
    disp_glDrawRangeElements,
    disp_glDrawRangeElementsBaseVertex,
    disp_glEdgeFlag,
    disp_glEdgeFlagPointer,
    disp_glEdgeFlagv,
    disp_glEnable,
    disp_glEnableClientState,
    disp_glEnableVertexAttribArray,
    disp_glEnablei,
    disp_glEnd,
    disp_glEndConditionalRender,
    disp_glEndList,
    disp_glEndQuery,
    disp_glEndTransformFeedback,
    disp_glEvalCoord1d,
    disp_glEvalCoord1dv,
    disp_glEvalCoord1f,
    disp_glEvalCoord1fv,
    disp_glEvalCoord2d,
    disp_glEvalCoord2dv,
    disp_glEvalCoord2f,
    disp_glEvalCoord2fv,
    disp_glEvalMesh1,
    disp_glEvalMesh2,
    disp_glEvalPoint1,
    disp_glEvalPoint2,
    disp_glFeedbackBuffer,
    disp_glFenceSync,
    disp_glFinish,
    disp_glFlush,
    disp_glFlushMappedBufferRange,
    disp_glFogCoordPointer,
    disp_glFogCoordd,
    disp_glFogCoorddv,
    disp_glFogCoordf,
    disp_glFogCoordfv,
    disp_glFogf,
    disp_glFogfv,
    disp_glFogi,
    disp_glFogiv,
    disp_glFramebufferRenderbuffer,
    disp_glFramebufferTexture,
    disp_glFramebufferTexture1D,
    disp_glFramebufferTexture2D,
    disp_glFramebufferTexture3D,
    disp_glFramebufferTextureLayer,
    disp_glFrontFace,
    disp_glFrustum,
    disp_glGenBuffers,
    disp_glGenFramebuffers,
    disp_glGenLists,
    disp_glGenQueries,
    disp_glGenRenderbuffers,
    disp_glGenTextures,
    disp_glGenVertexArrays,
    disp_glGenerateMipmap,
    disp_glGetActiveAttrib,
    disp_glGetActiveUniform,
    disp_glGetActiveUniformBlockName,
    disp_glGetActiveUniformBlockiv,
    disp_glGetActiveUniformName,
    disp_glGetActiveUniformsiv,
    disp_glGetAttachedShaders,
    disp_glGetAttribLocation,
    disp_glGetBooleani_v,
    disp_glGetBooleanv,
    disp_glGetBufferParameteri64v,
    disp_glGetBufferParameteriv,
    disp_glGetBufferPointerv,
    disp_glGetBufferSubData,
    disp_glGetClipPlane,
    disp_glGetCompressedTexImage,
    disp_glGetDoublev,
    disp_glGetError,
    disp_glGetFloatv,
    disp_glGetFragDataLocation,
    disp_glGetFramebufferAttachmentParameteriv,
    disp_glGetInteger64i_v,
    disp_glGetInteger64v,
    disp_glGetIntegeri_v,
    disp_glGetIntegerv,
    disp_glGetLightfv,
    disp_glGetLightiv,
    disp_glGetMapdv,
    disp_glGetMapfv,
    disp_glGetMapiv,
    disp_glGetMaterialfv,
    disp_glGetMaterialiv,
    disp_glGetMultisamplefv,
    disp_glGetPixelMapfv,
    disp_glGetPixelMapuiv,
    disp_glGetPixelMapusv,
    disp_glGetPointerv,
    disp_glGetPolygonStipple,
    disp_glGetProgramInfoLog,
    disp_glGetProgramiv,
    disp_glGetQueryObjectiv,
    disp_glGetQueryObjectuiv,
    disp_glGetQueryiv,
    disp_glGetRenderbufferParameteriv,
    disp_glGetShaderInfoLog,
    disp_glGetShaderSource,
    disp_glGetShaderiv,
    disp_glGetString,
    disp_glGetStringi,
    disp_glGetSynciv,
    disp_glGetTexEnvfv,
    disp_glGetTexEnviv,
    disp_glGetTexGendv,
    disp_glGetTexGenfv,
    disp_glGetTexGeniv,
    disp_glGetTexImage,
    disp_glGetTexLevelParameterfv,
    disp_glGetTexLevelParameteriv,
    disp_glGetTexParameterIiv,
    disp_glGetTexParameterIuiv,
    disp_glGetTexParameterfv,
    disp_glGetTexParameteriv,
    disp_glGetTransformFeedbackVarying,
    disp_glGetUniformBlockIndex,
    disp_glGetUniformIndices,
    disp_glGetUniformLocation,
    disp_glGetUniformfv,
    disp_glGetUniformiv,
    disp_glGetUniformuiv,
    disp_glGetVertexAttribIiv,
    disp_glGetVertexAttribIuiv,
    disp_glGetVertexAttribPointerv,
    disp_glGetVertexAttribdv,
    disp_glGetVertexAttribfv,
    disp_glGetVertexAttribiv,
    disp_glHint,
    disp_glIndexMask,
    disp_glIndexPointer,
    disp_glIndexd,
    disp_glIndexdv,
    disp_glIndexf,
    disp_glIndexfv,
    disp_glIndexi,
    disp_glIndexiv,
    disp_glIndexs,
    disp_glIndexsv,
    disp_glIndexub,
    disp_glIndexubv,
    disp_glInitNames,
    disp_glInterleavedArrays,
    disp_glIsBuffer,
    disp_glIsEnabled,
    disp_glIsEnabledi,
    disp_glIsFramebuffer,
    disp_glIsList,
    disp_glIsProgram,
    disp_glIsQuery,
    disp_glIsRenderbuffer,
    disp_glIsShader,
    disp_glIsSync,
    disp_glIsTexture,
    disp_glIsVertexArray,
    disp_glLightModelf,
    disp_glLightModelfv,
    disp_glLightModeli,
    disp_glLightModeliv,
    disp_glLightf,
    disp_glLightfv,
    disp_glLighti,
    disp_glLightiv,
    disp_glLineStipple,
    disp_glLineWidth,
    disp_glLinkProgram,
    disp_glListBase,
    disp_glLoadIdentity,
    disp_glLoadMatrixd,
    disp_glLoadMatrixf,
    disp_glLoadName,
    disp_glLoadTransposeMatrixd,
    disp_glLoadTransposeMatrixf,
    disp_glLogicOp,
    disp_glMap1d,
    disp_glMap1f,
    disp_glMap2d,
    disp_glMap2f,
    disp_glMapBuffer,
    disp_glMapBufferRange,
    disp_glMapGrid1d,
    disp_glMapGrid1f,
    disp_glMapGrid2d,
    disp_glMapGrid2f,
    disp_glMaterialf,
    disp_glMaterialfv,
    disp_glMateriali,
    disp_glMaterialiv,
    disp_glMatrixMode,
    disp_glMultMatrixd,
    disp_glMultMatrixf,
    disp_glMultTransposeMatrixd,
    disp_glMultTransposeMatrixf,
    disp_glMultiDrawArrays,
    disp_glMultiDrawElements,
    disp_glMultiDrawElementsBaseVertex,
    disp_glMultiTexCoord1d,
    disp_glMultiTexCoord1dv,
    disp_glMultiTexCoord1f,
    disp_glMultiTexCoord1fv,
    disp_glMultiTexCoord1i,
    disp_glMultiTexCoord1iv,
    disp_glMultiTexCoord1s,
    disp_glMultiTexCoord1sv,
    disp_glMultiTexCoord2d,
    disp_glMultiTexCoord2dv,
    disp_glMultiTexCoord2f,
    disp_glMultiTexCoord2fv,
    disp_glMultiTexCoord2i,
    disp_glMultiTexCoord2iv,
    disp_glMultiTexCoord2s,
    disp_glMultiTexCoord2sv,
    disp_glMultiTexCoord3d,
    disp_glMultiTexCoord3dv,
    disp_glMultiTexCoord3f,
    disp_glMultiTexCoord3fv,
    disp_glMultiTexCoord3i,
    disp_glMultiTexCoord3iv,
    disp_glMultiTexCoord3s,
    disp_glMultiTexCoord3sv,
    disp_glMultiTexCoord4d,
    disp_glMultiTexCoord4dv,
    disp_glMultiTexCoord4f,
    disp_glMultiTexCoord4fv,
    disp_glMultiTexCoord4i,
    disp_glMultiTexCoord4iv,
    disp_glMultiTexCoord4s,
    disp_glMultiTexCoord4sv,
    disp_glNewList,
    disp_glNormal3b,
    disp_glNormal3bv,
    disp_glNormal3d,
    disp_glNormal3dv,
    disp_glNormal3f,
    disp_glNormal3fv,
    disp_glNormal3i,
    disp_glNormal3iv,
    disp_glNormal3s,
    disp_glNormal3sv,
    disp_glNormalPointer,
    disp_glOrtho,
    disp_glPassThrough,
    disp_glPixelMapfv,
    disp_glPixelMapuiv,
    disp_glPixelMapusv,
    disp_glPixelStoref,
    disp_glPixelStorei,
    disp_glPixelTransferf,
    disp_glPixelTransferi,
    disp_glPixelZoom,
    disp_glPointParameterf,
    disp_glPointParameterfv,
    disp_glPointParameteri,
    disp_glPointParameteriv,
    disp_glPointSize,
    disp_glPolygonMode,
    disp_glPolygonOffset,
    disp_glPolygonStipple,
    disp_glPopAttrib,
    disp_glPopClientAttrib,
    disp_glPopMatrix,
    disp_glPopName,
    disp_glPrimitiveRestartIndex,
    disp_glPrioritizeTextures,
    disp_glProvokingVertex,
    disp_glPushAttrib,
    disp_glPushClientAttrib,
    disp_glPushMatrix,
    disp_glPushName,
    disp_glRasterPos2d,
    disp_glRasterPos2dv,
    disp_glRasterPos2f,
    disp_glRasterPos2fv,
    disp_glRasterPos2i,
    disp_glRasterPos2iv,
    disp_glRasterPos2s,
    disp_glRasterPos2sv,
    disp_glRasterPos3d,
    disp_glRasterPos3dv,
    disp_glRasterPos3f,
    disp_glRasterPos3fv,
    disp_glRasterPos3i,
    disp_glRasterPos3iv,
    disp_glRasterPos3s,
    disp_glRasterPos3sv,
    disp_glRasterPos4d,
    disp_glRasterPos4dv,
    disp_glRasterPos4f,
    disp_glRasterPos4fv,
    disp_glRasterPos4i,
    disp_glRasterPos4iv,
    disp_glRasterPos4s,
    disp_glRasterPos4sv,
    disp_glReadBuffer,
    disp_glReadPixels,
    disp_glRectd,
    disp_glRectdv,
    disp_glRectf,
    disp_glRectfv,
    disp_glRecti,
    disp_glRectiv,
    disp_glRects,
    disp_glRectsv,
    disp_glRenderMode,
    disp_glRenderbufferStorage,
    disp_glRenderbufferStorageMultisample,
    disp_glRotated,
    disp_glRotatef,
    disp_glSampleCoverage,
    disp_glSampleMaski,
    disp_glScaled,
    disp_glScalef,
    disp_glScissor,
    disp_glSecondaryColor3b,
    disp_glSecondaryColor3bv,
    disp_glSecondaryColor3d,
    disp_glSecondaryColor3dv,
    disp_glSecondaryColor3f,
    disp_glSecondaryColor3fv,
    disp_glSecondaryColor3i,
    disp_glSecondaryColor3iv,
    disp_glSecondaryColor3s,
    disp_glSecondaryColor3sv,
    disp_glSecondaryColor3ub,
    disp_glSecondaryColor3ubv,
    disp_glSecondaryColor3ui,
    disp_glSecondaryColor3uiv,
    disp_glSecondaryColor3us,
    disp_glSecondaryColor3usv,
    disp_glSecondaryColorPointer,
    disp_glSelectBuffer,
    disp_glShadeModel,
    disp_glShaderSource,
    disp_glStencilFunc,
    disp_glStencilFuncSeparate,
    disp_glStencilMask,
    disp_glStencilMaskSeparate,
    disp_glStencilOp,
    disp_glStencilOpSeparate,
    disp_glTexBuffer,
    disp_glTexCoord1d,
    disp_glTexCoord1dv,
    disp_glTexCoord1f,
    disp_glTexCoord1fv,
    disp_glTexCoord1i,
    disp_glTexCoord1iv,
    disp_glTexCoord1s,
    disp_glTexCoord1sv,
    disp_glTexCoord2d,
    disp_glTexCoord2dv,
    disp_glTexCoord2f,
    disp_glTexCoord2fv,
    disp_glTexCoord2i,
    disp_glTexCoord2iv,
    disp_glTexCoord2s,
    disp_glTexCoord2sv,
    disp_glTexCoord3d,
    disp_glTexCoord3dv,
    disp_glTexCoord3f,
    disp_glTexCoord3fv,
    disp_glTexCoord3i,
    disp_glTexCoord3iv,
    disp_glTexCoord3s,
    disp_glTexCoord3sv,
    disp_glTexCoord4d,
    disp_glTexCoord4dv,
    disp_glTexCoord4f,
    disp_glTexCoord4fv,
    disp_glTexCoord4i,
    disp_glTexCoord4iv,
    disp_glTexCoord4s,
    disp_glTexCoord4sv,
    disp_glTexCoordPointer,
    disp_glTexEnvf,
    disp_glTexEnvfv,
    disp_glTexEnvi,
    disp_glTexEnviv,
    disp_glTexGend,
    disp_glTexGendv,
    disp_glTexGenf,
    disp_glTexGenfv,
    disp_glTexGeni,
    disp_glTexGeniv,
    disp_glTexImage1D,
    disp_glTexImage2D,
    disp_glTexImage2DMultisample,
    disp_glTexImage3D,
    disp_glTexImage3DMultisample,
    disp_glTexParameterIiv,
    disp_glTexParameterIuiv,
    disp_glTexParameterf,
    disp_glTexParameterfv,
    disp_glTexParameteri,
    disp_glTexParameteriv,
    disp_glTexSubImage1D,
    disp_glTexSubImage2D,
    disp_glTexSubImage3D,
    disp_glTransformFeedbackVaryings,
    disp_glTranslated,
    disp_glTranslatef,
    disp_glUniform1f,
    disp_glUniform1fv,
    disp_glUniform1i,
    disp_glUniform1iv,
    disp_glUniform1ui,
    disp_glUniform1uiv,
    disp_glUniform2f,
    disp_glUniform2fv,
    disp_glUniform2i,
    disp_glUniform2iv,
    disp_glUniform2ui,
    disp_glUniform2uiv,
    disp_glUniform3f,
    disp_glUniform3fv,
    disp_glUniform3i,
    disp_glUniform3iv,
    disp_glUniform3ui,
    disp_glUniform3uiv,
    disp_glUniform4f,
    disp_glUniform4fv,
    disp_glUniform4i,
    disp_glUniform4iv,
    disp_glUniform4ui,
    disp_glUniform4uiv,
    disp_glUniformBlockBinding,
    disp_glUniformMatrix2fv,
    disp_glUniformMatrix2x3fv,
    disp_glUniformMatrix2x4fv,
    disp_glUniformMatrix3fv,
    disp_glUniformMatrix3x2fv,
    disp_glUniformMatrix3x4fv,
    disp_glUniformMatrix4fv,
    disp_glUniformMatrix4x2fv,
    disp_glUniformMatrix4x3fv,
    disp_glUnmapBuffer,
    disp_glUseProgram,
    disp_glValidateProgram,
    disp_glVertex2d,
    disp_glVertex2dv,
    disp_glVertex2f,
    disp_glVertex2fv,
    disp_glVertex2i,
    disp_glVertex2iv,
    disp_glVertex2s,
    disp_glVertex2sv,
    disp_glVertex3d,
    disp_glVertex3dv,
    disp_glVertex3f,
    disp_glVertex3fv,
    disp_glVertex3i,
    disp_glVertex3iv,
    disp_glVertex3s,
    disp_glVertex3sv,
    disp_glVertex4d,
    disp_glVertex4dv,
    disp_glVertex4f,
    disp_glVertex4fv,
    disp_glVertex4i,
    disp_glVertex4iv,
    disp_glVertex4s,
    disp_glVertex4sv,
    disp_glVertexAttrib1d,
    disp_glVertexAttrib1dv,
    disp_glVertexAttrib1f,
    disp_glVertexAttrib1fv,
    disp_glVertexAttrib1s,
    disp_glVertexAttrib1sv,
    disp_glVertexAttrib2d,
    disp_glVertexAttrib2dv,
    disp_glVertexAttrib2f,
    disp_glVertexAttrib2fv,
    disp_glVertexAttrib2s,
    disp_glVertexAttrib2sv,
    disp_glVertexAttrib3d,
    disp_glVertexAttrib3dv,
    disp_glVertexAttrib3f,
    disp_glVertexAttrib3fv,
    disp_glVertexAttrib3s,
    disp_glVertexAttrib3sv,
    disp_glVertexAttrib4Nbv,
    disp_glVertexAttrib4Niv,
    disp_glVertexAttrib4Nsv,
    disp_glVertexAttrib4Nub,
    disp_glVertexAttrib4Nubv,
    disp_glVertexAttrib4Nuiv,
    disp_glVertexAttrib4Nusv,
    disp_glVertexAttrib4bv,
    disp_glVertexAttrib4d,
    disp_glVertexAttrib4dv,
    disp_glVertexAttrib4f,
    disp_glVertexAttrib4fv,
    disp_glVertexAttrib4iv,
    disp_glVertexAttrib4s,
    disp_glVertexAttrib4sv,
    disp_glVertexAttrib4ubv,
    disp_glVertexAttrib4uiv,
    disp_glVertexAttrib4usv,
    disp_glVertexAttribI1i,
    disp_glVertexAttribI1iv,
    disp_glVertexAttribI1ui,
    disp_glVertexAttribI1uiv,
    disp_glVertexAttribI2i,
    disp_glVertexAttribI2iv,
    disp_glVertexAttribI2ui,
    disp_glVertexAttribI2uiv,
    disp_glVertexAttribI3i,
    disp_glVertexAttribI3iv,
    disp_glVertexAttribI3ui,
    disp_glVertexAttribI3uiv,
    disp_glVertexAttribI4bv,
    disp_glVertexAttribI4i,
    disp_glVertexAttribI4iv,
    disp_glVertexAttribI4sv,
    disp_glVertexAttribI4ubv,
    disp_glVertexAttribI4ui,
    disp_glVertexAttribI4uiv,
    disp_glVertexAttribI4usv,
    disp_glVertexAttribIPointer,
    disp_glVertexAttribPointer,
    disp_glVertexPointer,
    disp_glViewport,
    disp_glWaitSync,
    disp_glWindowPos2d,
    disp_glWindowPos2dv,
    disp_glWindowPos2f,
    disp_glWindowPos2fv,
    disp_glWindowPos2i,
    disp_glWindowPos2iv,
    disp_glWindowPos2s,
    disp_glWindowPos2sv,
    disp_glWindowPos3d,
    disp_glWindowPos3dv,
    disp_glWindowPos3f,
    disp_glWindowPos3fv,
    disp_glWindowPos3i,
    disp_glWindowPos3iv,
    disp_glWindowPos3s,
    disp_glWindowPos3sv,
};
const uint32_t gVFLGLDispatchCount = 666;
