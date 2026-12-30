#!/usr/bin/env python3
"""给 virglrenderer 的 vrend_formats.c 打补丁：GLES 下跳过非法的格式组合探测。

vrend_add_formats() 对每个格式调用 glTexImage2D 探测支持性，靠 glGetError 判断。
但 ANGLE 的 ES3 校验遇到非法组合（比如 GL_RGBA8 + GL_BGRA）会走错误日志路径并
abort（实测崩在 gl::LogMessage::~LogMessage）。所以 GLES 下先按 ES3 允许的
(format, type) 组合过滤掉这些探测。
"""
import sys

HELPER = r'''
#include <stdio.h>
/* VFL: ES3 允许的 (format, type) 组合白名单（用于探测前过滤，避免 ANGLE 报错崩溃） */
static bool vfl_es3_combo_ok(GLenum fmt, GLenum type)
{
   switch (type) {
   case GL_UNSIGNED_BYTE:
      return fmt == GL_RED || fmt == GL_RG || fmt == GL_RGB || fmt == GL_RGBA ||
             fmt == GL_LUMINANCE || fmt == GL_LUMINANCE_ALPHA || fmt == GL_ALPHA ||
             fmt == GL_RED_INTEGER || fmt == GL_RG_INTEGER || fmt == GL_RGB_INTEGER ||
             fmt == GL_RGBA_INTEGER;
   case GL_BYTE: case GL_SHORT: case GL_INT:
      return fmt == GL_RED_INTEGER || fmt == GL_RG_INTEGER || fmt == GL_RGB_INTEGER ||
             fmt == GL_RGBA_INTEGER;
   case GL_UNSIGNED_SHORT:
      return fmt == GL_DEPTH_COMPONENT || fmt == GL_RED || fmt == GL_RG || fmt == GL_RGB ||
             fmt == GL_RGBA || fmt == GL_LUMINANCE || fmt == GL_LUMINANCE_ALPHA || fmt == GL_ALPHA ||
             fmt == GL_RED_INTEGER || fmt == GL_RG_INTEGER || fmt == GL_RGB_INTEGER ||
             fmt == GL_RGBA_INTEGER;
   case GL_UNSIGNED_INT:
      return fmt == GL_DEPTH_COMPONENT || fmt == GL_RED || fmt == GL_RG || fmt == GL_RGB ||
             fmt == GL_RGBA || fmt == GL_RED_INTEGER || fmt == GL_RG_INTEGER ||
             fmt == GL_RGB_INTEGER || fmt == GL_RGBA_INTEGER;
   case GL_UNSIGNED_SHORT_5_6_5:
      return fmt == GL_RGB;
   case GL_UNSIGNED_SHORT_4_4_4_4:
      return fmt == GL_RGBA;
   case GL_UNSIGNED_SHORT_5_5_5_1:
      return fmt == GL_RGBA;
   case GL_UNSIGNED_INT_2_10_10_10_REV:
      return fmt == GL_RGBA || fmt == GL_RGB;
   case GL_UNSIGNED_INT_24_8:
      return fmt == GL_DEPTH_STENCIL;
   case GL_FLOAT_32_UNSIGNED_INT_24_8_REV:
      return fmt == GL_DEPTH_STENCIL;
   case GL_HALF_FLOAT:
   case GL_FLOAT:
      return fmt == GL_RED || fmt == GL_RG || fmt == GL_RGB || fmt == GL_RGBA ||
             fmt == GL_RED_INTEGER || fmt == GL_RG_INTEGER || fmt == GL_RGB_INTEGER ||
             fmt == GL_RGBA_INTEGER || (type == GL_FLOAT && fmt == GL_DEPTH_COMPONENT);
   default:
      return false;
   }
}
'''

ANCHOR = 'static void vrend_add_formats(struct vrend_format_table *table, int num_entries)'
GUARD_ANCHOR = '    if (vrend_get_format_table_entry(table[i].format)->format)\n       continue;\n'
GUARD = GUARD_ANCHOR + '''    fprintf(stderr, "[vrend probe] fmt=0x%x type=0x%x internal=0x%x\\n",
            (unsigned)table[i].glformat, (unsigned)table[i].gltype,
            (unsigned)table[i].internalformat);
''' + '    if (!is_desktop_gl && !vfl_es3_combo_ok(table[i].glformat, table[i].gltype))\n       continue;\n'


def main():
    path = sys.argv[1]
    src = open(path, "r", encoding="utf8").read()
    if "vfl_es3_combo_ok" in src:
        print("already patched")
        return
    if ANCHOR not in src or GUARD_ANCHOR not in src:
        raise SystemExit("anchor not found in " + path)
    src = src.replace(ANCHOR, HELPER + "\n" + ANCHOR, 1)
    src = src.replace(GUARD_ANCHOR, GUARD, 1)
    open(path, "w", encoding="utf8").write(src)
    print("patched vrend_formats.c")


if __name__ == "__main__":
    main()
