#!/usr/bin/env python3
"""从 gl.xml 生成 guest 侧立即模式实现（glBegin/glEnd/glVertex*/glColor*/...）。

ANGLE 没有立即模式（GLES1 只有 client arrays），所以这一层在 guest 侧把顶点
累积到数组，glEnd 时一次 RPC 发给 host，host 用 glVertexPointer/glDrawArrays 画。
"""
import xml.etree.ElementTree as ET
import re, sys

def core_commands(root):
    core = set()
    for feat in root.findall('feature'):
        if feat.get('api') != 'gl': continue
        try:
            if float(feat.get('number', '')) > 3.2: continue
        except ValueError: continue
        for req in feat.findall('require'):
            for c in req.findall('command'): core.add(c.get('name'))
    return core

IMM_RE = re.compile(
    r'^gl(Vertex[234][dfis]v?|Color[34](?:b|d|f|i|s|ub|ui|us)v?'
    r'|Normal3(?:b|d|f|i|s)v?|TexCoord[1234](?:d|f|i|s)v?'
    r'|MultiTexCoord[1234](?:d|f|i|s)v?|EdgeFlagv?|Index(?:d|f|i|s|ub)v?'
    r'|FogCoord(?:d|f)v?|SecondaryColor3(?:b|d|f|i|s|ub|ui|us)v?)$')

def rettype_of(proto):
    full = ''.join(proto.itertext())
    name = proto.find('name').text
    idx = full.find(name)
    return (full[:idx].strip() if idx >= 0 else 'void') or 'void'

def gen(cmd):
    proto = cmd.find('proto')
    name = proto.find('name').text
    params = cmd.findall('param')
    decl = []
    for p in params:
        el = p.find('ptype')
        pt = el.text if el is not None else 'GLvoid'
        full = ''.join(p.itertext())
        stars = full[:full.find(p.find('name').text)].count('*')
        decl.append(f'{pt} {"*" * stars}{p.find("name").text}'.strip())
    arglist = ', '.join(decl) or 'void'
    pnames = [p.find('name').text for p in params]
    L = [f'void {name}({arglist}) {{']
    if name == 'glBegin':
        L.append('    vfl_imm_begin(mode);')
    elif name == 'glEnd':
        L.append('    vfl_imm_end();')
    elif name.startswith('glVertex'):
        # 取维度 + 分量
        dim = int(re.search(r'(\d)', name).group(1))
        if name.endswith('v'):
            zexpr = f'{pnames[0]}[2]' if dim > 2 else '0.0f'
            L.append(f'    vfl_imm_vertex({pnames[0]}[0], {pnames[0]}[1], {zexpr});')
        else:
            x = pnames[0]
            y = pnames[1] if dim > 1 else '0.0f'
            z = pnames[2] if dim > 2 else '0.0f'
            L.append(f'    vfl_imm_vertex((float){x}, (float){y}, (float){z});')
    elif name.startswith('glColor'):
        dim = int(re.search(r'(\d)', name).group(1))
        if name.endswith('v'):
            a = pnames[0]
            aexpr = f'{a}[3]' if dim > 3 else '1.0f'
            L.append(f'    vfl_imm_color({a}[0], {a}[1], {a}[2], {aexpr});')
        else:
            r = pnames[0]; g = pnames[1] if dim > 1 else '0.0f'
            b = pnames[2] if dim > 2 else '0.0f'
            a = pnames[3] if dim > 3 else '1.0f'
            L.append(f'    vfl_imm_color((float){r}, (float){g}, (float){b}, (float){a});')
    elif name.startswith('glNormal3'):
        if name.endswith('v'):
            a = pnames[0]
            L.append(f'    vfl_imm_normal({a}[0], {a}[1], {a}[2]);')
        else:
            L.append(f'    vfl_imm_normal((float){pnames[0]}, (float){pnames[1]}, (float){pnames[2]});')
    elif name.startswith('glMultiTexCoord'):
        # 忽略 target（单元 0）
        dim = int(re.search(r'(\d)', name).group(1))
        if name.endswith('v'):
            a = pnames[1]
            texpr = f'{a}[1]' if dim > 1 else '0.0f'
            L.append(f'    vfl_imm_texcoord({a}[0], {texpr});')
        else:
            s = pnames[1]; t = pnames[2] if dim > 1 else '0.0f'
            L.append(f'    vfl_imm_texcoord((float){s}, (float){t});')
    elif name.startswith('glTexCoord'):
        dim = int(re.search(r'(\d)', name).group(1))
        if name.endswith('v'):
            a = pnames[0]
            texpr = f'{a}[1]' if dim > 1 else '0.0f'
            L.append(f'    vfl_imm_texcoord({a}[0], {texpr});')
        else:
            s = pnames[0]; t = pnames[1] if dim > 1 else '0.0f'
            L.append(f'    vfl_imm_texcoord((float){s}, (float){t});')
    else:
        # EdgeFlag/Index/FogCoord/SecondaryColor：忽略（不影响几何）
        L.append('    (void)0;')
    L.append('}')
    return '\n'.join(L)

def main():
    tree = ET.parse(sys.argv[1]); root = tree.getroot()
    core = core_commands(root)
    cmds = [c for c in root.find('commands')
            if c.find('proto/name').text in core
            and (c.find('proto/name').text in ('glBegin', 'glEnd')
                 or IMM_RE.match(c.find('proto/name').text))]
    out = open(sys.argv[2], 'w')
    out.write('/* Auto-generated immediate-mode GL (guest) - DO NOT EDIT */\n')
    out.write('#include "gl_immediate.h"\n\n')
    for c in cmds:
        out.write(gen(c) + '\n\n')
    out.close()
    print(f'generated {len(cmds)} immediate-mode functions')

if __name__ == '__main__':
    main()
