#!/usr/bin/env python3
"""从 Khronos gl.xml 生成对称的 GL ABI 转发层：
  - guest stub：拦截 glXXX，打包参数走 RPC
  - host dispatch：解包参数，调用 ANGLE glXXX

序列化格式（统一、对称）：
  每个参数: [1 byte kind][payload]
    kind=0 SCALAR: payload = 原始字节（sizeof 类型）
    kind=1 PTR:    payload = [8 bytes guest指针][4 bytes 长度][长度字节数据]
                   长度由启发式推断（见 infer_ptr_len），0 表示只传指针值
  返回值：host 执行后如果有返回值，放 response.result（固定 8 字节）

用法：
  python3 gen_bidirectional.py /tmp/gl.xml outdir
生成：
  outdir/gl_stubs.c       guest 侧（替换旧的）
  outdir/gl_opcodes.h      opcode 定义
  outdir/gl_dispatch.c     host 侧（编译进 VMM hook）
"""
import xml.etree.ElementTree as ET
import sys, os, re

def parse_params(cmd):
    out = []
    for p in cmd.findall('param'):
        name = p.find('name').text
        ptype_el = p.find('ptype')
        ptype = ptype_el.text if ptype_el is not None else ''
        texts = list(p.itertext())
        prefix = ''
        for t in texts:
            if t == name: break
            prefix += t
        stars = prefix.count('*')
        is_const = 'const' in prefix
        m = re.search(r'\[([^\]]*)\]', ''.join(texts))
        suffix = m.group(0) if m else ''
        ctype = ptype if ptype else 'GLvoid'
        parts = []
        if is_const: parts.append('const')
        parts.append(ctype)
        decl = ' '.join(parts) + (' ' + '*'*stars if stars else '')
        out.append({'name': name, 'type': ptype, 'decl': f'{decl} {name}{suffix}'.strip(),
                    'is_ptr': stars > 0, 'stars': stars, 'ptype': ptype})
    return out

def infer_ptr_len(pname, all_params):
    """根据参数名和其他参数推断指针数据的长度（C 表达式），返回 None 表示只传指针值。"""
    # 字符串参数：以 NUL 结尾，guest 侧用 strlen+1
    if pname in ('string', 'name', 'shaderString', 'source'):
        return 'STR'
    # 数据指针 + size 参数
    size_names = ('size', 'count', 'n', 'length', 'numBytes')
    for sp in all_params:
        if sp['name'] in size_names and sp['type'] in ('GLsizeiptr','GLsizei','GLint','GLuint','GLuint64'):
            return sp['name']
    return None

def core_commands(root):
    cmds = root.find('commands')
    core = set()
    for feat in root.findall('feature'):
        if feat.get('api') != 'gl': continue
        try:
            if float(feat.get('number','')) > 3.2: continue
        except ValueError: continue
        for req in feat.findall('require'):
            for c in req.findall('command'):
                core.add(c.get('name'))
    return core

# 类型 -> C 类型映射（用于 host dispatch 解包）
TYPE_MAP = {
 'GLenum':'unsigned int','GLboolean':'unsigned char','GLbitfield':'unsigned int',
 'GLvoid':'void','GLbyte':'signed char','GLshort':'short','GLint':'int','GLsizei':'int',
 'GLubyte':'unsigned char','GLushort':'unsigned short','GLuint':'unsigned int',
 'GLfloat':'float','GLdouble':'double','GLclampf':'float','GLclampd':'double',
 'GLintptr':'intptr_t','GLsizeiptr':'uintptr_t','GLchar':'char','GLuint64':'uint64_t','GLint64':'int64_t',
}

def gen_guest_stub(cmd, opcode):
    proto = cmd.find('proto'); name = proto.find('name').text
    rt = proto.find('type'); rettype = rt.text if rt is not None else 'void'
    params = parse_params(cmd)
    lines = [f'/* {name} */']
    args = ', '.join(p['decl'] for p in params) or 'void'
    lines.append(f'{rettype} {name}({args}) {{')
    lines.append(f'    GL_STUB_ENTER({name});')
    for p in params:
        pn = p['name']
        if p['is_ptr']:
            ln = infer_ptr_len(pn, params)
            lines.append(f'    GL_STUB_PARAM_PTR({pn}, {ln or "0"});')
        else:
            lines.append(f'    GL_STUB_PARAM({pn});')
    if rettype == 'void':
        lines.append('    GL_STUB_CALL();')
    else:
        lines.append(f'    return GL_STUB_CALL_RET({rettype}, {name});')
    lines.append('}')
    return '\n'.join(lines), opcode

def gen_host_dispatch(cmd):
    proto = cmd.find('proto'); name = proto.find('name').text
    rt = proto.find('type'); rettype = rt.text if rt is not None else 'void'
    params = parse_params(cmd)
    lines = [f'/* {name} */']
    lines.append(f'DISPATCH({name}, {rettype},')
    # 参数类型列表
    argtypes = []
    for p in params:
        if p['is_ptr']:
            ctype = TYPE_MAP.get(p['ptype'], p['ptype'])
        else:
            ctype = TYPE_MAP.get(p['type'], p['type'])
        argtypes.append(ctype)
    lines.append('    ' + ', '.join(argtypes) + (',' if argtypes else 'void') + ')')
    return '\n'.join(lines)


def main():
    tree = ET.parse(sys.argv[1]); root = tree.getroot()
    outdir = sys.argv[2]; os.makedirs(outdir, exist_ok=True)
    core = core_commands(root)
    cmds = root.find('commands')
    selected = [c for c in cmds if c.find('proto/name').text in core]
    print(f'core GL 1.0-3.2 functions: {len(selected)}')

    # guest stub + opcodes
    gf = open(os.path.join(outdir,'gl_stubs.c'),'w')
    gf.write('/* Auto-generated bidirectional GL ABI stubs - DO NOT EDIT */\n#include "gl_stub_runtime.h"\n#include "gl_opcodes.h"\n\n')
    hf = open(os.path.join(outdir,'gl_opcodes.h'),'w')
    hf.write('/* Auto-generated GL opcodes - DO NOT EDIT */\n#ifndef GL_OPCODES_H\n#define GL_OPCODES_H\n#define VFL_GL_OP_BASE 0x1000\n')
    df = open(os.path.join(outdir,'gl_dispatch.c'),'w')
    df.write('/* Auto-generated host GL dispatch table - DO NOT EDIT */\n#include "VFLGLDispatch.h"\n\n')
    for i, c in enumerate(selected):
        name = c.find('proto/name').text
        hf.write(f'#define VFL_GL_OPCODE_{name} (VFL_GL_OP_BASE + {i})\n')
        stub,_ = gen_guest_stub(c, i)
        gf.write(stub + '\n\n')
        df.write(gen_host_dispatch(c) + '\n')
    hf.write('\n#endif\n')
    gf.close(); hf.close(); df.close()
    print(f'generated {len(selected)} stubs + dispatch')

if __name__ == '__main__':
    main()
