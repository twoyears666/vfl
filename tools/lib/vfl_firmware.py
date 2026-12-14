#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 twoyears666
"""VZG21.fd 固件解析的公共逻辑。

两个入口共用这里的定义：
  - tools/firmware-patch.py ：分析固件，打印 FV / LZMA section / DXE_CORE PE 的位置；
  - tools/patch-vzg21.py    ：对 DxeCore 打补丁。

本模块只负责解析与提取（FV 头、LZMA section、内层 FV 解压、DXE_CORE PE 定位），
不含任何补丁指令编码 —— 那部分仍留在 patch-vzg21.py 里，避免改动已修好的编码。
"""
import lzma
import struct

LZMA_GUID = bytes.fromhex('98584eee143959429d6edc7bd79403cf')


def guid_str(b):
    a, c, e = struct.unpack_from('<IHH', b, 0)
    return f'{a:08X}-{c:04X}-{e:04X}-{b[8:10].hex().upper()}-{b[10:16].hex().upper()}'


def read_fv_header(data, base):
    """读取 FV 头，返回 (fvlen, hdrlen)。"""
    hdrlen = struct.unpack_from('<H', data, base + 48)[0]
    fvlen = struct.unpack_from('<Q', data, base + 32)[0]
    return fvlen, hdrlen


def ffs_walk(data, base, end):
    """顺序遍历 [base, end) 内的 FFS，yield (off, size, guid, type)。"""
    off = base
    while off + 24 <= end:
        size = int.from_bytes(data[off + 20:off + 23], 'little')
        if size < 24 or off + size > end:
            break
        yield off, size, data[off:off + 16], data[off + 18]
        off = (off + size + 7) & ~7


def find_lzma_section(data, base, end):
    """迭代 [base, end) 内的 LZMA GUID-defined section。

    yield 的元素与 ffs_walk 一致：(off, size, guid, type)。
    """
    for off, size, guid, typ in ffs_walk(data, base, end):
        if guid == LZMA_GUID:
            yield off, size, guid, typ


def decompress_inner_fv(data, start, end):
    """解压 [start, end) 的 LZMA-alone 流，返回内层 FV 的 bytes。"""
    return lzma.decompress(bytes(data[start:end]), format=lzma.FORMAT_ALONE)


def find_dxecore_pe(data, base, end):
    """在内层 FV 的 [base, end) 里找 DXE_CORE 的 PE32+ section。

    找到返回 (pe, foff, fsz, fguid, poff, slen)；找不到返回 None。
    """
    for foff, fsz, fguid, ftyp in ffs_walk(data, base, end):
        if ftyp != 0x05:  # DXE_CORE
            continue
        p = foff + 24
        while p < foff + fsz:
            slen = struct.unpack_from('<H', data, p)[0]
            styp = data[p + 2]
            if slen < 4:
                break
            if styp == 0x10:  # PE32+
                return data[p + 4:p + slen], foff, fsz, fguid, p, slen
            p = (p + slen + 3) & ~3
    return None
