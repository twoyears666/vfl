#!/usr/bin/env python3
"""分析 ISO9660 的 El Torito 启动目录，找到实际加载的 EFI 启动文件。"""
import struct, sys

SEC = 2048
path = sys.argv[1]
with open(path, 'rb') as f:
    data = f.read()

# PVD @16
pvd = data[16*SEC:17*SEC]
if pvd[1:6] != b'CD001':
    raise SystemExit('not ISO9660')

# Boot Record Volume Descriptor 通常在 sector 17
brvd = data[17*SEC:18*SEC]
print('sector17 type', brvd[0], 'id', brvd[1:6], 'system', brvd[7:38].rstrip(b'\0'))
if brvd[0] == 0 and brvd[1:6] == b'CD001':
    catalog_lba = struct.unpack_from('<I', brvd, 0x47)[0]
    print('boot catalog LBA', catalog_lba)
    cat = data[catalog_lba*SEC:catalog_lba*SEC+SEC]
    print('catalog first 64:', cat[:64].hex(' '))
    # Validation entry 32 bytes, then Initial/Default entry 32 bytes
    init = cat[32:64]
    platform = init[0]
    vendor = init[1:5]
    checksum = struct.unpack_from('<H', init, 28)[0]
    boot_media = init[1] if platform == 0 else None
    print('platform', platform, 'vendor', vendor, 'checksum', hex(checksum))
    if platform == 0xEF:  # EFI
        # EFI 用 section 格式
        print('EFI platform!')
    # 对 EFI 平台，初始条目可能是 section header
    # section type 0xEF: 通常 catalog 里是 boot entry
    print('init entry raw', init.hex(' '))

# 找所有 EFI 目录项（通过扫描 ISO9660 目录）
# 先找 PVD root extent
root_rec = pvd[156:190]
extent = struct.unpack_from('<I', root_rec, 2)[0]
size = struct.unpack_from('<I', root_rec, 10)[0]
print('root extent', extent, 'size', size)
