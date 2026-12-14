#!/usr/bin/env python3
"""分析 VZG21.fd，定位 DxeCore 的 CompareGuid 调用点。

FV 结构：外层 FV @0x1000，内含 LZMA 压缩的 GUID-defined section，
解压后是内层 FV，里面有 DxeCore PE。

崩溃：FAR=0x8000000000000002 (EFI_INVALID_PARAMETER)，
Faulting Instruction=08 00 40 39 (ldrb w8,[x0])，
位于 DxeCore PE 偏移 0xFC98 的 ReadUnaligned32 helper。
"""
import lzma, struct, sys

from lib.vfl_firmware import (
    decompress_inner_fv,
    find_dxecore_pe,
    find_lzma_section,
    guid_str,
    read_fv_header,
)

def main(path):
    d = open(path, 'rb').read()
    fv = 0x1000
    fvlen, hdrlen = read_fv_header(d, fv)
    print(f'outer FV @0x{fv:x} len=0x{fvlen:x} hdrlen={hdrlen}')

    # 找 LZMA GUID-defined section
    for off, size, guid, typ in find_lzma_section(d, fv+hdrlen, fv+fvlen):
        print(f'LZMA section @0x{off:x} size=0x{size:x}')
        # section header: 24 bytes + DataOffset at +20 (2 bytes)
        data_off = struct.unpack_from('<H', d, off+20)[0]
        inner = decompress_inner_fv(d, off+data_off, off+size)
        print(f'decompressed 0x{len(inner):x} bytes')
        open('/tmp/vzg21-inner.bin','wb').write(inner)
        # 内层 FV 在偏移 0x10
        inner_fv = 0x10
        ilen, ihdr = read_fv_header(inner, inner_fv)
        print(f'inner FV @0x{inner_fv:x} len=0x{ilen:x} hdr={ihdr}')
        found = find_dxecore_pe(inner, inner_fv+ihdr, inner_fv+ilen)
        if found is not None:
            pe, foff, fsz, fguid, p, slen = found
            print(f'DXE_CORE @0x{foff:x} size=0x{fsz:x} guid={guid_str(fguid)}')
            open('/tmp/dsecore.pe','wb').write(pe)
            print(f'  PE section @0x{p:x} size=0x{slen:x} -> /tmp/dsecore.pe')
            # 检查 faulting byte
            if len(pe) > 0xFC9C:
                print(f'  bytes@0xFC98: {pe[0xFC98:0xFC9C].hex()} (expect 08 00 40 39)')
            return
    print('LZMA section not found')

if __name__ == '__main__':
    main(sys.argv[1])
