#!/usr/bin/env python3
"""从 vk.xml 生成 Vulkan 全量转发层（guest stubs + host dispatch + 结构体编解码）。

输出（写入 outdir）：
  vk_gen_opcodes.h   opcode 定义（VFL_OP_VK_BASE + 0x1000 + 索引）
  vk_gen_codec.c     结构体 pack/unpack + pNext 链 + 结构体表
  vk_gen_stubs.c     guest 侧 vkXXX 函数（ICD 实现）
  vk_gen_dispatch.c  host 侧解包 + 调用 MoltenVK

序列化格式（guest ↔ host 对称）：
  标量/句柄: 原始字节
  指针:      u32 present; 若 present 则跟数据
  结构体:    sizeof(struct) 字节 + 各指针成员的数据（pNext 链递归）
  数组:      u32 count + count 个元素
"""
import xml.etree.ElementTree as ET
import sys, os, re

CORE_MAX = 1.3

# ---------------- 解析 ----------------

def core_cmds(root):
    names = set()
    for feat in root.findall('feature'):
        api = feat.get('api', '')
        if 'vulkan' not in api.split(','):
            continue   # 跳过 vulkansc / vulkanbase 等
        try:
            num = float(feat.get('number', '0') or 0)
        except ValueError:
            num = 0
        if num > CORE_MAX:
            continue
        for req in feat.findall('require'):
            for c in req.findall('command'):
                names.add(c.get('name'))
    return names

def parse_decl(e):
    full = ''.join(e.itertext())
    nm = e.find('name').text
    idx = full.find(nm)
    if idx < 0:
        idx = full.rfind(nm)
    prefix = full[:idx]
    suffix = full[idx + len(nm):]
    m = re.match(r'\s*(\[[^\]]*\])?', suffix)
    arr = m.group(1) if m and m.group(1) else ''
    te = e.find('type')
    if te is None:
        te = e.find('ptype')
    base = te.text if te is not None else ''
    ln = e.get('len')
    if ln:
        first = ln.split(',')[0].strip()
        ln = first if re.match(r'^[A-Za-z_][A-Za-z0-9_]*(?:->[A-Za-z_][A-Za-z0-9_]*)?$', first) else None
    al = e.get('altlen')
    if al:
        first = al.split(',')[0].strip()
        al = first if re.match(r'^[A-Za-z_][A-Za-z0-9_ /]*$', first) else None
    stars = prefix.count('*')
    return {
        'name': nm, 'base': base,
        'stars': stars,
        'const': prefix.strip().startswith('const'),
        'array': arr,
        'len': ln,
        'altlen': al,
        'optional': e.get('optional'),
        'values': e.get('values'),   # sType 常量名（pNext 表构建必需）
    }

def collect(root):
    structs, unions, handles = {}, {}, set()
    for ty in root.find('types'):
        cat = ty.get('category')
        name = ty.get('name')
        if not name:
            nm_el = ty.find('name')
            name = nm_el.text if nm_el is not None else None
        if not name:
            continue
        if cat == 'handle':
            handles.add(name)
        elif cat == 'struct':
            # vk.xml 对部分成员按 api 声明了多份（如 VkGraphicsPipelineCreateInfo.pStages
            # 同时有 vulkan,vulkanbase 与 vulkansc 两条），按名字去重，避免序列化两次
            members = [parse_decl(m) for m in ty.findall('member')]
            seen_m = set(); uniq_m = []
            for m in members:
                if m['name'] not in seen_m:
                    seen_m.add(m['name']); uniq_m.append(m)
            structs[name] = uniq_m
        elif cat == 'union':
            unions[name] = [parse_decl(m) for m in ty.findall('member')]
    return structs, unions, handles

def parse_cmds(root):
    out = []
    seen = set()
    for c in root.find('commands'):
        proto = c.find('proto')
        if proto is None:
            continue
        name = proto.find('name').text
        if name in seen:
            continue
        seen.add(name)
        full = ''.join(proto.itertext())
        idx = full.find(name)
        rt = full[:idx].strip() or 'void'
        params = [parse_decl(p) for p in c.findall('param')]
        # vk.xml 个别扩展有重复 param 声明（如 VK_KHR_swapchain），按名字去重
        seen_p = set(); uniq = []
        for pm in params:
            if pm['name'] not in seen_p:
                seen_p.add(pm['name']); uniq.append(pm)
        out.append({'name': name, 'ret': rt, 'params': uniq})
    return out

def stype_values(root):
    vals = {}
    for ty in root.find('types'):
        if ty.get('category') == 'enum' and ty.get('name') == 'VkStructureType':
            for v in ty.findall('enum'):
                n = v.get('name'); val = v.get('value')
                if n and val is not None:
                    try: vals[n] = int(val, 0)
                    except ValueError: pass
    # 扩展 sType：vk.xml 用 extnumber + offset 而非 value。
    # 规范公式：1000000000 + (extnumber - 1) * 1000 + offset
    # sType 枚举可能出现在 <extensions> 或 <feature> 的 <require> 里
    # （feature 里的提升枚举带 extnumber 属性）。
    containers = list(root.find('extensions')) + list(root.findall('feature'))
    for ext in containers:
        extnum = ext.get('number')
        try:
            base_ext = int(extnum) if extnum else 0
        except ValueError:
            base_ext = 0
        for req in ext.findall('require'):
            for v in req.findall('enum'):
                if v.get('extends') != 'VkStructureType':
                    continue
                n = v.get('name'); off = v.get('offset')
                if not n:
                    continue
                # 提升到核心的枚举带显式 value（如 Vulkan11/12/13Features 的 49/51/53）
                if off is None and v.get('value') is not None:
                    try: vals[n] = int(v.get('value'), 0)
                    except ValueError: pass
                    continue
                if off is None:
                    continue
                try:
                    en_s = v.get('extnumber')
                    en = int(en_s) if en_s else base_ext
                    if not en:
                        continue
                    val = 1000000000 + (en - 1) * 1000 + int(off)
                    if v.get('dir') == '-':
                        val = -val
                    vals[n] = val
                except ValueError:
                    pass
    return vals

# ---------------- 结构体 codec ----------------


def struct_has_fnptr(name, structs, _seen=None):
    """结构体（递归）是否含函数指针成员：含则不做指针序列化。"""
    if _seen is None:
        _seen = set()
    if name in _seen:
        return False
    _seen.add(name)
    for m in structs.get(name, []):
        if m['base'].startswith('PFN_') or m['name'].lower().startswith('pfn'):
            return True
        if m['base'] in structs and struct_has_fnptr(m['base'], structs, _seen):
            return True
    return False

