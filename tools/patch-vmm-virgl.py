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
VTABLE_SLOTS = list(range(10, 18))
DATA_SLOT_OFF = 0x1C6000   # __DATA 里未用的空隙，运行时写 dispatcher 指针

# 诊断：VZ 在 GET_CAPSET 收尾处 free 我们返回的 caps 指针会 abort（malloc_vreport）。
# 先把这次 free NOP 掉，看后面的流程能不能走通。
FREE_NOP_SITES = [0x1651A8]

# 3D 路径里的 blraa 调用点（file offset）→ 改成 bl 0xc5c08（trampoline）
BL_SITES = [
    (0x1640D8, 0x97FD86CC),   # TRANSFER_TO_HOST_3D → slot 19
    (0x1641D4, 0x97FD868D),   # TRANSFER_FROM_HOST_3D → slot 20
    (0x1642A8, 0x97FD8658),   # SUBMIT_3D → slot 17
    (0x1652EC, 0x97FD8247),   # RESOURCE_ATTACH_BACKING → slot 5（true attach_backing）
    (0x1629CC, 0x97FD8C8F),   # RESOURCE_UNREF → slot 9
    (0x163ECC, 0x97FD874F),   # RESOURCE_CREATE_3D → slot 6（建 virglrenderer 资源）
]


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    path = sys.argv[1]
    data = bytearray(open(path, "rb").read())
    if data[OFFSET:OFFSET + 8] != OLD and data[OFFSET:OFFSET + 8] != NEW:
        raise SystemExit("unexpected bytes at 0x%x: %s" % (OFFSET, data[OFFSET:OFFSET + 8].hex()))
    data[OFFSET:OFFSET + 8] = NEW
    brk = bytes.fromhex("200020d4")   # brk #0x1
    if data[TRAMP_OFF:TRAMP_OFF + 12] != brk * 3 and data[TRAMP_OFF:TRAMP_OFF + 12] != TRAMP:
        raise SystemExit("trampoline 区域不是 brk 桩：%s" % data[TRAMP_OFF:TRAMP_OFF + 12].hex())
    data[TRAMP_OFF:TRAMP_OFF + 12] = TRAMP
    for slot in VTABLE_SLOTS:
        off = VTABLE + 8 * slot
        v = int.from_bytes(data[off:off + 8], "little")
        data[off:off + 8] = ((v & 0xFFFFFFFF00000000) | (TRAMP_OFF & 0xFFFFFFFF)).to_bytes(8, "little")
    # 3D 命令处理里的 blraa 直接改成 bl trampoline（只影响 3D 路径；
    # 2D 的 slot 6/19/20 仍走 VZ 自带的软件 renderer）。
    # 探针 trampoline @0xc5c14: adrp x16, #0x101000; ldr x16, [x16, #8]; br x16
    TRAMP2_OFF = 0xC5C14
    TRAMP2 = bytes.fromhex("100800b0100640f900021fd6")
    if data[TRAMP2_OFF:TRAMP2_OFF + 12] not in (bytes.fromhex("200020d4") * 3, TRAMP2):
        raise SystemExit("trampoline2 区域不是 brk 桩")
    data[TRAMP2_OFF:TRAMP2_OFF + 12] = TRAMP2
    # 0x1614b8（sub w16, w8, #256）→ bl trampoline2 探针（w8 已是 cmd->type）
    cur_b8 = data[0x1614B8:0x1614BC].hex()
    imm_b8_enc = ((TRAMP2_OFF - 0x1614B8) >> 2) & 0x3FFFFFF
    exp_bl = (0x94000000 | imm_b8_enc).to_bytes(4, "little").hex()
    if cur_b8 not in ("10010451", exp_bl):
        raise SystemExit("0x1614b8 字节不对: " + cur_b8)
    imm_b8 = ((TRAMP2_OFF - 0x1614B8) >> 2) & 0x3FFFFFF
    data[0x1614B8:0x1614BC] = (0x94000000 | imm_b8).to_bytes(4, "little")
    # 0x109 处理块入口 0x161a5c（ldr x8,[x24]）→ 同一个探针 trampoline2
    if data[0x161A5C:0x161A60] != bytes.fromhex("080340f9") and data[0x161A5C:0x161A60] != bytes.fromhex("6e90fd97"):
        raise SystemExit("0x161a5c 字节不对: " + data[0x161A5C:0x161A60].hex())
    data[0x161A5C:0x161A60] = bytes.fromhex("6e90fd97")
    for off, enc in BL_SITES:
        expect = "11093fd7"
        cur = data[off:off + 4].hex()
        if cur != expect and cur != enc.to_bytes(4, "little").hex():
            raise SystemExit("call site 0x%x 字节不对: %s" % (off, cur))
        data[off:off + 4] = enc.to_bytes(4, "little")
    for off in FREE_NOP_SITES:
        data[off:off + 4] = bytes.fromhex("1f2003d5")   # nop
    open(path, "wb").write(data)
    print("patched supportsVirgl -> 1, trampoline @0x%x, vtable slots 10..17, 3D bl sites, free nops" % TRAMP_OFF)


if __name__ == "__main__":
    main()
