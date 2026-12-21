#!/usr/bin/env python3
"""从 Khronos gl.xml 生成通用 GL ABI 转发 stub。

每个 glXXX 函数：
1. 打包所有参数到一个 buffer（标量直接 memcpy，指针按 count 长度拷贝）
2. 走 RPC 转发到 host
3. host 执行后返回结果

生成的代码用统一的序列化策略，不针对任何具体应用。
"""
import xml.etree.ElementTree as ET
import sys, re

def parse_params(cmd):
    """解析函数参数，返回 [(ptype, name, is_ptr)]"""
    out = []
    for p in cmd.findall('param'):
        name = p.find('name').text
        ptype_el = p.find('ptype')
        ptype = ptype_el.text if ptype_el is not None else ''
        # 完整类型文本（含指针/const/数组）
        full = ''.join(p.itertext()).strip()
        is_ptr = '*' in full or '[' in full
        out.append((ptype, name, full, is_ptr))
    return out

def decl_for_param(p):
    """从 param XML 元素构造 C 声明（类型 + 名字，含指针）。"""
    name = p.find('name').text
    ptype_el = p.find('ptype')
    ptype = ptype_el.text if ptype_el is not None else ''
    # 指针符号数量：从 ptype 之后的文本（name 之前）里数 '*'
    # itertext 顺序通常是 [ptype文本, 指针/const文本, name文本]
    texts = list(p.itertext())
    # 找到 name 的位置（精确匹配）
    prefix = ''
    for t in texts:
        if t == name:
            break
        prefix += t
    stars = prefix.count('*')
    is_const = 'const' in prefix
    # 数组后缀
    suffix = ''
    import re
    m = re.search(r'\[[^]]*\]', ''.join(texts))
    if m: suffix = m.group(0)
    # 构造：const? type * name
    ctype = ptype if ptype else 'GLvoid'
    parts = []
    if is_const: parts.append('const')
    parts.append(ctype)
    decl = ' '.join(parts) + (' ' + '*'*stars if stars else '')
    return f'{decl} {name}{suffix}'.strip()


def gen_stub(cmd):
    proto = cmd.find('proto')
    name = proto.find('name').text
    rettype_el = proto.find('type')
    rettype = rettype_el.text if rettype_el is not None else 'void'
    params = cmd.findall('param')

    arglist = ', '.join(decl_for_param(p) for p in params)
    if not arglist:
        arglist = 'void'

    lines = [f'/* auto-generated from gl.xml */']
    lines.append(f'{rettype} {name}({arglist}) {{')
    lines.append(f'    GL_STUB_ENTER({name});')
    for p in params:
        pname = p.find('name').text
        full = ''.join(p.itertext())
        is_ptr = '*' in full or '[' in full
        if is_ptr:
            lines.append(f'    GL_STUB_PARAM_PTR({pname});')
        else:
            lines.append(f'    GL_STUB_PARAM({pname});')
    lines.append(f'    GL_STUB_CALL();')
    lines.append('}')
    return '\n'.join(lines)


def main():
    tree = ET.parse(sys.argv[1])
    root = tree.getroot()
    cmds = root.find('commands')
    # 只生成核心 GL 函数（排除 GLX/WGL/EGL 扩展）
    # 只生成 GL 1.0-3.2 核心函数（从 feature 标签收集）
    core_names = set()
    for feat in root.findall('feature'):
        if feat.get('api') != 'gl':
            continue
        num = feat.get('number', '')
        try:
            if float(num) > 3.2:
                continue
        except ValueError:
            continue
        for req in feat.findall('require'):
            for c in req.findall('command'):
                core_names.add(c.get('name'))
    print(f'core GL 1.0-3.2 functions: {len(core_names)}')

    count = 0
    hdr = open(sys.argv[2] + '.h', 'w')
    hdr.write('/* Auto-generated GL opcodes - DO NOT EDIT */\n')
    hdr.write('#ifndef GL_OPCODES_H\n#define GL_OPCODES_H\n\n')
    hdr.write('#define VFL_GL_OP_BASE 0x1000\n\n')
    with open(sys.argv[2], 'w') as f:
        f.write('/* Auto-generated GL ABI stubs - DO NOT EDIT */\n')
        f.write('#include "gl_stub_runtime.h"\n')
        f.write('#include "' + sys.argv[2].split('/')[-1] + '.h"\n\n')
        for cmd in cmds:
            name = cmd.find('proto/name').text
            if name not in core_names:
                continue
            hdr.write(f'#define VFL_GL_OPCODE_{name} (VFL_GL_OP_BASE + {count})\n')
            f.write(gen_stub(cmd) + '\n\n')
            count += 1
    hdr.write('\n#endif\n')
    hdr.close()
    print(f'generated {count} stubs + opcodes')

if __name__ == '__main__':
    main()