def gen_struct_codec(name, members, structs, handles):
    """生成 pack/unpack（按值，不带 present 标志）。"""
    L = []
    L.append(f'static void vfl_vk_pack_{name}(VflVkWriter *w, const {name} *s) {{')
    if any(m['name'] == 'pNext' for m in members):
        # 不能把 s->pNext 的指针值写进 wire，否则 host unpack 后是野指针
        L.append(f'    uint8_t _sh[sizeof(*s)]; memcpy(_sh, s, sizeof(*s));')
        L.append('    { void *_null = NULL; memcpy(_sh + 8, &_null, 8); }')
        L.append(f'    vfl_vk_w_bytes(w, _sh, (uint32_t)sizeof(*s));')
    else:
        L.append(f'    vfl_vk_w_bytes(w, s, (uint32_t)sizeof(*s));')
    for m in members:
        if m['stars'] == 0:
            continue
        if m['name'] == 'pNext':
            L.append('    vfl_vk_pack_pnext(w, s->pNext);')
            continue
        base = m['base']
        if base == 'char' and m['stars'] >= 2:
            ln = ('s->' + m['len']) if m['len'] else '0'
            L.append(f'    {{ uint32_t _n = (uint32_t)({ln}); vfl_vk_w_u32(w, _n); '
                     f'for (uint32_t _i = 0; _i < _n; ++_i) {{ '
                     f'const char *_s = s->{m["name"]} ? s->{m["name"]}[_i] : NULL; '
                     f'uint32_t _l = _s ? (uint32_t)strlen(_s) + 1 : 0; vfl_vk_w_u32(w, _l); '
                     f'if (_l) vfl_vk_w_bytes(w, _s, _l); }} }}')
        elif m['len'] or m.get('altlen'):
            ln = ('s->' + m['len']) if m['len'] else re.sub(
                r'\b([A-Za-z_][A-Za-z0-9_]*)\b', r's->\1', m['altlen'])
            if m['len'] == 'null-terminated' or base == 'char':
                L.append(f'    {{ uint32_t _n = s->{m["name"]} ? (uint32_t)strlen((const char*)s->{m["name"]}) + 1 : 0; '
                         f'vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->{m["name"]}, _n); }}')
            elif base in handles:
                # handle 数组（如 VkSemaphoreWaitInfo.pSemaphores）：按 guest ID 逐个写
                L.append(f'    {{ uint32_t _n = s->{m["name"]} ? (uint32_t)({ln}) : 0; vfl_vk_w_u32(w, _n); '
                         f'for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_w_u64(w, (uint64_t)s->{m["name"]}[_i]); }}')
            elif base in structs and m['stars'] == 1:
                # 结构体数组：逐元素 pack（内部 handle 需转换、pNext 需序列化）
                L.append(f'    {{ uint32_t _n = (uint32_t)({ln}); '
                         f'if (!s->{m["name"]}) _n = 0; vfl_vk_w_u32(w, _n); '
                         f'for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_{base}(w, &s->{m["name"]}[_i]); }}')
            else:
                # 指针为 NULL 时必须写 0 个元素（否则 host 驱动写入新 count 而
                # 没有元素数据，guest 端读流会失步）
                L.append(f'    {{ uint32_t _n = s->{m["name"]} ? (uint32_t)({ln}) : 0; vfl_vk_w_u32(w, _n); '
                         f'if (_n) vfl_vk_w_bytes(w, s->{m["name"]}, _n * (uint32_t)sizeof(*s->{m["name"]})); }}')
        elif base == 'char':
            L.append(f'    {{ uint32_t _n = s->{m["name"]} ? (uint32_t)strlen((const char*)s->{m["name"]}) + 1 : 0; '
                     f'vfl_vk_w_u32(w, _n); if (_n) vfl_vk_w_bytes(w, s->{m["name"]}, _n); }}')
        elif base in structs and m['stars'] == 1 and not struct_has_fnptr(base, structs):
            # 单个结构体指针（如 pDepthAttachment）：present 标志 + 递归 pack
            L.append(f'    {{ vfl_vk_w_u32(w, s->{m["name"]} ? 1 : 0); '
                     f'if (s->{m["name"]}) vfl_vk_pack_{base}(w, s->{m["name"]}); }}')
        else:
            # 单标量指针（如 pSampleMask）：present + 标量值；与 unpack 严格对称
            if base in ('uint8_t','uint16_t','uint32_t','uint64_t','int8_t','int16_t','int32_t','int64_t','float','size_t','VkSampleMask','VkBool32','VkDeviceSize'):
                L.append(f'    {{ vfl_vk_w_u32(w, s->{m["name"]} ? 1 : 0); '
                         f'{base} _v = s->{m["name"]} ? *s->{m["name"]} : ({base})0; '
                         f'vfl_vk_w_bytes(w, &_v, (uint32_t)sizeof(_v)); }}')
            else:
                L.append('    vfl_vk_w_u32(w, 0);')
    L.append('}')
    L.append('')
    L.append(f'static void vfl_vk_unpack_{name}(VflVkReader *r, {name} *s) {{')
    has_pnext = any(m['name'] == 'pNext' for m in members)
    if has_pnext:
        L.append('    void *_orig_pnext = NULL; memcpy(&_orig_pnext, (uint8_t *)s + 8, 8);')
    L.append(f'    vfl_vk_r_bytes(r, s, (uint32_t)sizeof(*s));')
    for m in members:
        # 结构体内的 Vulkan handle 字段：guest ID → host 真实 handle
        if m['base'] in handles and m['stars'] == 0 and not m['array']:
            L.append(f'    s->{m["name"]} = ({m["base"]})VFLVkCodecHandle((uint64_t)s->{m["name"]});')
    for m in members:
        if m['stars'] == 0:
            continue
        if m['name'] == 'pNext':
            L.append('    s->pNext = vfl_vk_unpack_pnext(r, _orig_pnext);')
            continue
        base = m['base']
        if base == 'char' and m['stars'] >= 2:
            L.append(f'    {{ uint32_t _n; vfl_vk_r_u32(r, &_n); '
                     f'if (_n) {{ char **_arr = calloc(_n, sizeof(char *)); '
                     f'for (uint32_t _i = 0; _i < _n; ++_i) {{ uint32_t _l; vfl_vk_r_u32(r, &_l); '
                     f'if (_l) {{ char *_s = malloc(_l); vfl_vk_r_bytes(r, _s, _l); _arr[_i] = _s; }} }} '
                     f's->{m["name"]} = (const char *const *)_arr; }} else s->{m["name"]} = NULL; }}')
        elif m['len'] or m.get('altlen'):
            ln = m['len']
            if ln == 'null-terminated' or base == 'char':
                L.append(f'    {{ uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0; '
                         f'if (_n) {{ char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->{m["name"]} = _p; }} '
                         f'else s->{m["name"]} = NULL; }}')
            elif base in handles:
                # handle 数组：读 guest ID 并转成 host 真实 handle
                L.append(f'    {{ uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 4096) _n = 0; '
                         f'if (_n) {{ {base} *_p = calloc(_n, sizeof({base})); '
                         f'for (uint32_t _i = 0; _i < _n; ++_i) {{ uint64_t _id; vfl_vk_r_u64(r, &_id); '
                         f'_p[_i] = ({base})VFLVkCodecHandle(_id); }} s->{m["name"]} = _p; }} '
                         f'else s->{m["name"]} = NULL; }}')
            elif base in structs and m['stars'] == 1:
                L.append(f'    {{ uint32_t _n; vfl_vk_r_u32(r, &_n); '
                         f'if (_n > 4096) _n = 0; '
                         f'if (_n) {{ {base} *_p = calloc(_n, sizeof({base})); '
                         f'for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_unpack_{base}(r, &_p[_i]); '
                         f's->{m["name"]} = _p; }} else s->{m["name"]} = NULL; }}')
            else:
                L.append(f'    {{ uint32_t _n; vfl_vk_r_u32(r, &_n); if (_n > 65536) _n = 0; '
                         f'if (_n) {{ void *_p = malloc(_n * sizeof(*s->{m["name"]})); '
                         f'vfl_vk_r_bytes(r, _p, _n * (uint32_t)sizeof(*s->{m["name"]})); s->{m["name"]} = _p; }} '
                         f'else s->{m["name"]} = NULL; }}')
        elif base == 'char':
            L.append(f'    {{ uint32_t _n; vfl_vk_r_u32(r, &_n); '
                     f'if (_n) {{ char *_p = malloc(_n); vfl_vk_r_bytes(r, _p, _n); s->{m["name"]} = _p; }} '
                     f'else s->{m["name"]} = NULL; }}')
        elif base in structs and m['stars'] == 1 and not struct_has_fnptr(base, structs):
            L.append(f'    {{ uint32_t _p; vfl_vk_r_u32(r, &_p); '
                     f'if (_p) {{ {base} *_s = calloc(1, sizeof({base})); vfl_vk_unpack_{base}(r, _s); '
                     f's->{m["name"]} = _s; }} else s->{m["name"]} = NULL; }}')
        else:
            if base in ('uint8_t','uint16_t','uint32_t','uint64_t','int8_t','int16_t','int32_t','int64_t','float','size_t','VkSampleMask','VkBool32','VkDeviceSize'):
                L.append(f'    {{ uint32_t _present; vfl_vk_r_u32(r, &_present); '
                         f'{base} _v; vfl_vk_r_bytes(r, &_v, (uint32_t)sizeof(_v)); '
                         f'if (_present) {{ {base} *_p = malloc(sizeof({base})); *_p = _v; s->{m["name"]} = _p; }} '
                         f'else s->{m["name"]} = NULL; }}')
            else:
                L.append(f'    {{ uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; s->{m["name"]} = NULL; }}')
    L.append('}')
    L.append('')
    return '\n'.join(L)

# ---------------- 命令生成 ----------------


def len_expr(p, params):
    """把 vk.xml 的 len 属性解析成 C 表达式（可能为 None）。"""
    ln = p.get('len')
    if not ln:
        return None
    if ln == 'null-terminated':
        return 'STR'
    if re.match(r'^[A-Za-z_][A-Za-z0-9_]*$', ln):
        tgt = next((q for q in params if q['name'] == ln), None)
        if tgt is not None and tgt['stars'] > 0:
            return f'(*{ln})'
        return ln
    m = re.match(r'^([A-Za-z_][A-Za-z0-9_]*)->([A-Za-z_][A-Za-z0-9_]*)$', ln)
    if m:
        tgt = next((q for q in params if q['name'] == m.group(1)), None)
        if tgt is not None and tgt['stars'] > 0:
            return f'({m.group(1)}->{m.group(2)})'
    return None


# Zink 需要的扩展（Mesa 25 zink_screen.c 的 required/optional 集）
ZINK_EXTS = {
    'VK_EXT_4444_formats',
    'VK_EXT_attachment_feedback_loop_dynamic_state',
    'VK_EXT_attachment_feedback_loop_layout',
    'VK_EXT_blend_operation_advanced',
    'VK_EXT_border_color_swizzle',
    'VK_EXT_calibrated_timestamps',
    'VK_EXT_color_write_enable',
    'VK_EXT_conditional_rendering',
    'VK_EXT_custom_border_color',
    'VK_EXT_depth_clamp_zero_one',
    'VK_EXT_depth_clip_control',
    'VK_EXT_depth_clip_enable',
    'VK_EXT_descriptor_buffer',
    'VK_EXT_descriptor_indexing',
    'VK_EXT_dynamic_rendering_unused_attachments',
    'VK_EXT_extended_dynamic_state',
    'VK_EXT_extended_dynamic_state2',
    'VK_EXT_extended_dynamic_state3',
    'VK_EXT_external_memory_dma_buf',
    'VK_EXT_external_memory_host',
    'VK_EXT_fragment_shader_interlock',
    'VK_EXT_graphics_pipeline_library',
    'VK_EXT_host_image_copy',
    'VK_EXT_image_2d_view_of_3d',
    'VK_EXT_image_drm_format_modifier',
    'VK_EXT_image_robustness',
    'VK_EXT_index_type_uint8',
    'VK_EXT_legacy_vertex_attributes',
    'VK_EXT_line_rasterization',
    'VK_EXT_memory_budget',
    'VK_EXT_memory_priority',
    'VK_EXT_multi_draw',
    'VK_EXT_multisampled_render_to_single_sampled',
    'VK_EXT_non_seamless_cube_map',
    'VK_EXT_pageable_device_local_memory',
    'VK_EXT_pipeline_creation_cache_control',
    'VK_EXT_post_depth_coverage',
    'VK_EXT_primitive_topology_list_restart',
    'VK_EXT_primitives_generated_query',
    'VK_EXT_provoking_vertex',
    'VK_EXT_queue_family_foreign',
    'VK_EXT_rasterization_order_attachment_access',
    'VK_EXT_robustness2',
    'VK_EXT_sample_locations',
    'VK_EXT_sampler_filter_minmax',
    'VK_EXT_scalar_block_layout',
    'VK_EXT_shader_atomic_float',
    'VK_EXT_shader_demote_to_helper_invocation',
    'VK_EXT_shader_object',
    'VK_EXT_shader_stencil_export',
    'VK_EXT_shader_subgroup_ballot',
    'VK_EXT_shader_subgroup_vote',
    'VK_EXT_shader_viewport_index_layer',
    'VK_EXT_transform_feedback',
    'VK_EXT_vertex_attribute_divisor',
    'VK_EXT_vertex_input_dynamic_state',
    'VK_INTEL_shader_integer_functions2',
    'VK_KHR_16bit_storage',
    'VK_KHR_8bit_storage',
    'VK_KHR_buffer_device_address',
    'VK_KHR_create_renderpass2',
    'VK_KHR_dedicated_allocation',
    'VK_KHR_descriptor_update_template',
    'VK_KHR_draw_indirect_count',
    'VK_KHR_driver_properties',
    'VK_KHR_dynamic_rendering',
    'VK_KHR_dynamic_rendering_local_read',
    'VK_KHR_external_memory',
    'VK_KHR_external_memory_fd',
    'VK_KHR_external_memory_win32',
    'VK_KHR_external_semaphore_fd',
    'VK_KHR_external_semaphore_win32',
    'VK_KHR_format_feature_flags2',
    'VK_KHR_get_memory_requirements2',
    'VK_KHR_image_format_list',
    'VK_KHR_imageless_framebuffer',
    'VK_KHR_incremental_present',
    'VK_KHR_maintenance1',
    'VK_KHR_maintenance2',
    'VK_KHR_maintenance3',
    'VK_KHR_maintenance4',
    'VK_KHR_maintenance5',
    'VK_KHR_maintenance6',
    'VK_KHR_maintenance7',
    'VK_KHR_maintenance8',
    'VK_KHR_pipeline_executable_properties',
    'VK_KHR_pipeline_library',
    'VK_KHR_portability_subset',
    'VK_KHR_push_descriptor',
    'VK_KHR_sampler_mirror_clamp_to_edge',
    'VK_KHR_sampler_ycbcr_conversion',
    'VK_KHR_shader_atomic_int64',
    'VK_KHR_shader_clock',
    'VK_KHR_shader_draw_parameters',
    'VK_KHR_shader_float16_int8',
    'VK_KHR_shader_float_controls',
    'VK_KHR_swapchain',
    'VK_KHR_swapchain_mutable_format',
    'VK_KHR_synchronization2',
    'VK_KHR_timeline_semaphore',
    'VK_KHR_vulkan_memory_model',
    'VK_KHR_workgroup_memory_explicit_layout',
    'VK_NV_compute_shader_derivatives',
    'VK_NV_linear_color_attachment',
}

