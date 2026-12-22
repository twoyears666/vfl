#!/usr/bin/env python3
"""从 gl.xml 生成完整的 GL 转发层（guest stubs + host dispatch）。

- guest: 666 个 glXXX 拦截函数（RPC 转发；失败 fallback 到 dlsym(RTLD_NEXT) 真函数）
- host:  666 个解包函数（按同一布局读参数，dlsym 调 ANGLE 的 glXXX）
- opcode: VFL_GL_OP_BASE + 索引，唯一来源

参数序列化（对称）：
  标量: 原始字节（sizeof）
  指针: [8 字节 guest 指针][4 字节长度][数据]（长度 0 表示只传指针值）
"""
import xml.etree.ElementTree as ET
import sys, os, re

# 指针参数长度规则：函数名 -> {参数名: C 表达式}
PTR_LEN = {
    'glBufferData':      {'data': 'size'},
    'glBufferSubData':   {'data': 'size'},
    'glNamedBufferData': {'data': 'size'},
    'glNamedBufferSubData': {'data': 'size'},
    'glMaterialfv':      {'params': '16'},
    'glMaterialf':       {},
    'glLightfv':         {'params': '16'},
    'glLightModelfv':    {'params': '16'},
    'glFogfv':           {'params': '16'},
    'glTexParameterfv':  {'params': '16'},
    'glTexParameteriv':  {'params': '16'},
    'glGetIntegerv':     {'data': '4'},
    'glGetFloatv':       {'data': '4'},
    'glGetBooleanv':     {'data': '1'},
    'glGetDoublev':      {'data': '8'},
    'glGenTextures':     {'textures': 'n*4'},
    'glGenBuffers':      {'buffers': 'n*4'},
    'glGenFramebuffers': {'framebuffers': 'n*4'},
    'glGenRenderbuffers':{'renderbuffers': 'n*4'},
    'glGenVertexArrays': {'arrays': 'n*4'},
    'glBindAttribLocation': {'name': 'STR'},
    'glGetUniformLocation': {'name': 'STR'},
    'glGetAttribLocation':  {'name': 'STR'},
    'glShaderSource':    {'string': '0'},
    'glDrawElements':    {'indices': '0'},
    'glVertexPointer':   {'pointer': '0'},
    'glNormalPointer':   {'pointer': '0'},
    'glTexCoordPointer': {'pointer': '0'},
    'glColorPointer':    {'pointer': '0'},
    'glTexImage2D':      {'pixels': '0'},
    'glTexSubImage2D':   {'pixels': '0'},
}

def core_commands(root):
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

def param_info(p):
    name = p.find('name').text
    el = p.find('ptype')
    ptype = el.text if el is not None else 'GLvoid'
    texts = list(p.itertext())
    prefix = ''
    for t in texts:
        if t == name: break
        prefix += t
    stars = prefix.count('*')
    is_const = 'const' in prefix
    m = re.search(r'\[([^\]]*)\]', ''.join(texts))
    suffix = m.group(0) if m else ''
    return dict(name=name, ptype=ptype, stars=stars, is_const=is_const,
                suffix=suffix, is_ptr=(stars > 0 or bool(suffix)))

def decl_for(pi):
    parts = []
    if pi['is_const']: parts.append('const')
    parts.append(pi['ptype'])
    d = ' '.join(parts) + (' ' + '*'*pi['stars'] if pi['stars'] else '')
    return f'{d} {pi["name"]}{pi["suffix"]}'.strip()

def rettype_of(proto):
    # 用 itertext 拿完整文本（含 const / 指针 *），否则 glGetString 会被错生成
    # 成返回 GLubyte 而不是 const GLubyte *。
    full = ''.join(proto.itertext())
    name = proto.find('name').text
    idx = full.find(name)
    rt = full[:idx].strip() if idx >= 0 else full.strip()
    return rt or 'void'

def gen_guest(cmd):
    proto = cmd.find('proto')
    name = proto.find('name').text
    rt = rettype_of(proto)
    params = [param_info(p) for p in cmd.findall('param')]
    arglist = ', '.join(decl_for(p) for p in params) or 'void'
    L = []
    L.append(f'{rt} {name}({arglist}) {{')
    if name == 'glViewport':
        L.append('    extern void vfl_present_set_viewport(int, int, int, int);')
        L.append('    vfl_present_set_viewport(x, y, width, height);')
    L.append(f'    GL_STUB_ENTER({name});')
    for p in params:
        if p['is_ptr']:
            ln = PTR_LEN.get(name, {}).get(p['name'], '0')
            if ln == 'STR':
                ln = f'({p["name"]} ? strlen((const char *)({p["name"]})) + 1 : 0)'
            L.append(f'    GL_STUB_PARAM_PTR({p["name"]}, {ln});')
        else:
            L.append(f'    GL_STUB_PARAM({p["name"]});')
    if rt == 'void':
        L.append('    if (GL_STUB_RPC() == 0) return;')
        L.append(f'    typedef void (*_fn)({", ".join(("const " if p["is_const"] else "") + p["ptype"] + ("*"*p["stars"]) for p in params) or "void"});')
        L.append(f'    static _fn real = NULL;')
        L.append(f'    if (!real) real = (_fn)dlsym(RTLD_NEXT, "{name}");')
        L.append(f'    if (real) real({", ".join(p["name"] for p in params)});')
    else:
        # 非 void 返回
        if '*' in rt:
            L.append(f'    static char _buf[1024]; uint32_t _rl = sizeof(_buf);')
            L.append(f'    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, _buf, &_rl) == 0 && _rl > 0)')
            L.append(f'        return ({rt})_buf;')
            L.append(f'    return NULL;')
        else:
            L.append(f'    {rt} _rv; uint32_t _rl = sizeof(_rv);')
            L.append(f'    if (vfl_rpc_call(g_ctx.opcode, g_ctx.buf, g_ctx.off, &_rv, &_rl) == 0) return _rv;')
            L.append(f'    typedef {rt} (*_fn)({", ".join(("const " if p["is_const"] else "") + p["ptype"] + ("*"*p["stars"]) for p in params) or "void"});')
            L.append(f'    static _fn real = NULL;')
            L.append(f'    if (!real) real = (_fn)dlsym(RTLD_NEXT, "{name}");')
            L.append(f'    return real ? real({", ".join(p["name"] for p in params)}) : ({rt})0;')
    L.append('}')
    return '\n'.join(L)

