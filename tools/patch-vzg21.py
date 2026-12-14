#!/usr/bin/env python3
"""Patch VZG21.fd 的 DxeCore，让它在坏 GUID 指针上不再崩溃。

崩溃链：Guest EFI 程序调用 HandleProtocol(Protocol=EFI_INVALID_PARAMETER)，
DxeCore 的 CompareGuid -> ReadUnaligned32 直接解引用 0x8000000000000002 崩溃。

Patch：ReadUnaligned32 @RVA 0xFC8C 入口跳到 code cave；
cave 里检查 x0 bit63，置位（EFI 错误码）则返回 0，否则执行原 ldrb 再跳回。
"""
import lzma, struct, sys

from lib.vfl_firmware import LZMA_GUID, decompress_inner_fv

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
    inner = bytearray(decompress_inner_fv(d, lzma_start, lzma_end))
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

    def branch(src, dst):
        # ARM64 B: imm26 是以指令为单位的**有符号**偏移。
        return 0x14000000 | (((dst - src) // 4) & 0x03FFFFFF)

    def tbz(reg, bit, src, dst):
        # TBZ Rt,#imm5,label: imm14=(target-PC)/4，bit5=Rt
        imm = ((dst - src) // 4) & 0x3FFF
        return 0x37000000 | ((bit & 0x1F) << 19) | (imm << 5) | (reg & 0x1F)

    # v2 教训：patch ReadUnaligned32（全局函数）会让固件内部所有 GUID 读取
    # 都受影响，导致 shim 的 InstallMultipleProtocolInterfaces 失败。
    # 正确做法：只 patch CompareGuid 入口。CompareGuid @0x10058 只接收
    # x0/x1 两个 GUID 指针，返回 w0（1=相等，0=不等）。
    # 坏指针（bit63=EFI 错误码）直接返回 0；合法指针完全走原函数。
    compare = 0x10058
    pe[compare:compare+4] = encode_inst(branch(compare, cave))

    # cave 代码：
    #   0x1400: tbz x0,#63,0x140C     (a 合法 -> 检查 b)
    #   0x1404: mov w0,#0             (a 是 EFI 错误码 -> false)
    #   0x1408: ret
    #   0x140C: tbz x1,#63,0x1418     (b 合法 -> 原函数)
    #   0x1410: mov w0,#0             (b 是 EFI 错误码 -> false)
    #   0x1414: ret
    #   0x1418: stp x29,x30,[sp,#-0x10]!  (原 0x10058)
    #   0x141C: b   0x1005C           (回到原函数剩余部分)
    code = (encode_inst(tbz(0, 63, 0x1400, 0x140C))
             + encode_inst(0x52800000)
             + encode_inst(0xD65F03C0)
             + encode_inst(tbz(1, 63, 0x140C, 0x1418))
             + encode_inst(0x52800000)
             + encode_inst(0xD65F03C0)
             + encode_inst(0xA9BC5FF8)
             + encode_inst(branch(0x141C, 0x1005C)))
    pe[cave:cave+len(code)] = code
    # 原 ReadUnaligned32（0xFC8C）保持不动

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
