#!/usr/bin/env python3
"""给 VZ 的 VMM 二进制打补丁：让 SoftwareVirtioGpuRenderer::supportsVirgl() 返回 1。

VZ 的 virtio-gpu 3D 命令处理是完整的，只被 VIRTIO_GPU_F_VIRGL 特性位门控；
特性位由 renderer->supportsVirgl()（vtable slot 4）决定，VZ 自带实现返回 0。
这里把该函数（file offset 0xc6934: mov w0,#0; ret）改成 mov w0,#1; ret。
补丁后必须重新签名（CI 里用 tools/ldid -S<ents>）。
"""
import sys

OFFSET = 0xC6934
OLD = bytes.fromhex("00008052c0035fd6")   # mov w0,#0 ; ret
NEW = bytes.fromhex("20008052c0035fd6")   # mov w0,#1 ; ret


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    path = sys.argv[1]
    data = bytearray(open(path, "rb").read())
    if data[OFFSET:OFFSET + 8] != OLD:
        raise SystemExit("unexpected bytes at 0x%x: %s" % (OFFSET, data[OFFSET:OFFSET + 8].hex()))
    data[OFFSET:OFFSET + 8] = NEW
    open(path, "wb").write(data)
    print("patched supportsVirgl -> 1")


if __name__ == "__main__":
    main()
