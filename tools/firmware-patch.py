#!/usr/bin/env python3
"""分析 VZG21.fd，定位 DxeCore 的 CompareGuid 调用点。

FV 结构：外层 FV @0x1000，内含 LZMA 压缩的 GUID-defined section，
解压后是内层 FV，里面有 DxeCore PE。

崩溃：FAR=0x8000000000000002 (EFI_INVALID_PARAMETER)，
Faulting Instruction=08 00 40 39 (ldrb w8,[x0])，
位于 DxeCore PE 偏移 0xFC98 的 ReadUnaligned32 helper。
"""
import lzma, struct, sys

LZMA_GUID = bytes.fromhex('98584eee143959429d6edc7bd79403cf')

def guid_str(b):
    a, c, e = struct.unpack_from('<IHH', b, 0)
    return f'{a:08X}-{c:04X}-{e:04X}-{b[8:10].hex().upper()}-{b[10:16].hex().upper()}'

def ffs_walk(d, base, end):
    off = base
    while off + 24 <= end:
        size = int.from_bytes(d[off+20:off+23], 'little')
        if size < 24 or off + size > end:
            break
        yield off, size, d[off:off+16], d[off+18]
        off = (off + size + 7) & ~7

def main(path):
    d = open(path, 'rb').read()
    fv = 0x1000
    hdrlen = struct.unpack_from('<H', d, fv+48)[0]
    fvlen = struct.unpack_from('<Q', d, fv+32)[0]
    print(f'outer FV @0x{fv:x} len=0x{fvlen:x} hdrlen={hdrlen}')

    # 找 LZMA GUID-defined section
    for off, size, guid, typ in ffs_walk(d, fv+hdrlen, fv+fvlen):
        if guid == LZMA_GUID:
            print(f'LZMA section @0x{off:x} size=0x{size:x}')
            # section header: 24 bytes + DataOffset at +20 (2 bytes)
            data_off = struct.unpack_from('<H', d, off+20)[0]
            raw = d[off+data_off:off+size]
            inner = lzma.decompress(raw, format=lzma.FORMAT_ALONE)
            print(f'decompressed 0x{len(inner):x} bytes')
            open('/tmp/vzg21-inner.bin','wb').write(inner)
            # 内层 FV 在偏移 0x10
            inner_fv = 0x10
            ilen = struct.unpack_from('<Q', inner, inner_fv+32)[0]
            ihdr = struct.unpack_from('<H', inner, inner_fv+48)[0]
            print(f'inner FV @0x{inner_fv:x} len=0x{ilen:x} hdr={ihdr}')
            for foff, fsz, fguid, ftyp in ffs_walk(inner, inner_fv+ihdr, inner_fv+ilen):
                if ftyp == 0x05:  # DXE_CORE
                    print(f'DXE_CORE @0x{foff:x} size=0x{fsz:x} guid={guid_str(fguid)}')
                    # 找 PE32+ section (type 0x10)
                    p = foff+24
                    while p < foff+fsz:
                        slen = struct.unpack_from('<H', inner, p)[0]
                        styp = inner[p+2]
                        if slen < 4: break
                        if styp == 0x10:
                            pe = inner[p+4:p+slen]
                            open('/tmp/dsecore.pe','wb').write(pe)
                            print(f'  PE section @0x{p:x} size=0x{slen:x} -> /tmp/dsecore.pe')
                            # 检查 faulting byte
                            if len(pe) > 0xFC9C:
                                print(f'  bytes@0xFC98: {pe[0xFC98:0xFC9C].hex()} (expect 08 00 40 39)')
                            return
                        p = (p + slen + 3) & ~3
    print('LZMA section not found')

if __name__ == '__main__':
    main(sys.argv[1])