def collect_extension_commands(root, cmds_by_name):
    """返回 (aliases, extra_cmds)：扩展命令的别名表 + 需要生成的非 core 函数。"""
    alias_of = {}
    for c in root.find('commands'):
        if c.get('alias'):
            alias_of[c.get('name')] = c.get('alias')
    aliases = {}
    extra = set()
    for ext in root.find('extensions'):
        ename = ext.get('name') or ''
        # KHR 扩展（Vulkan 标准） + Zink 所需 EXT（完整覆盖 Mesa Zink / 常见应用）
        if ename in ('VK_KHR_acceleration_structure', 'VK_KHR_ray_tracing_pipeline',
                     'VK_KHR_ray_query', 'VK_KHR_ray_tracing_maintenance1'):
            continue   # raytracing：vk.xml 有重复参数名，且 MoltenVK 此版本不支持
        if not (ename.startswith('VK_KHR_') or ename in ZINK_EXTS):
            continue
        for req in ext.findall('require'):
            for c in req.findall('command'):
                n = c.get('name')
                if n is None:
                    continue
                target = n
                guard = 0
                while target in alias_of and guard < 8:
                    target = alias_of[target]
                    guard += 1
                if target != n:
                    aliases[n] = target
                    extra.add(target)
                else:
                    extra.add(n)
    return aliases, extra

def kind_of(p, structs, handles):
    if eff_stars(p) == 0:
        return 'handle' if p['base'] in handles else 'scalar'
    if p['base'] == 'void':
        return 'voidptr'
    if p['base'] in structs:
        return 'structptr'
    if p['base'] in handles:
        return 'handleptr'
    if p['base'] == 'char':
        return 'string'
    return 'scalarptr'

def eff_stars(p):
    if p['stars']:
        return p['stars']
    return 1 if p.get('array') else 0

def ctype(p):
    t = ('const ' if p['const'] else '') + p['base'] + ('*' * eff_stars(p))
    return t

