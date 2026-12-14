#!/usr/bin/env python3
"""Patch VZG21.fd 的 DxeCore，让它在坏 GUID 指针上不再崩溃。

崩溃链：Guest EFI 程序调用 HandleProtocol(Protocol=EFI_INVALID_PARAMETER)，
DxeCore 的 CompareGuid -> ReadUnaligned32 直接解引用 0x8000000000000002 崩溃。

Patch：ReadUnaligned32 @RVA 0xFC8C 入口跳到 code cave；
cave 里检查 x0 bit63，置位（EFI 错误码）则返回 0，否则执行原 ldrb 再跳回。
"""
import lzma, struct, sys

LZMA_GUID = bytes.fromhex('98584eee143959429d6edc7bd79403cf')

def encode_inst(word):
    return struct.pack('<I', word)

def main(src, dst):
    d = bytearray(open(src, 'rb').read())

    # 1) 定位外层 LZMA FFS
    fv = 0x1000
    ffs = 0x38018
    ffs_size = 0x47fd6
    sec = ffs + 24          # 0x38030
    if d[sec+4:sec+20] != LZMA_GUID:
        raise SystemExit('LZMA GUID mismatch')
    data_off = struct.unpack_from('<H', d, sec+20)[0]
    lzma_start = sec + data_off
    lzma_end = ffs + ffs_size

    # 2) 解压内层 FV
    inner = bytearray(lzma.decompress(bytes(d[lzma_start:lzma_end]),
                                      format=lzma.FORMAT_ALONE))
    if len(inner) != 0x1a2010:
        raise SystemExit(f'unexpected inner size {len(inner):#x}')

    # 3) DxeCore PE 在内层 0x74，大小 0x1d000
    pe_off = 0x74
    pe = bytearray(inner[pe_off:pe_off+0x1d000])
    if pe[:2] != b'MZ':
        raise SystemExit('not PE')

    # 4) 验证故障指令
    if pe[0xFC98:0xFC9C] != bytes.fromhex('08004039'):
        raise SystemExit(f'faulting byte mismatch: {pe[0xFC98:0xFC9C].hex()}')

    # 5) patch: 0xFC98 = b cave (0x1400)
    cave = 0x1400
    off = cave - (0xFC98 + 4)
    branch = 0x14000000 | (off & 0x03FFFFFF)   # b <imm26>
    pe[0xFC98:0xFC9C] = encode_inst(branch)

    # cave 代码:
    #   tbnz x0,#63,bad   -> b.hi for bit63 test; 用 tbz 更简单:
    #   tbz  x0,#63,ok    (bit63=0 -> ok)
    #   mov  w8,#0
    #   b    back
    # ok:
    #   ldrb w8,[x0]
    # back:
    #   b    0xFC9C
    tbz    = 0x36000020 | ((63 & 0x1f) << 19) | (0x10 << 5)  # tbz x0,#63,+4(到ok)
    movw8  = 0x52800008
    bback  = 0x14000000 | (((0xFC9C - (cave+12)) & 0x03FFFFFF))
    ldrb   = 0x39400008
    bback2 = 0x14000000 | (((0xFC9C - (cave+16)) & 0x03FFFFFF))
    code  = encode_inst(tbz) + encode_inst(movw8) + encode_inst(bback) + encode_inst(ldrb) + encode_inst(bback2)
    pe[cave:cave+len(code)] = code

    # 6) 写回 PE 到内层 FV
    inner[pe_off:pe_off+len(pe)] = pe

    # 7) 重新 LZMA 压缩（保持 dict_size=16MB, lc=3,lp=0,pb=2）
    filters = [{'id': lzma.FILTER_LZMA1, 'dict_size': 1 << 24,
                'lc': 3, 'lp': 0, 'pb': 2, 'preset': 6}]
    packed = bytearray(lzma.compress(bytes(inner), format=lzma.FORMAT_ALONE, filters=filters))
    # Python 写的是「未知解压大小」(ffffffffffffffff)；原固件用「已知大小」。
    # 保持和原版一致的 13 字节 LZMA-alone 头，避免 EFI DXE 拒绝解码。
    packed[5:13] = struct.pack('<Q', len(inner))
    max_len = lzma_end - lzma_start
    if len(packed) > max_len:
        raise SystemExit(f'compressed {len(packed)} > available {max_len}')
    d[lzma_start:lzma_end] = b'\x00' * max_len
    d[lzma_start:lzma_start+len(packed)] = packed

    # 8) 修复 LZMA-alone 头里的 uncompressed size（压缩后自动带）
    open(dst, 'wb').write(bytes(d))
    print(f'patched -> {dst}, compressed {len(packed)}/{max_len} bytes')

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
