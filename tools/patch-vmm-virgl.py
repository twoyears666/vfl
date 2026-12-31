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

# 3D 渲染器 vtable（地址点 0x1b9358）的 slot 10..15 指向 0x1000c5c10.. 的 brk 桩；
# 把它们改指向 0x1000c5c08 的 trampoline：
#   adrp x16, #0x1001000   ; 目标页 = 0x1000c5000 + 0x1001000 = 0x1001c6000（__DATA 空隙）
#   ldr  x16, [x16]        ; 取 dylib 在运行时写进去的 dispatcher 指针
#   br   x16
VTABLE = 0x1B9358
TRAMP_OFF = 0xC5C08
TRAMP = bytes.fromhex("100800b0100240f900021fd6")   # adrp x16,#0x101000 (0x1000c5000+0x101000=0x1001c6000)
VTABLE_SLOTS = [6] + list(range(10, 18))
DATA_SLOT_OFF = 0x1C6000   # __DATA 里未用的空隙，运行时写 dispatcher 指针


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    path = sys.argv[1]
    data = bytearray(open(path, "rb").read())
    if data[OFFSET:OFFSET + 8] != OLD:
        raise SystemExit("unexpected bytes at 0x%x: %s" % (OFFSET, data[OFFSET:OFFSET + 8].hex()))
    data[OFFSET:OFFSET + 8] = NEW
    brk = bytes.fromhex("200020d4")   # brk #0x1
    if data[TRAMP_OFF:TRAMP_OFF + 12] != brk * 3:
        raise SystemExit("trampoline 区域不是 brk 桩：%s" % data[TRAMP_OFF:TRAMP_OFF + 12].hex())
    data[TRAMP_OFF:TRAMP_OFF + 12] = TRAMP
    for slot in VTABLE_SLOTS:
        off = VTABLE + 8 * slot
        v = int.from_bytes(data[off:off + 8], "little")
        data[off:off + 8] = ((v & 0xFFFFFFFF00000000) | (TRAMP_OFF & 0xFFFFFFFF)).to_bytes(8, "little")
    open(path, "wb").write(data)
    print("patched supportsVirgl -> 1, trampoline @0x%x, vtable slots 10..15 -> 0x%x" % (TRAMP_OFF, TRAMP_OFF))


if __name__ == "__main__":
    main()