def gen_guest_cmd(cmd, structs, handles, handle_type):
    name = cmd['name']; ret = cmd['ret']; params = cmd['params']
    L = []
    sig = ', '.join(f'{ctype(p)} {p["name"]}' for p in params) or 'void'
    L.append(f'{ret} {name}({sig}) {{')
    L.append('    uint8_t _buf[65536]; VflVkWriter w = { _buf, 0, sizeof(_buf), 0 };')
    for p in params:
        k = kind_of(p, structs, handles)
        if k == 'scalar':
            L.append(f'    vfl_vk_w_bytes(&w, &{p["name"]}, (uint32_t)sizeof({p["name"]}));')
        elif k == 'handle':
            L.append(f'    vfl_vk_w_u64(&w, (uint64_t){p["name"]});')
        elif k == 'handleptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                L.append(f'    uint32_t _{p["name"]}_n = (uint32_t)({le});')
                L.append(f'    uint64_t _{p["name"]}_ids[_{p["name"]}_n ? _{p["name"]}_n : 1];')
                if p['const']:
                    # 输入句柄数组：直接发应用传入的句柄值（guest 侧 ID）
                    L.append(f'    for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) '
                             f'_{p["name"]}_ids[_i] = (uint64_t)({p["name"]} ? {p["name"]}[_i] : 0);')
                else:
                    # 输出句柄数组（如 vkAllocateDescriptorSets）：分配新 ID，返回后写回
                    L.append(f'    for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) '
                             f'if (vfl_vk_handle_alloc({handle_type.get(p["base"], "VFL_VK_HANDLE_LAST")}, 0, &_{p["name"]}_ids[_i]) != 0) '
                             f'return ' + ('(VkResult)VK_ERROR_OUT_OF_HOST_MEMORY;' if ret != 'void' else '(void)0;'))
                L.append(f'    vfl_vk_w_u32(&w, _{p["name"]}_n);')
                L.append(f'    for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) vfl_vk_w_u64(&w, _{p["name"]}_ids[_i]);')
            else:
                L.append(f'    uint64_t _{p["name"]}_id = 0;')
                L.append(f'    if (vfl_vk_handle_alloc({handle_type.get(p["base"], "VFL_VK_HANDLE_LAST")}, 0, &_{p["name"]}_id) != 0) return ' + ('(VkResult)VK_ERROR_OUT_OF_HOST_MEMORY;' if ret != 'void' else '(void)0;'))
                L.append(f'    vfl_vk_w_u64(&w, _{p["name"]}_id);')
        elif k == 'structptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                if p['const']:
                    L.append(f'    {{ uint32_t _n = (uint32_t)({le}); vfl_vk_w_u32(&w, _n); '
                             f'for (uint32_t _i = 0; _i < _n; ++_i) if ({p["name"]}) vfl_vk_pack_{p["base"]}(&w, &{p["name"]}[_i]); }}')
                else:
                    L.append(f'    {{ uint32_t _n = (uint32_t)({le}); vfl_vk_w_u32(&w, _n); }}')
            else:
                if name in ('vkGetPhysicalDeviceImageFormatProperties2',
                            'vkGetPhysicalDeviceImageFormatProperties2KHR') \
                   and p['name'] == 'pImageFormatInfo':
                    # DRM format modifier tiling → OPTIMAL（MoltenVK 不认识该 tiling）
                    L.append('    VkPhysicalDeviceImageFormatInfo2 _ifmt_local;')
                    L.append('    if (pImageFormatInfo) { _ifmt_local = *pImageFormatInfo; '
                             'if (_ifmt_local.tiling == (VkImageTiling)1000158000) '
                             '_ifmt_local.tiling = VK_IMAGE_TILING_OPTIMAL; }')
                    L.append('    vfl_vk_w_u32(&w, pImageFormatInfo ? 1 : 0);')
                    L.append('    if (pImageFormatInfo) vfl_vk_pack_VkPhysicalDeviceImageFormatInfo2(&w, &_ifmt_local);')
                else:
                    L.append(f'    vfl_vk_w_u32(&w, {p["name"]} ? 1 : 0);')
                    L.append(f'    if ({p["name"]}) vfl_vk_pack_{p["base"]}(&w, {p["name"]});')
        elif k == 'string':
            L.append(f'    {{ uint32_t _n = {p["name"]} ? (uint32_t)strlen((const char*){p["name"]}) + 1 : 0; vfl_vk_w_u32(&w, _n); '
                     f'if (_n) vfl_vk_w_bytes(&w, {p["name"]}, _n); }}')
        elif k == 'scalarptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                L.append(f'    {{ uint32_t _n = (uint32_t)({le}); vfl_vk_w_u32(&w, _n); '
                         f'if (_n && {p["name"]}) vfl_vk_w_bytes(&w, {p["name"]}, _n * (uint32_t)sizeof(*{p["name"]})); }}')
            else:
                L.append(f'    {{ uint8_t _z[sizeof(*{p["name"]})] = {{0}}; vfl_vk_w_bytes(&w, '
                         f'{p["name"]} ? (const void *){p["name"]} : (const void *)_z, '
                         f'(uint32_t)sizeof(*{p["name"]})); }}')
        elif p['name'] == 'pData' and name in ('vkUpdateDescriptorSetWithTemplate',
                                                'vkCmdPushDescriptorSetWithTemplate'):
            L.append('    { uint8_t _pbuf[16384];')
            L.append('      uint32_t _pn = vfl_vk_template_serialize((uint64_t)descriptorUpdateTemplate, pData, _pbuf, (uint32_t)sizeof(_pbuf));')
            L.append('      vfl_vk_w_u32(&w, _pn);')
            L.append('      if (_pn) vfl_vk_w_bytes(&w, _pbuf, _pn); }')
        else:
            L.append('    vfl_vk_w_u32(&w, 0);')
    ext_imgfmt = name in ('vkGetPhysicalDeviceImageFormatProperties2',
                          'vkGetPhysicalDeviceImageFormatProperties2KHR')
    ext_fmtprops = name in ('vkGetPhysicalDeviceFormatProperties2',
                            'vkGetPhysicalDeviceFormatProperties2KHR')
    if ext_imgfmt:
        L.append('    void *_saved_pnext = pImageFormatProperties ? pImageFormatProperties->pNext : NULL;')
    if ext_fmtprops:
        L.append('    void *_saved_pnext = pFormatProperties ? pFormatProperties->pNext : NULL;')
    L.append('    uint8_t _res[65536]; uint32_t _rlen = sizeof(_res);')
    L.append(f'    int _st = vfl_vk_gen_call(VFL_VK_GEN_OPCODE_{name}, _buf, w.off, _res, &_rlen);')
    L.append('    if (_st != 0) return ' + ('(VkResult)_st;' if ret != 'void' else '(void)_st;'))
    L.append('    VflVkReader r = { _res, 0, _rlen };')
    L.append('    VkResult _ret; vfl_vk_r_u32(&r, (uint32_t*)&_ret);')
    out_handles = []
    for p in params:
        if p['stars'] == 0 or p['const']: continue
        if kind_of(p, structs, handles) == 'handleptr': out_handles.append(p)
    if out_handles:
        L.append('    if ((int)_ret < 0) {')
        for p in out_handles:
            if len_expr(p, params) and len_expr(p, params) != 'STR':
                L.append(f'        for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) vfl_vk_handle_release(_{p["name"]}_ids[_i]);')
            else:
                L.append(f'        vfl_vk_handle_release(_{p["name"]}_id);')
        L.append('        return ' + ('(VkResult)_ret;' if ret != 'void' else '(void)_ret;'))
        L.append('    }')
    for p in params:
        if p['stars'] == 0 or p['const']:
            continue
        k = kind_of(p, structs, handles)
        if k == 'structptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                L.append(f'    {{ uint32_t _n; vfl_vk_r_u32(&r, &_n); if ({p["name"]}) '
                         f'for (uint32_t _i = 0; _i < _n && _i < (uint32_t)({le}); ++_i) '
                         f'vfl_vk_unpack_{p["base"]}(&r, &{p["name"]}[_i]); }}')
            else:
                L.append(f'    {{ uint32_t _present; vfl_vk_r_u32(&r, &_present); if (_present && {p["name"]}) vfl_vk_unpack_{p["base"]}(&r, {p["name"]}); }}')
        elif k == 'handleptr':
            if len_expr(p, params) and len_expr(p, params) != 'STR':
                L.append(f'    for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) {p["name"]}[_i] = ({p["base"]})_{p["name"]}_ids[_i];')
            else:
                L.append(f'    *{p["name"]} = ({p["base"]})_{p["name"]}_id;')
        elif k == 'scalarptr':
            L.append(f'    if ({p["name"]}) vfl_vk_r_bytes(&r, {p["name"]}, (uint32_t)sizeof(*{p["name"]}));')
    modfill = [
        '        for (void *_pp = _chain; _pp; ) {',
        '            uint32_t _st; memcpy(&_st, _pp, 4);',
        '            if (_st == 1000158000u) {   /* VkDrmFormatModifierPropertiesListEXT */',
        '                void *_arr = NULL; memcpy(&_arr, (uint8_t *)_pp + 24, 8);',
        '                uint32_t _cnt = 0;',
        '                if (_arr) {',
        '                    uint64_t _mod = 0; uint32_t _pc = 1, _tf = 0xFFFFFFFFu;',
        '                    memcpy(_arr, &_mod, 8);',
        '                    memcpy((uint8_t *)_arr + 8, &_pc, 4);',
        '                    memcpy((uint8_t *)_arr + 12, &_tf, 4);',
        '                    _cnt = 1; }',
        '                memcpy((uint8_t *)_pp + 16, &_cnt, 4); }',
        '            memcpy(&_pp, (const uint8_t *)_pp + 8, 8); }',
    ]
    if ext_imgfmt:
        # host/MoltenVK 不支持 external memory / DRM modifier：保留调用方链并补属性
        L.append('    if (pImageFormatProperties) {')
        L.append('        pImageFormatProperties->pNext = _saved_pnext;')
        L.append('        void *_chain = pImageFormatProperties->pNext;')
        L.append('        for (void *_pp = _chain; _pp; ) {')
        L.append('            uint32_t _st; memcpy(&_st, _pp, 4);')
        L.append('            if (_st == 1000071001u) {')
        L.append('                uint32_t *_f = (uint32_t *)((uint8_t *)_pp + 16);')
        L.append('                _f[0] = 0x2 | 0x4; _f[1] = 0x1 | 0x200; _f[2] = 0x1 | 0x200; _f[3] = 0;')
        L.append('                break; }')
        L.append('            memcpy(&_pp, (const uint8_t *)_pp + 8, 8); }')
        L.extend(modfill)
        L.append('    }')
    if ext_fmtprops:
        L.append('    if (pFormatProperties) {')
        L.append('        pFormatProperties->pNext = _saved_pnext;')
        L.append('        void *_chain = pFormatProperties->pNext;')
        L.extend(modfill)
        L.append('    }')
    if name == 'vkCreateDescriptorUpdateTemplate':
        L.append('    if ((int)_ret >= 0) vfl_vk_template_record(_pDescriptorUpdateTemplate_id, pCreateInfo);')
    if name == 'vkCreateImageView':
        L.append('    if ((int)_ret >= 0) VFLVkNoteImageView(_pImageView_id, (uint64_t)pCreateInfo.image);')
    if name == 'vkCmdBeginRendering':
        L.append('    if (pRenderingInfo && pRenderingInfo->colorAttachmentCount && pRenderingInfo->pColorAttachments)'
                 ' VFLVkSetLastColorImageId(VFLVkImageViewImage((uint64_t)pRenderingInfo->pColorAttachments[0].imageView));')
    # 销毁/释放对象时回收 guest 句柄表项（否则 4096 槽很快占满，后续分配返回 0 句柄）
    if name.startswith('vkDestroy') or name in ('vkFreeMemory', 'vkFreeDescriptorSets'):
        for p in params:
            k = kind_of(p, structs, handles)
            if k == 'handle' and p['name'] not in ('instance', 'device'):
                L.append(f'    vfl_vk_handle_release((uint64_t){p["name"]});')
            elif k == 'handleptr' and p.get('const') and len_expr(p, params) not in (None, 'STR'):
                L.append(f'    for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) vfl_vk_handle_release(_{p["name"]}_ids[_i]);')
    if ret != 'void':
        L.append(f'    return ({ret})_ret;')
    else:
        L.append('    (void)_ret;')
    L.append('}')
    L.append('')
    return '\n'.join(L)

def gen_host_cmd(cmd, structs, handles):
    name = cmd['name']; ret = cmd['ret']; params = cmd['params']
    L = []
    L.append(f'static void vfl_vk_disp_{name}(VflVkReader *r, VflVkWriter *w) {{')
    for p in params:
        k = kind_of(p, structs, handles)
        if k == 'scalar':
            L.append(f'    {p["base"]} {p["name"]}; vfl_vk_r_bytes(r, &{p["name"]}, (uint32_t)sizeof({p["name"]}));')
        elif k == 'handle':
            L.append(f'    uint64_t _{p["name"]}_id; vfl_vk_r_u64(r, &_{p["name"]}_id);')
            L.append(f'    {p["base"]} {p["name"]} = ({p["base"]})VFLVkMirrorGet(_{p["name"]}_id);')
        elif k == 'handleptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                L.append(f'    uint32_t _{p["name"]}_n; vfl_vk_r_u32(r, &_{p["name"]}_n);')
                L.append(f'    uint64_t _{p["name"]}_ids[1024]; {p["base"]} _{p["name"]}_arr[1024];')
                L.append(f'    if (_{p["name"]}_n > 1024) _{p["name"]}_n = 1024;')
                L.append(f'    for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) {{ vfl_vk_r_u64(r, &_{p["name"]}_ids[_i]); _{p["name"]}_arr[_i] = ({p["base"]})VFLVkMirrorGet(_{p["name"]}_ids[_i]); }}')
            elif name.startswith('vkCreate') and not p['const'] and le is None:
                # vkCreate* 的输出 handle：尚未创建，初始化为 0，创建后写入 mirror
                L.append(f'    uint64_t _{p["name"]}_id = 0; vfl_vk_r_u64(r, &_{p["name"]}_id);')
                L.append(f'    {p["base"]} {p["name"]} = ({p["base"]})0;')
            else:
                L.append(f'    uint64_t _{p["name"]}_id = 0; vfl_vk_r_u64(r, &_{p["name"]}_id);')
                L.append(f'    {p["base"]} {p["name"]} = ({p["base"]})VFLVkMirrorGet(_{p["name"]}_id);')
        elif k == 'structptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                L.append(f'    uint32_t _{p["name"]}_n; vfl_vk_r_u32(r, &_{p["name"]}_n);')
                L.append(f'    if (_{p["name"]}_n > 4096) _{p["name"]}_n = 0;   /* 容量上限保护 */')
                L.append(f'    {p["base"]} *{p["name"]} = NULL;')
                if p['const']:
                    L.append(f'    if (_{p["name"]}_n) {{ {p["name"]} = calloc(_{p["name"]}_n, sizeof({p["base"]})); '
                             f'for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) vfl_vk_unpack_{p["base"]}(r, &{p["name"]}[_i]); }}')
                else:
                    L.append(f'    if (_{p["name"]}_n) {p["name"]} = calloc(_{p["name"]}_n, sizeof({p["base"]}));')
                    # 查询调用（数组为 NULL）时输入 count 无意义（Mesa 会传未初始化值），
                    # 按 Vulkan 语义置 0，让驱动写入真实总数。
                    ln = p.get('len')
                    if ln and re.match(r'^[A-Za-z_][A-Za-z0-9_]*$', ln):
                        L.append(f'    if (!{p["name"]} && {ln}) *{ln} = 0;')
            else:
                L.append(f'    uint32_t _{p["name"]}_present; vfl_vk_r_u32(r, &_{p["name"]}_present);')
                L.append(f'    {p["base"]} {p["name"]}; memset(&{p["name"]}, 0, sizeof({p["name"]}));')
                L.append(f'    if (_{p["name"]}_present) vfl_vk_unpack_{p["base"]}(r, &{p["name"]});')
        elif k == 'string':
            L.append(f'    uint32_t _{p["name"]}_n; vfl_vk_r_u32(r, &_{p["name"]}_n);')
            L.append(f'    char *{p["name"]} = NULL;')
            L.append(f'    if (_{p["name"]}_n) {{ {p["name"]} = malloc(_{p["name"]}_n); vfl_vk_r_bytes(r, {p["name"]}, _{p["name"]}_n); }}')
        elif k == 'scalarptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                L.append(f'    uint32_t _{p["name"]}_n; vfl_vk_r_u32(r, &_{p["name"]}_n);')
                L.append(f'    {p["base"]} *{p["name"]} = NULL;')
                L.append(f'    if (_{p["name"]}_n) {{ {p["name"]} = malloc(_{p["name"]}_n * sizeof({p["base"]})); '
                         f'vfl_vk_r_bytes(r, {p["name"]}, _{p["name"]}_n * (uint32_t)sizeof({p["base"]})); }}')
            else:
                L.append(f'    {p["base"]} _{p["name"]}_v; vfl_vk_r_bytes(r, &_{p["name"]}_v, (uint32_t)sizeof(_{p["name"]}_v));')
                L.append(f'    {p["base"]} *{p["name"]} = &_{p["name"]}_v;')
        elif p['name'] == 'pData' and name in ('vkUpdateDescriptorSetWithTemplate',
                                                'vkCmdPushDescriptorSetWithTemplate'):
            L.append(f'    uint32_t _{p["name"]}_n; vfl_vk_r_u32(r, &_{p["name"]}_n);')
            L.append(f'    uint8_t *_{p["name"]}_blob = NULL;')
            L.append(f'    if (_{p["name"]}_n && _{p["name"]}_n < 4u * 1024u * 1024u) {{ _{p["name"]}_blob = malloc(_{p["name"]}_n); vfl_vk_r_bytes(r, _{p["name"]}_blob, _{p["name"]}_n); }}')
            L.append(f'    void *{p["name"]} = VFLVkBuildDescriptorData(_descriptorUpdateTemplate_id, _{p["name"]}_blob, _{p["name"]}_n);')
        else:
            L.append('    { uint32_t _n; vfl_vk_r_u32(r, &_n); (void)_n; }')
            L.append(f'    {p["base"]} *{p["name"]} = NULL;')
    callargs = []
    for p in params:
        k = kind_of(p, structs, handles)
        if k == 'handleptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                callargs.append(f'_{p["name"]}_arr')
            else:
                callargs.append(f'&{p["name"]}')
        elif k == 'structptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                callargs.append(p['name'])
            elif p['base'] == 'VkAllocationCallbacks':
                # 调用方没传 pAllocator 时必须传 NULL（不能传全零结构体）
                callargs.append(f'(_' + p['name'] + f'_present ? &{p["name"]} : NULL)')
            else:
                callargs.append(f'&{p["name"]}')
        else:
            callargs.append(p['name'])
    ftypes = ', '.join(ctype(p) for p in params) or 'void'
    L.append(f'    void *_fn = VFLVkGenLookup("{name}");')
    # 结构体内部句柄数组（如 VkPipelineLayoutCreateInfo.pSetLayouts、
    # VkFramebufferCreateInfo.pAttachments）转换后可能为 NULL，调用前统一校验
    for p in params:
        if kind_of(p, structs, handles) != 'structptr' or not p.get('const'):
            continue
        members = structs.get(p['base'])
        if not members: continue
        for m in members:
            if m['base'] not in handles or not (m['len'] or m.get('altlen')):
                continue
            cn = ('s->' + m['len']) if m['len'] else re.sub(
                r'\b([A-Za-z_][A-Za-z0-9_]*)\b', r's->\1', m.get('altlen', ''))
            le = len_expr(p, params)
            pv = p['name']
            dot = '->' if (le and le != 'STR') else '.'
            cn = cn.replace('s->', pv + dot)
            L.append(f'    if (_fn && {pv}{dot}{m["name"]}) '
                     f'for (uint32_t _i = 0; _i < (uint32_t)({cn}); ++_i) '
                     f'if (!{pv}{dot}{m["name"]}[_i]) {{ '
                     f'if (vfl_hook_logf) vfl_hook_logf("[VFL VK] {name}: null handle in {p["base"]}.{m["name"]}[%u]", _i); '
                     f'_fn = NULL; break; }}')
    # 输入句柄镜像查找失败时跳过 MoltenVK 调用（否则 MoltenVK 直接解引用 NULL 崩溃）
    guards = []
    for p in params:
        k = kind_of(p, structs, handles)
        if k == 'handle':
            if (p['name'] in ('device', 'buffer', 'memory', 'commandBuffer', 'queue',
                              'descriptorSet', 'descriptorUpdateTemplate', 'image')
                    and not name.startswith('vkDestroy')):
                guards.append(f'    if (_fn && !_{p["name"]}_id) {{ '
                              f'if (vfl_hook_logf) vfl_hook_logf("[VFL VK] {name}: null handle ({p["name"]})"); '
                              f'_fn = NULL; }}')
            guards.append(f'    if (_fn && _{p["name"]}_id && !{p["name"]}) {{ '
                          f'if (vfl_hook_logf) vfl_hook_logf("[VFL VK] {name}: handle mirror miss ({p["name"]}=%llu)", '
                          f'(unsigned long long)_{p["name"]}_id); _fn = NULL; }}')
        elif k == 'handleptr' and p.get('const') and len_expr(p, params) not in (None, 'STR'):
            guards.append(f'    for (uint32_t _i = 0; _fn && _i < _{p["name"]}_n; ++_i) '
                          f'if (_{p["name"]}_ids[_i] && !_{p["name"]}_arr[_i]) {{ '
                          f'if (vfl_hook_logf) vfl_hook_logf("[VFL VK] {name}: handle mirror miss ({p["name"]}[%u]=%llu)", '
                          f'_i, (unsigned long long)_{p["name"]}_ids[_i]); _fn = NULL; }}')
    L.extend(guards)
    if ret != 'void':
        L.append(f'    {ret} _ret = VK_ERROR_INITIALIZATION_FAILED;')
        L.append(f'    if (_fn) _ret = (({ret}(*)({ftypes}))_fn)({", ".join(callargs)}); else VFLVkLogMissing("{name}");')
    else:
        L.append('    VkResult _ret = VK_SUCCESS;')
        L.append(f'    if (_fn) ((void(*)({ftypes}))_fn)({", ".join(callargs)}); else VFLVkLogMissing("{name}");')
    if ret == 'VkResult':
        L.append(f'    if ((int)_ret < 0) VFLVkLogError("{name}", (int)_ret);')

    # 特殊钩子：GetPhysicalDeviceProperties2 后补 guest virtio-gpu 的 DRM 信息
    if name == 'vkGetDeviceQueue2':
        # MoltenVK 的 vkGetDeviceQueue2 在 iOS 上崩溃，转成已验证的 vkGetDeviceQueue(1.0)
        s2 = '\n'.join(L)
        s2 = s2.replace(
            'VFLVkGenLookup("vkGetDeviceQueue2")',
            'VFLVkGenLookup("vkGetDeviceQueue")')
        s2 = s2.replace(
            '((void(*)(VkDevice, const VkDeviceQueueInfo2*, VkQueue*))_fn)(device, &pQueueInfo, &pQueue)',
            '((void(*)(VkDevice, uint32_t, uint32_t, VkQueue*))_fn)(device, pQueueInfo.queueFamilyIndex, pQueueInfo.queueIndex, &pQueue)')
        s2 = s2.replace('VkQueue pQueue = (VkQueue)VFLVkMirrorGet(_pQueue_id);',
                        'VkQueue pQueue = (VkQueue)0;')
        L = s2.split('\n')
        L.append('    VFLVkMirrorPut(_pQueue_id, (uint64_t)pQueue);')
    if name == 'vkGetSemaphoreFdKHR':
        # MoltenVK 无 VK_KHR_external_semaphore_fd：用已写入字节的 pipe 模拟已 signal 的 sync_file
        L = [l for l in L if not l.startswith('    void *_fn = VFLVkGenLookup') and
             'VFLVkLogMissing("vkGetSemaphoreFdKHR")' not in l and
             l != '    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;']
        idx = next(i for i, l in enumerate(L) if 'if ((int)_ret < 0) VFLVkLogError' in l)
        L[idx:idx] = [
            '    VkResult _ret = VK_ERROR_OUT_OF_HOST_MEMORY;',
            '    int _fds[2];',
            '    if (pipe(_fds) == 0) {',
            '        char _b = 1; (void)!write(_fds[1], &_b, 1); close(_fds[1]);',
            '        *pFd = _fds[0]; _ret = VK_SUCCESS;',
            '    } else *pFd = -1;',
        ]
    if name == 'vkImportSemaphoreFdKHR':
        L = [l for l in L if not l.startswith('    void *_fn = VFLVkGenLookup') and
             'VFLVkLogMissing("vkImportSemaphoreFdKHR")' not in l and
             l != '    VkResult _ret = VK_ERROR_INITIALIZATION_FAILED;']
        idx = next(i for i, l in enumerate(L) if 'if ((int)_ret < 0) VFLVkLogError' in l)
        L[idx:idx] = [
            '    VkResult _ret = VK_SUCCESS;',
            '    if (pImportSemaphoreFdInfo.fd >= 0)',
            '        close(pImportSemaphoreFdInfo.fd);',
            '    /* 模拟导入的 sync_file 视为已 signal：记录该信号量，提交时跳过等待 */',
            '    VFLVkNoteEmulatedImportSemaphore((uint64_t)pImportSemaphoreFdInfo.semaphore);',
        ]
    if name == 'vkCreateGraphicsPipelines':
        diag = []
        diag.append('    if (vfl_hook_logf) {')
        diag.append('        for (uint32_t _i = 0; _i < _pCreateInfos_n; ++_i) {')
        diag.append('            const VkGraphicsPipelineCreateInfo *_ci = &pCreateInfos[_i];')
        diag.append('            vfl_hook_logf("[VFL VK] gp[%u] stages=%u pStages=%p pVI=%p pIA=%p pVS=%p pRS=%p pMS=%p pDS=%p pCB=%p pDyn=%p layout=%p rp=%p pNext=%p",')
        diag.append('                _i, _ci->stageCount, (void *)_ci->pStages, (void *)_ci->pVertexInputState,')
        diag.append('                (void *)_ci->pInputAssemblyState, (void *)_ci->pViewportState, (void *)_ci->pRasterizationState,')
        diag.append('                (void *)_ci->pMultisampleState, (void *)_ci->pDepthStencilState, (void *)_ci->pColorBlendState,')
        diag.append('                (void *)_ci->pDynamicState, (void *)_ci->layout, (void *)_ci->renderPass, _ci->pNext);')
        diag.append('            for (const void *_pp = _ci->pNext; _pp; ) {')
        diag.append('                uint32_t _st; memcpy(&_st, _pp, 4);')
        diag.append('                vfl_hook_logf("[VFL VK] gp[%u] pNext sType=%u", _i, _st);')
        diag.append('                if (_st == 1000044002u) {')
        diag.append('                    const VkPipelineRenderingCreateInfo *_pr = (const VkPipelineRenderingCreateInfo *)_pp;')
        diag.append('                    vfl_hook_logf("[VFL VK] gp[%u] renderInfo colorCount=%u pFormats=%p depth=%u stencil=%u",')
        diag.append('                        _i, _pr->colorAttachmentCount, (void *)_pr->pColorAttachmentFormats,')
        diag.append('                        (unsigned)_pr->depthAttachmentFormat, (unsigned)_pr->stencilAttachmentFormat);')
        diag.append('                    for (uint32_t _k = 0; _pr->pColorAttachmentFormats && _k < _pr->colorAttachmentCount; ++_k)')
        diag.append('                        vfl_hook_logf("[VFL VK] gp[%u] fmt[%u]=%u", _i, _k, (unsigned)_pr->pColorAttachmentFormats[_k]);')
        diag.append('                }')
        diag.append('            if (_ci->pColorBlendState)')
        diag.append('                vfl_hook_logf("[VFL VK] gp[%u] cb logic=%u attCount=%u pAttach=%p",')
        diag.append('                    _i, (unsigned)_ci->pColorBlendState->logicOpEnable, _ci->pColorBlendState->attachmentCount,')
        diag.append('                    (void *)_ci->pColorBlendState->pAttachments);')
        diag.append('                memcpy(&_pp, (const uint8_t *)_pp + 8, 8); }')
        diag.append('            for (uint32_t _j = 0; _ci->pStages && _j < _ci->stageCount; ++_j)')
        diag.append('                vfl_hook_logf("[VFL VK] gp[%u] stage[%u] mod=%p pName=%p spec=%p",')
        diag.append('                    _i, _j, (void *)_ci->pStages[_j].module, (void *)_ci->pStages[_j].pName,')
        diag.append('                    (void *)_ci->pStages[_j].pSpecializationInfo);')
        diag.append('        }')
        diag.append('        vfl_hook_logf("[VFL VK] gp read off=%u len=%u", r->off, r->len);')
        diag.append('    }')
        # MoltenVK 在 iOS<17 的 Metal 上不支持 VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE：
        # 去掉该动态状态，让管线用 VkPipelineVertexInputStateCreateInfo 里的静态 stride
        # （zink 已按顶点元素填充 src_stride）。
        diag.append('    for (uint32_t _pi = 0; _pi < _pCreateInfos_n; ++_pi) {')
        diag.append('        VkPipelineDynamicStateCreateInfo *_ds = (VkPipelineDynamicStateCreateInfo *)pCreateInfos[_pi].pDynamicState;')
        diag.append('        if (!_ds || !_ds->pDynamicStates) continue;')
        diag.append('        uint32_t _w = 0;')
        diag.append('        for (uint32_t _k = 0; _k < _ds->dynamicStateCount; ++_k) {')
        diag.append('            if ((uint32_t)_ds->pDynamicStates[_k] == 1000267005u) continue;')
        diag.append('            ((VkDynamicState *)_ds->pDynamicStates)[_w++] = _ds->pDynamicStates[_k];')
        diag.append('        }')
        diag.append('        if (_w != _ds->dynamicStateCount && vfl_hook_logf)')
        diag.append('            vfl_hook_logf("[VFL VK] gp[%u] strip VERTEX_INPUT_BINDING_STRIDE (%u -> %u)", _pi, _ds->dynamicStateCount, _w);')
        diag.append('        _ds->dynamicStateCount = _w;')
        diag.append('    }')
        # 必须在 MoltenVK 调用前打印：否则崩溃时看不到日志
        idx = next(i for i, l in enumerate(L) if 'void *_fn = VFLVkGenLookup' in l)
        L[idx:idx] = diag
    if name == 'vkCreateDescriptorUpdateTemplate':
        L.append('    if ((int)_ret >= 0) VFLVkRecordDescriptorTemplate(_pDescriptorUpdateTemplate_id, &pCreateInfo);')
    if name == 'vkCreateImageView':
        L.append('    if ((int)_ret >= 0) VFLVkNoteImageView(_pImageView_id, (uint64_t)pCreateInfo.image);')
    if name == 'vkCmdBeginRendering':
        L.append('    if (pRenderingInfo && pRenderingInfo->colorAttachmentCount && pRenderingInfo->pColorAttachments)'
                 ' VFLVkSetLastColorImageId(VFLVkImageViewImage((uint64_t)pRenderingInfo->pColorAttachments[0].imageView));')
    # 销毁/释放对象时回收镜像表项（否则多客户端长时间运行后表满，新句柄映射失败）
    if name.startswith('vkDestroy') or name in ('vkFreeMemory', 'vkFreeDescriptorSets'):
        for p in params:
            if kind_of(p, structs, handles) == 'handle' and p['name'] != 'device' and not p['const']:
                L.append(f'    if ((int)_ret >= 0) VFLVkMirrorDel(_{p["name"]}_id);')
        if name == 'vkDestroySemaphore':
            L.append('    VFLVkForgetEmulatedSemaphore((uint64_t)semaphore);')
        if name == 'vkDestroyDescriptorUpdateTemplate':
            L.append('    VFLVkForgetDescriptorTemplate((uint64_t)descriptorUpdateTemplate);')
    if name in ('vkUpdateDescriptorSetWithTemplate', 'vkCmdPushDescriptorSetWithTemplate'):
        for _i, _l in enumerate(L):
            if 'void *_fn = VFLVkGenLookup' in _l:
                L[_i] = _l + '\n    if (!pData) { if (vfl_hook_logf) vfl_hook_logf("[VFL VK] %s: pData build failed (tmpl=%llu n=%u)", "' + name + '", (unsigned long long)_descriptorUpdateTemplate_id, _pData_n); _fn = NULL; }'
                break
        L.append('    free(pData); if (_pData_blob) free(_pData_blob);')
    if name == 'vkGetPhysicalDeviceProperties2':
        # MoltenVK 可能改写 pNext 链，先保存再恢复后打补丁
        s2 = '\n'.join(L)
        s2 = s2.replace(
            '    VkResult _ret = VK_SUCCESS;',
            '    VkResult _ret = VK_SUCCESS;\n    void *_saved_pnext = pProperties.pNext;')
        L = s2.split('\n')
        L.append('    pProperties.pNext = _saved_pnext;')
        L.append('    VFLVkPatchDrmProps(pProperties.pNext);')
    for p in params:
        if name.startswith('vkCreate') and kind_of(p, structs, handles) == 'handleptr' \
           and not p['const'] and len_expr(p, params) is None:
            L.append(f'    if ((int)_ret >= 0) VFLVkMirrorPut(_{p["name"]}_id, (uint64_t){p["name"]});')
        # 输出 handle 数组（如 vkAllocateDescriptorSets 的 pDescriptorSets）：
        # 调用成功后把每个 guest id 映射到新创建的 host handle
        if kind_of(p, structs, handles) == 'handleptr' and not p['const'] \
           and len_expr(p, params) not in (None, 'STR'):
            L.append(f'    if ((int)_ret >= 0) for (uint32_t _i = 0; _i < _{p["name"]}_n; ++_i) '
                     f'VFLVkMirrorPut(_{p["name"]}_ids[_i], (uint64_t)_{p["name"]}_arr[_i]);')
    L.append('    vfl_vk_w_u32(w, (uint32_t)_ret);')
    for p in params:
        if p['stars'] == 0 or p['const']:
            continue
        k = kind_of(p, structs, handles)
        if k == 'structptr':
            le = len_expr(p, params)
            if le and le != 'STR':
                # 数组输出：主机可能把 *count 更新得比调用方传入的容量大（如
                # vkGetPhysicalDeviceQueueFamilyProperties 的 count 查询调用），
                # 只能回传实际分配的元素个数，否则会越界读 NULL。
                L.append(f'    {{ uint32_t _n = (uint32_t)({le}); if (_n > _{p["name"]}_n) _n = _{p["name"]}_n; vfl_vk_w_u32(w, _n); '
                         f'for (uint32_t _i = 0; _i < _n; ++_i) vfl_vk_pack_{p["base"]}(w, &{p["name"]}[_i]); }}')
            else:
                L.append(f'    vfl_vk_w_u32(w, 1); vfl_vk_pack_{p["base"]}(w, &{p["name"]});')
        elif k == 'handleptr':
            L.append(f'    vfl_vk_w_u32(w, 0);')
        elif k == 'scalarptr':
            L.append(f'    if ({p["name"]}) vfl_vk_w_bytes(w, {p["name"]}, (uint32_t)sizeof(*{p["name"]}));')
    L.append('}')
    L.append('')
    return '\n'.join(L)

# ---------------- 主流程 ----------------

def main():
    tree = ET.parse(sys.argv[1]); root = tree.getroot()
    outdir = sys.argv[2]
    os.makedirs(outdir, exist_ok=True)
    core = core_cmds(root)
    all_cmds = parse_cmds(root)
    cmds_by_name = {c['name']: c for c in all_cmds}
    aliases, extra = collect_extension_commands(root, cmds_by_name)
    cmds = [c for c in all_cmds if c['name'] in core or c['name'] in extra]
    structs, unions, handles = collect(root)
    # 只保留从 core 命令可达的结构体
    reach = set()
    work = []
    for c in cmds:
        for p in c['params']:
            if p['base'] in structs:
                work.append(p['base'])
    while work:
        sn = work.pop()
        if sn in reach:
            continue
        reach.add(sn)
        for m in structs.get(sn, []):
            if m['base'] in structs and m['base'] not in reach:
                work.append(m['base'])
    structs = {k: v for k, v in structs.items() if k in reach}
    # pNext 链里的结构体（VkPhysicalDeviceVulkan12Features 等）不在参数可达集里，
    # 把 vulkan_core.h 里定义的结构体也加入 codec / pNext 表。
    header_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..',
                               'guest', 'vfl', 'rpc', 'vulkan_core.h')
    if os.path.exists(header_path):
        ht = open(header_path, errors='ignore').read()
        all_structs, _, _ = collect(root)
        added = 0
        for sn, members in all_structs.items():
            if sn in structs or sn not in ht:
                continue
            ok = True
            for m in members:
                b = m['base']
                if b in all_structs and b not in ht:
                    ok = False
                    break
            if ok:
                structs[sn] = members
                added += 1
        print(f'pNext table: +{added} header-defined structs')
    # 只保留 vulkan_core.h 里定义的结构体（排除 Android/Wayland/Vi 等平台头里的类型）
    header_path0 = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..',
                                'guest', 'vfl', 'rpc', 'vulkan_core.h')
    ht0 = open(header_path0, errors='ignore').read() if os.path.exists(header_path0) else ''
    structs = {k: v for k, v in structs.items() if k in ht0}
    # 排除参数/返回类型引用了未知类型的命令
    enums = set()
    for ty in root.find('types'):
        if ty.get('category') == 'enum':
            nm = ty.get('name')
            if nm:
                enums.add(nm)
            else:
                ne = ty.find('name')
                if ne is not None and ne.text:
                    enums.add(ne.text)
    # vk.xml 里所有类型名（含 bitmask/typedef，如 VkMemoryMapFlags）
    all_types = set()
    for ty in root.find('types'):
        nm = ty.get('name')
        if not nm:
            ne = ty.find('name')
            nm = ne.text if ne is not None and ne.text else None
        if nm:
            all_types.add(nm)
    known = set(structs) | set(handles) | enums | all_types | {
        'void', 'char', 'uint8_t', 'uint16_t', 'uint32_t', 'uint64_t', 'int32_t', 'int64_t',
        'size_t', 'float', 'double', 'int', 'unsigned', 'long', 'VkBool32', 'VkResult',
        'VkDeviceSize', 'VkSampleCountFlags', 'VkFlags', 'VkStructureType', 'PFN_vkVoidFunction',
        'VkClearColorValue', 'VkClearDepthStencilValue', 'VkClearValue',
    }
    ht_ok = open(header_path0, errors='ignore').read() if os.path.exists(header_path0) else ''
    basic = {'void', 'char', 'uint8_t', 'uint16_t', 'uint32_t', 'uint64_t', 'int32_t',
             'int64_t', 'size_t', 'float', 'double', 'int', 'unsigned', 'long',
             'VkBool32', 'VkResult', 'VkDeviceSize', 'VkSampleCountFlags', 'VkFlags',
             'VkStructureType', 'PFN_vkVoidFunction', 'VkClearColorValue',
             'VkClearDepthStencilValue', 'VkClearValue'}
    def cmd_ok(c):
        for p in c['params']:
            b = p['base']
            if not b:
                continue
            if b in basic:
                continue
            if b not in known:
                return False
            if b not in ht_ok:   # 平台头（Android/Wayland/X11）里的类型
                return False
        return True
    cmds = [c for c in cmds if cmd_ok(c)]
    # 排除 libvulkan_vfl.c 里已经手写实现的函数（避免重复符号）
    hand = set()
    hw_path = os.path.join(os.path.dirname(__file__), '..', '..',
                           'guest', 'vfl', 'rpc', 'libvulkan_vfl.c')
    if os.path.exists(hw_path):
        hw_text = open(hw_path).read()
        for m in re.finditer(r'\bVKAPI\s+(vk[A-Za-z0-9_]+)\s*\(', hw_text):
            hand.add(m.group(1))
        # 非 VKAPI 风格的入口（vkGetInstanceProcAddr / vkGetDeviceProcAddr / icd 入口）
        for m in re.finditer(r'(?m)^[A-Za-z_][A-Za-z0-9_ \*]*\b(vk[A-Za-z0-9_]+)\s*\(', hw_text):
            hand.add(m.group(1))
    before = len(cmds)
    cmds = [c for c in cmds if c['name'] not in hand]
    print(f'core commands: {before} -> {len(cmds)} (hand-written excluded: {before - len(cmds)}), '
          f'reachable structs: {len(structs)}, handles: {len(handles)}')

    # opcode 头
    # 句柄类型 enum（100+ 避免与手写 VFL_VK_HANDLE_* 冲突）
    hf = open(os.path.join(outdir, 'vk_gen_handles.h'), 'w')
    hf.write('/* Auto-generated Vulkan handle types - DO NOT EDIT */\n#ifndef VK_GEN_HANDLES_H\n#define VK_GEN_HANDLES_H\n')
    hf.write('typedef enum VFLVkHandleTypeGen {\n')
    handle_type = {}
    for i, hn in enumerate(sorted(handles)):
        hf.write(f'    VFL_VK_HT_{hn} = {100 + i},\n')
        handle_type[hn] = f'VFL_VK_HT_{hn}'
    hf.write('} VFLVkHandleTypeGen;\n#endif\n')
    hf.close()

    ah = open(os.path.join(outdir, 'vk_gen_aliases.h'), 'w')
    ah.write('/* Auto-generated Vulkan extension aliases - DO NOT EDIT */\n#ifndef VK_GEN_ALIASES_H\n#define VK_GEN_ALIASES_H\n')
    ah.write('typedef struct { const char *alias; const char *target; } VFLVkAlias;\n')
    ah.write('static const VFLVkAlias g_vk_aliases[] = {\n')
    for a, t in sorted(aliases.items()):
        ah.write(f'    {{ "{a}", "{t}" }},\n')
    ah.write('};\n')
    ah.write('static const uint32_t g_vk_alias_count = sizeof(g_vk_aliases) / sizeof(g_vk_aliases[0]);\n#endif\n')
    ah.close()
    print(f'aliases: {len(aliases)}, extra extension cmds: {len(extra)}')

    hdr = open(os.path.join(outdir, 'vk_gen_opcodes.h'), 'w')
    hdr.write('/* Auto-generated Vulkan opcodes - DO NOT EDIT */\n#ifndef VK_GEN_OPCODES_H\n#define VK_GEN_OPCODES_H\n')
    hdr.write('#define VFL_VK_GEN_OP_BASE (VFL_OP_VK_BASE + 0x1000)\n')
    for i, c in enumerate(cmds):
        hdr.write(f'#define VFL_VK_GEN_OPCODE_{c["name"]} (VFL_VK_GEN_OP_BASE + {i})\n')
    hdr.write('#endif\n')
    hdr.close()

    # codec
    cf = open(os.path.join(outdir, 'vk_gen_codec.c'), 'w')
    cf.write('/* Auto-generated Vulkan struct codec - DO NOT EDIT */\n')
    cf.write('#include "vk_marshal.h"\n#include "vulkan_core.h"\n\n')
    cf.write('/* pNext 链 */\n')
    cf.write('static uint64_t VFLVkCodecHandle(uint64_t id);\n')
    cf.write('static void vfl_vk_pack_pnext(VflVkWriter *w, const void *pnext);\n')
    cf.write('static void *vfl_vk_unpack_pnext(VflVkReader *r, void *orig);\n')
    for _sn in structs:
        cf.write(f'static void vfl_vk_pack_{_sn}(VflVkWriter *w, const {_sn} *s);\n')
        cf.write(f'static void vfl_vk_unpack_{_sn}(VflVkReader *r, {_sn} *s);\n')
    cf.write('\n')
    # pNext 表：有 sType 的结构体
    sv = stype_values(root)
    table = []
    for sname, members in structs.items():
        st = None
        for m in members:
            if m['name'] == 'sType':
                st = sv.get(m.get('values') or '')
        if st is None:
            continue
        table.append((st, sname))
    for sname, members in structs.items():
        cf.write(gen_struct_codec(sname, members, structs, handles))
    cf.write('typedef struct { uint32_t sType; uint32_t size; void (*pack)(VflVkWriter*, const void*); void (*unpack)(VflVkReader*, void*); } VflVkStructInfo;\n')
    cf.write('static const VflVkStructInfo g_vk_structs[] = {\n')
    for st, sname in table:
        cf.write(f'    {{ 0x{st:x}u, (uint32_t)sizeof({sname}), (void(*)(VflVkWriter*,const void*))vfl_vk_pack_{sname}, (void(*)(VflVkReader*,void*))vfl_vk_unpack_{sname} }},\n')
    cf.write('};\n')
    cf.write('static const VflVkStructInfo *vfl_vk_struct_find(uint32_t st) {\n')
    cf.write('    for (uint32_t i = 0; i < sizeof(g_vk_structs)/sizeof(g_vk_structs[0]); ++i)\n')
    cf.write('        if (g_vk_structs[i].sType == st) return &g_vk_structs[i];\n')
    cf.write('    return NULL;\n}\n')
    # 外部内存结构（dma-buf/fd）：guest 侧模拟，不下发给 MoltenVK
    cf.write('static int vfl_vk_pnext_skip(uint32_t st) {\n')
    cf.write('    switch (st) {\n')
    cf.write('    case 1000071000u: case 1000071002u: case 1000071003u:\n')
    cf.write('    case 1000072000u: case 1000072001u: case 1000072002u:\n')
    cf.write('    case 1000074000u: case 1000074001u:\n')
    cf.write('    case 1000158000u: case 1000158002u: case 1000158003u:\n')
    cf.write('    case 1000158004u: case 1000158005u:\n')
    cf.write('        return 1;\n')
    cf.write('    default: return 0;\n')
    cf.write('    }\n}\n')
    cf.write('static uint32_t vfl_vk_pnext_count(const void *pnext) {\n')
    cf.write('    uint32_t n = 0; const uint8_t *cur = (const uint8_t *)pnext;\n')
    cf.write('    while (cur && n < 32) {\n')
    cf.write('        uint32_t st; memcpy(&st, cur, 4);\n')
    cf.write('        const VflVkStructInfo *info = vfl_vk_struct_find(st);\n')
    cf.write('        if (!info) break;\n')
    cf.write('        if (vfl_vk_pnext_skip(st)) { memcpy(&cur, cur + 8, 8); continue; }\n')
    cf.write('        ++n; memcpy(&cur, cur + 8, 8);\n')
    cf.write('    }\n    return n;\n}\n')
    cf.write('static void vfl_vk_pack_pnext(VflVkWriter *w, const void *pnext) {\n')
    # 防止递归：外层循环已经逐个节点序列化，节点内部再 pack 自己的 pNext 会指数爆炸
    cf.write('    static __thread int _pnext_depth = 0;\n')
    cf.write('    if (_pnext_depth > 0) { vfl_vk_w_u32(w, 0); return; }\n')
    cf.write('    _pnext_depth++;\n')
    cf.write('    uint32_t n = vfl_vk_pnext_count(pnext); vfl_vk_w_u32(w, n);\n')
    cf.write('    const uint8_t *cur = (const uint8_t *)pnext;\n')
    cf.write('    for (uint32_t i = 0; i < n; ++i) {\n')
    cf.write('        uint32_t st; memcpy(&st, cur, 4);\n')
    cf.write('        const VflVkStructInfo *info = vfl_vk_struct_find(st);\n')
    cf.write('        if (vfl_vk_pnext_skip(st)) { memcpy(&cur, cur + 8, 8); continue; }\n')
    cf.write('        vfl_vk_w_u32(w, st); info->pack(w, cur);\n')
    cf.write('        memcpy(&cur, cur + 8, 8);\n')
    cf.write('    }\n    _pnext_depth--;\n}\n')
    cf.write('static void *vfl_vk_unpack_pnext(VflVkReader *r, void *orig) {\n')
    cf.write('    static __thread int _pnext_depth = 0;\n')
    cf.write('    uint32_t n; vfl_vk_r_u32(r, &n);\n')
    cf.write('    if (_pnext_depth > 0) return NULL;\n')
    cf.write('    if (n > 32) n = 32;\n')
    cf.write('    _pnext_depth++;\n')
    cf.write('    void *head = NULL, **tail = &head;\n')
    cf.write('    uint8_t *cur_orig = (uint8_t *)orig;\n')
    # 快照调用方原链：unpack 会改写节点的 pNext（置 NULL/重链），
    # 后续节点按 sType 查找必须用快照，否则找不到原节点。
    cf.write('    uint32_t _orig_st[32]; void *_orig_ptr[32]; int _orig_n = 0;\n')
    cf.write('    { uint8_t *p = cur_orig; while (p && _orig_n < 32) { uint32_t ost; memcpy(&ost, p, 4); _orig_st[_orig_n] = ost; _orig_ptr[_orig_n] = p; _orig_n++; memcpy(&p, p + 8, 8); } }\n')
    cf.write('    for (uint32_t i = 0; i < n; ++i) {\n')
    cf.write('        uint32_t st; vfl_vk_r_u32(r, &st);\n')
    cf.write('        const VflVkStructInfo *info = vfl_vk_struct_find(st);\n')
    cf.write('        if (!info) break;\n')
    cf.write('        /* 写回调用方提供的链节点（按 sType 在整条原链里找，避免顺序错位），无则分配 */\n')
    cf.write('        void *s = NULL;\n')
    cf.write('        for (int _k = 0; _k < _orig_n; ++_k)\n')
    cf.write('            if (_orig_st[_k] == st) { s = _orig_ptr[_k]; break; }\n')
    cf.write('        if (!s) s = calloc(1, info->size);\n')
    cf.write('        info->unpack(r, s);\n')
    cf.write('        *tail = s; tail = (void **)((uint8_t *)s + 8);\n')
    cf.write('        (void)cur_orig;\n')
    cf.write('    }\n    _pnext_depth--;\n    return head;\n}\n')
    cf.close()

    # guest stubs
    gs = open(os.path.join(outdir, 'vk_gen_stubs.c'), 'w')
    gs.write('/* Auto-generated Vulkan guest stubs - DO NOT EDIT */\n')
    gs.write('#include <stdio.h>\n')
    gs.write('#include "vk_marshal.h"\n#include "vulkan_core.h"\n#include "vfl_rpc_protocol.h"\n#include "vfl_vk_rpc_client.h"\n#include "vk_handle_map.h"\n#include "vk_gen_opcodes.h"\n#include "vk_gen_handles.h"\n')
    gs.write('int vfl_vk_gen_call(uint32_t opcode, const void *params, uint32_t plen, void *result, uint32_t *rlen) {\n')
    gs.write('    return vfl_vk_rpc_call(opcode, params, plen, result, rlen);\n}\n')
    gs.write('/* guest 侧 codec 的 handle 字段原样保留（ID 已在 guest 侧）；host 侧转换为真实 handle */\n')
    gs.write('static uint64_t VFLVkCodecHandle(uint64_t id) { return id; }\n\n')
    gs.write('#include "vk_gen_codec.c"\n\n')
    gs.write('/* ---- descriptor update template: pData 深拷贝转发 ---- */\n')
    gs.write('typedef struct { uint32_t type, count, offset, stride; } VflGuestDescEntry;\n')
    gs.write('typedef struct { uint64_t id; uint32_t count; VflGuestDescEntry e[16]; } VflGuestDescTmpl;\n')
    gs.write('static VflGuestDescTmpl g_vfl_desc_tmpl[64];\n')
    gs.write('static uint32_t g_vfl_desc_tmpl_n;\n')
    gs.write('static uint32_t vfl_guest_desc_elem_size(uint32_t t) {\n')
    gs.write('    switch (t) {\n')
    gs.write('    case VK_DESCRIPTOR_TYPE_SAMPLER: case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:\n')
    gs.write('    case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE: case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:\n')
    gs.write('    case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT: return 16;\n')
    gs.write('    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:\n')
    gs.write('    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC: return 24;\n')
    gs.write('    case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER: return 8;\n')
    gs.write('    case VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK: return 1;\n')
    gs.write('    case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR: case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_NV: return 8;\n')
    gs.write('    default: return 0;\n    }\n}\n')
    gs.write('void vfl_vk_template_record(uint64_t id, const VkDescriptorUpdateTemplateCreateInfo *ci) {\n')
    gs.write('    if (!ci || !ci->pDescriptorUpdateEntries || g_vfl_desc_tmpl_n >= 256) return;\n')
    gs.write('    VflGuestDescTmpl *t = &g_vfl_desc_tmpl[g_vfl_desc_tmpl_n];\n')
    gs.write('    t->id = id; t->count = ci->descriptorUpdateEntryCount;\n')
    gs.write('    if (t->count > 16) t->count = 16;\n')
    gs.write('    for (uint32_t i = 0; i < t->count; ++i) {\n')
    gs.write('        t->e[i].type = (uint32_t)ci->pDescriptorUpdateEntries[i].descriptorType;\n')
    gs.write('        t->e[i].count = ci->pDescriptorUpdateEntries[i].descriptorCount;\n')
    gs.write('        t->e[i].offset = ci->pDescriptorUpdateEntries[i].offset;\n')
    gs.write('        t->e[i].stride = ci->pDescriptorUpdateEntries[i].stride;\n')
    gs.write('    }\n    g_vfl_desc_tmpl_n++;\n}\n')
    gs.write('uint32_t vfl_vk_template_serialize(uint64_t id, const void *pData, uint8_t *out, uint32_t cap) {\n')
    gs.write('    VflGuestDescTmpl *t = NULL;\n')
    gs.write('    for (uint32_t i = 0; i < g_vfl_desc_tmpl_n; ++i)\n')
    gs.write('        if (g_vfl_desc_tmpl[i].id == id) { t = &g_vfl_desc_tmpl[i]; break; }\n')
    gs.write('    if (!t || !pData || !out || cap < 4) return 0;\n')
    gs.write('    uint32_t off = 0; memcpy(out + off, &t->count, 4); off += 4;\n')
    gs.write('    for (uint32_t i = 0; i < t->count; ++i) {\n')
    gs.write('        uint32_t esz = vfl_guest_desc_elem_size(t->e[i].type), n = t->e[i].count;\n')
    gs.write('        if (off + 4 > cap) return 0; memcpy(out + off, &n, 4); off += 4;\n')
    gs.write('        uint32_t bytes = esz ? n * esz : 0;\n')
    gs.write('        if (!bytes) continue;\n')
    gs.write('        if (off + bytes > cap) return 0;\n')
    gs.write('        uint32_t step = t->e[i].stride ? t->e[i].stride : esz;\n')
    gs.write('        const uint8_t *src0 = (const uint8_t *)pData + t->e[i].offset;\n')
    gs.write('        if (step == esz) memcpy(out + off, src0, bytes);\n')
    gs.write('        else for (uint32_t k = 0; k < n; ++k) memcpy(out + off + k * esz, src0 + k * step, esz);\n')
    gs.write('        off += bytes;\n')
    gs.write('    }\n    return off;\n}\n\n')
    gs.write('/* 把 pNext 链序列化进缓冲区（vkCreateDevice 等需要转发特性链） */\n')
    gs.write('uint32_t VFLVkPackPnextToBuf(uint8_t *buf, uint32_t cap, const void *pnext) {\n')
    gs.write('    VflVkWriter w = { buf, 0, cap, 0 };\n')
    gs.write('    vfl_vk_pack_pnext(&w, pnext);\n')
    gs.write('    return w.err ? 0 : w.off;\n')
    gs.write('}\n\n')
    for c in cmds:
        gs.write(gen_guest_cmd(c, structs, handles, handle_type))
    gs.write('typedef struct { const char *name; void *fn; } VFLVkGenEntry;\n')
    gs.write('const VFLVkGenEntry g_vk_gen_entries[] = {\n')
    for c in cmds:
        gs.write(f'    {{ "{c["name"]}", (void *){c["name"]} }},\n')
    gs.write('};\n')
    gs.write('const uint32_t g_vk_gen_entry_count = sizeof(g_vk_gen_entries) / sizeof(g_vk_gen_entries[0]);\n')
    gs.close()
    eh = open(os.path.join(outdir, 'vk_gen_entries.h'), 'w')
    eh.write('/* Auto-generated Vulkan guest entry table - DO NOT EDIT */\n#ifndef VK_GEN_ENTRIES_H\n#define VK_GEN_ENTRIES_H\n')
    eh.write('#include <stdint.h>\n')
    eh.write('typedef struct { const char *name; void *fn; } VFLVkGenEntry;\n')
    eh.write('extern const VFLVkGenEntry g_vk_gen_entries[];\n')
    eh.write('extern const uint32_t g_vk_gen_entry_count;\n#endif\n')
    eh.close()

    # host dispatch
    hd = open(os.path.join(outdir, 'vk_gen_dispatch.c'), 'w')
    hd.write('/* Auto-generated Vulkan host dispatch - DO NOT EDIT */\n')
    hd.write('#include <unistd.h>\n')
    hd.write('#include "vk_marshal.h"\n#include "vulkan_core.h"\n#include "vfl_rpc_protocol.h"\n#include "vk_gen_opcodes.h"\n#include "vk_gen_handles.h"\n')
    hd.write('#include "vk_gen_codec.c"\n')
    hd.write('extern void (*vfl_hook_logf)(const char *fmt, ...);\n\n')
    hd.write('uint64_t VFLVkMirrorGet(uint64_t id);\n')
    hd.write('void *VFLVkGenLookup(const char *name);\n')
    hd.write('void VFLVkLogMissing(const char *name);\n')
    hd.write('void VFLVkLogError(const char *name, int result);\n')
    hd.write('void VFLVkPatchDrmProps(void *pNext);\n')
    hd.write('void VFLVkMirrorPut(uint64_t id, uint64_t host);\n')
    hd.write('void VFLVkMirrorDel(uint64_t id);\n')
    hd.write('void VFLVkNoteEmulatedImportSemaphore(uint64_t hostSemaphore);\n')
    hd.write('void VFLVkForgetEmulatedSemaphore(uint64_t hostSemaphore);\n')
    hd.write('void VFLVkForgetDescriptorTemplate(uint64_t id);\n')
    hd.write('VkDevice VFLVkHostDevice(void);\n')
    hd.write('VkPhysicalDevice VFLVkHostPhysical(void);\n')
    hd.write('static uint64_t VFLVkCodecHandle(uint64_t id) {\n')
    hd.write('    uint64_t h = VFLVkMirrorGet(id);\n')
    hd.write('    if (id && !h && vfl_hook_logf) vfl_hook_logf("[VFL VK] codec handle miss id=%llu", (unsigned long long)id);\n')
    hd.write('    return h;\n}\n\n')
    hd.write('/* 反序列化 guest 传来的 pNext 链（返回堆上结构体链） */\n')
    hd.write('void *VFLVkUnpackPnextFromBuf(const uint8_t *buf, uint32_t len) {\n')
    hd.write('    VflVkReader r = { buf, 0, len };\n')
    hd.write('    return vfl_vk_unpack_pnext(&r, NULL);\n')
    hd.write('}\n\n')
    hd.write('#include "desc_dummy.h"\n\n')
    for c in cmds:
        hd.write(gen_host_cmd(c, structs, handles))
    hd.write('typedef void (*VFLVkGenDispFn)(VflVkReader *, VflVkWriter *);\n')
    hd.write('const VFLVkGenDispFn g_vk_gen_dispatch[] = {\n')
    for c in cmds:
        hd.write(f'    vfl_vk_disp_{c["name"]},\n')
    hd.write('};\n')
    hd.write('const uint32_t g_vk_gen_dispatch_count = sizeof(g_vk_gen_dispatch) / sizeof(g_vk_gen_dispatch[0]);\n')
    hd.close()
    dh = open(os.path.join(outdir, 'VFLVKGenDispatch.h'), 'w')
    dh.write('/* Auto-generated Vulkan host dispatch table - DO NOT EDIT */\n#ifndef VFL_VKGEN_DISPATCH_H\n#define VFL_VKGEN_DISPATCH_H\n')
    dh.write('#include "vk_marshal.h"\n')
    dh.write('typedef void (*VFLVkGenDispFn)(VflVkReader *, VflVkWriter *);\n')
    dh.write('extern const VFLVkGenDispFn g_vk_gen_dispatch[];\n')
    dh.write('extern const uint32_t g_vk_gen_dispatch_count;\n#endif\n')
    dh.close()
    print('generated')

if __name__ == '__main__':
    main()
