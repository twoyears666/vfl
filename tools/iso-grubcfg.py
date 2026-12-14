#!/usr/bin/env python3
"""重写 ISO 里的 GRUB 配置，让 EFI 启动能自动引导内核并把日志送到串口。

背景：Debian arm64 netinst 的 EFI 启动链是
    固件 → shim → GRUB → 内核（EFI stub）→ installer
GRUB 菜单默认 `timeout=-1` 无限等待，且 menuentry 的内核参数是 `--- quiet`，
没有 console=，所以内核日志不会出现在串口上。这个工具把
/BOOT/GRUB/GRUB.CFG 换成一份干净配置：设置超时、默认项、并给内核加
console=ttyAMA0,115200 与 console=hvc0（VZ 两种串口都试）。

用法：
    python3 tools/iso-grubcfg.py <源.iso> <目标.iso> [--timeout 5]

只改 ISO9660 上 /BOOT/GRUB/GRUB.CFG 的内容与目录项长度，其它扇区原样复制。

实测结论（VZG21 固件 + Debian 13.7 arm64 netinst）：

- 有效：内核能启动，串口能看到完整内核日志（`Linux version ...`、
  `efi: ACPI 2.0=...`、`ACPI: ... APPLE Apple Vz`）。
- 无效：initrd 传不到内核。VZ 的 EFI 固件只提供 ACPI、没有 device tree，
  而 arm64 的 GRUB 通过 DT 的 /chosen/linux,initrd-start 传 initramfs。
  内核用 ACPI 启动、忽略 DT，于是没有 initramfs，也就没有 virtio 块设备驱动，
  最终 `VFS: Unable to mount root fs`。

所以这个工具能让 EFI 走到内核，但要真正进安装器仍需 initrd 能传过去
（例如内核内置 initramfs，或固件提供 device tree）。kernel-direct 模式
（VZLinuxBootLoader）由 VZ 自己传 kernel+initrd，不受此限制。
"""

import struct
import sys

SECTOR = 2048


def read_iso_directory(data, extent, size):
    """遍历 ISO9660 目录，产出 (name, extent, size, is_dir)。"""
    offset = extent * SECTOR
    end = offset + size
    while offset < end:
        length = data[offset]
        if length == 0:
            # 记录不跨扇区，跳到下一个扇区边界
            offset = (offset // SECTOR + 1) * SECTOR
            continue
        record = data[offset:offset + length]
        name_length = record[32]
        raw_name = record[33:33 + name_length]
        name = raw_name.decode("latin1", "replace")
        entry_extent = struct.unpack_from("<I", record, 2)[0]
        entry_size = struct.unpack_from("<I", record, 10)[0]
        is_dir = bool(record[25] & 0x02)
        # 跳过 "." 与 ".."
        if name_length > 1 or raw_name not in (b"\x00", b"\x01"):
            yield name, entry_extent, entry_size, is_dir, offset
        offset += length


def find_grub_cfg(data):
    """在 ISO9660 里定位 /BOOT/GRUB/GRUB.CFG，返回 (内容偏移, 目录项偏移, 大小)。"""
    pvd = data[16 * SECTOR:17 * SECTOR]
    if pvd[1:6] != b"CD001":
        raise SystemExit("不是 ISO9660 镜像")
    root_extent = struct.unpack_from("<I", pvd, 156 + 2)[0]
    root_size = struct.unpack_from("<I", pvd, 156 + 10)[0]

    target_dir = None
    for name, extent, size, is_dir, _ in read_iso_directory(data, root_extent, root_size):
        if is_dir and name.upper().startswith("BOOT"):
            for sub, sub_extent, sub_size, sub_dir, _ in read_iso_directory(data, extent, size):
                if sub_dir and sub.upper().startswith("GRUB"):
                    target_dir = (sub_extent, sub_size)
                    break
        if target_dir:
            break
    if target_dir is None:
        raise SystemExit("ISO 里没有 /BOOT/GRUB 目录")

    for name, extent, size, is_dir, record_offset in read_iso_directory(data, *target_dir):
        upper = name.upper()
        if not is_dir and upper.startswith("GRUB.CFG"):
            return extent * SECTOR, record_offset, size
    raise SystemExit("ISO 里没有 /BOOT/GRUB/GRUB.CFG")


def build_config(timeout):
    """生成干净的 GRUB 配置：超时自动启动 + 双串口 console。"""
    return (
        "set timeout=%d\n"
        "set default=0\n"
        "insmod gzio\n"
        "\n"
        "menuentry 'Install' {\n"
        "    echo 'GRUB: loading kernel'\n"
        "    linux    /install.a64/vmlinuz console=ttyAMA0,115200 console=hvc0 ---\n"
        "    echo 'GRUB: kernel ok, loading initrd'\n"
        "    initrd   /install.a64/initrd.gz\n"
        "    echo 'GRUB: initrd ok'\n"
        "}\n" % timeout
    ).encode("ascii")


def main(argv):
    if len(argv) < 2:
        raise SystemExit(__doc__)
    source, destination = argv[0], argv[1]
    timeout = 5
    if "--timeout" in argv:
        timeout = int(argv[argv.index("--timeout") + 1])

    with open(source, "rb") as handle:
        data = bytearray(handle.read())

    content_offset, record_offset, old_size = find_grub_cfg(data)
    config = build_config(timeout)

    # 目录项里记录的文件大小：ISO9660 用 32 位小端 + 大端各存一份。
    old_sectors = (old_size + SECTOR - 1) // SECTOR
    new_sectors = (len(config) + SECTOR - 1) // SECTOR
    if new_sectors > old_sectors:
        raise SystemExit(
            "新配置 %d 字节放不进原来的 %d 个扇区" % (len(config), old_sectors))

    # 清空原有扇区再写入，避免残留旧内容干扰 GRUB 解析。
    region_end = content_offset + old_sectors * SECTOR
    data[content_offset:region_end] = b"\x00" * (old_sectors * SECTOR)
    data[content_offset:content_offset + len(config)] = config

    struct.pack_into("<I", data, record_offset + 10, len(config))
    struct.pack_into(">I", data, record_offset + 14, len(config))

    with open(destination, "wb") as handle:
        handle.write(data)

    print("源文件: %s" % source)
    print("输出:   %s" % destination)
    print("GRUB 配置 %d → %d 字节（占用 %d 个扇区）"
          % (old_size, len(config), old_sectors))
    print("内核参数: console=ttyAMA0,115200 console=hvc0")
    print("超时: %d 秒" % timeout)


if __name__ == "__main__":
    main(sys.argv[1:])