def gen_host(cmd, idx):
    proto = cmd.find('proto')
    name = proto.find('name').text
    rt = rettype_of(proto)
    params = [param_info(p) for p in cmd.findall('param')]
    argtypes = ', '.join(p['ptype'] + ('*'*p['stars']) for p in params) or 'void'
    L = []
    L.append(f'/* {name} */')
    L.append(f'static {rt} (*fn_{name})({argtypes});')
    L.append(f'static void disp_{name}(VFLStubReader *rd) {{')
    L.append(f'    if (!fn_{name}) fn_{name} = ({rt}(*)({argtypes}))VFLGLLookup("{name}");')
    # 解包
    for p in params:
        if p['is_ptr']:
            L.append(f'    {p["ptype"]} *{p["name"]} = NULL;')
            L.append(f'    VFL_READ_PTR(rd, (void**)&{p["name"]});')
        else:
            L.append(f'    {p["ptype"]} {p["name"]};')
            L.append(f'    VFL_READ_SCALAR(rd, &{p["name"]}, sizeof({p["name"]}));')
    call = f'fn_{name}({", ".join(p["name"] for p in params)})'
    if rt == 'void':
        L.append(f'    if (fn_{name}) {call}; else VFLGLLogMissing("{name}");')
    elif '*' in rt:
        L.append(f'    if (fn_{name}) {{ {rt} _r = {call}; if (_r) VFL_SET_STRING((const char*)_r); }} else VFLGLLogMissing("{name}");')
    else:
        L.append(f'    if (fn_{name}) {{ {rt} _r = {call}; VFL_SET_RESULT(&_r, sizeof(_r)); }} else VFLGLLogMissing("{name}");')
    L.append('}')
    return '\n'.join(L)

def main():
    tree = ET.parse(sys.argv[1]); root = tree.getroot()
    outdir = sys.argv[2]; os.makedirs(outdir, exist_ok=True)
    core = core_commands(root)
    # 立即模式（glBegin/glEnd/glVertex*/glColor*/glNormal*/glTexCoord*/...）
    # ANGLE 没有，由 gen_immediate.py 生成 gl_immediate.c 实现，这里跳过。
    import re as _re
    IMM_RE = _re.compile(
        r'^gl(Vertex[234][dfis]v?|Color[34](?:b|d|f|i|s|ub|ui|us)v?'
        r'|Normal3(?:b|d|f|i|s)v?|TexCoord[1234](?:d|f|i|s)v?'
        r'|MultiTexCoord[1234](?:d|f|i|s)v?|EdgeFlagv?|Index(?:d|f|i|s|ub)v?'
        r'|FogCoord(?:d|f)v?|SecondaryColor3(?:b|d|f|i|s|ub|ui|us)v?)$')
    def is_immediate(name):
        return name in ('glBegin', 'glEnd') or bool(IMM_RE.match(name))
    # glReadPixels 由 libGL_vfl.c 手写（走 VFL_OP_READ_PIXELS 专用 opcode）
    cmds = [c for c in root.find('commands')
            if c.find('proto/name').text in core
            and not is_immediate(c.find('proto/name').text)
            and c.find('proto/name').text != 'glReadPixels']
    print(f'core GL functions: {len(cmds)}')

    hdr = open(os.path.join(outdir, 'gl_opcodes.h'), 'w')
    hdr.write('/* Auto-generated GL opcodes - DO NOT EDIT */\n#ifndef GL_OPCODES_H\n#define GL_OPCODES_H\n')
    hdr.write('#define VFL_GL_OP_BASE 0x1000\n')
    gf = open(os.path.join(outdir, 'gl_stubs.c'), 'w')
    gf.write('/* Auto-generated GL guest stubs - DO NOT EDIT */\n#include "gl_stub_runtime.h"\n#include "gl_opcodes.h"\n\n')
    hf = open(os.path.join(outdir, 'gl_dispatch.c'), 'w')
    hf.write('/* Auto-generated host GL dispatch - DO NOT EDIT */\n#include "VFLGLDispatch.h"\n\n')
    for i, c in enumerate(cmds):
        name = c.find('proto/name').text
        hdr.write(f'#define VFL_GL_OPCODE_{name} (VFL_GL_OP_BASE + {i})\n')
        gf.write(gen_guest(c) + '\n\n')
        hf.write(gen_host(c, i) + '\n\n')
    # dispatch table
    hf.write('const VFLGLDispatchFn gVFLGLDispatch[] = {\n')
    for c in cmds:
        hf.write(f'    disp_{c.find("proto/name").text},\n')
    hf.write('};\n')
    hf.write(f'const uint32_t gVFLGLDispatchCount = {len(cmds)};\n')
    hdr.write('\n#endif\n')
    hdr.close(); gf.close(); hf.close()
    print(f'generated {len(cmds)} stubs + host dispatch')

if __name__ == '__main__':
    main()
