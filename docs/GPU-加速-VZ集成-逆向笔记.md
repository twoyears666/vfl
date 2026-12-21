# VZ virtio-gpu 3D 集成 — 逆向笔记

分析对象：VFL.app 内的 `VirtualMachine.xpc/Contents/MacOS/com.apple.Virtualization.VirtualMachine`
（VMM 进程，1.85MB，stripped，arm64e，chained fixups 格式 `DYLD_CHAINED_PTR_ARM64E_USERLAND24`）

## Mach-O 布局

| 段 | vmaddr | fileoff |
|---|---|---|
| __TEXT | 0x100000000 | 0 |
| __DATA_CONST | 0x1001b0000 | 0x1b0000 |
| __DATA | 0x1001c4000 | 0x1c4000 |

## Chained fixups 解码要点（arm64e userland24）

- 指针：bit63 = auth，bit62 = bind，bits 51-61 = next（8 字节步进）
- auth-rebase：target 32 位（runtimeOffset，+0x100000000 得 vmaddr）
- auth-bind / bind24：ordinal 24 位，diversity 16 位
- imports 表：`imports_format=2`（DYLD_CHAINED_IMPORT_ADDEND），8 字节条目
  （uint32: lib_ordinal:8, weak:1, name_offset:23；后跟 uint32 addend）
- 注意：vtable 条目是 auth-rebase（不是普通 rebase），直接用 43 位 target 解码会得到垃圾值

## RTTI / vtable

| 类 | typeinfo | vtable | 备注 |
|---|---|---|---|
| `VzCore::Hardware::SoftwareVirtioGpuRenderer` | 0x1001b9410 | 0x1001b9348（address point 0x1b9358） | 2D 软件渲染器 |
| `VzCore::Hardware::VirtioGpuRenderer`（抽象基类） | 0x1001bf4d0 | 0x1001bf3f8 | 纯虚函数用 __cxa_pure_virtual（bind ord 0x207） |
| `VzCore::Hardware::VirtioGpuDevice` | 0x1001bebb0 | 0x1001be998 等 3 个 | 主 vtable + 2 个 secondary |

RTTI 名字字符串偏移（file）：
- `N6VzCore8Hardware25SoftwareVirtioGpuRendererE` @ 0x18cf6c
- `N6VzCore8Hardware17VirtioGpuRendererE` @ 0x192783
- `N6VzCore8Hardware15VirtioGpuDeviceE` @ 0x19246b

## SoftwareVirtioGpuRenderer vtable（vptr = 0x1b9358）

| vptr+ | 函数 | 说明 |
|---|---|---|
| +0x00 | 0x1000c6cc4 | 析构 |
| +0x08 | 0x1000c6b80 | deleting 析构 |
| +0x10 | 0x1000c6b74 | |
| +0x18 | 0x1000c693c | |
| +0x20 | 0x1000c6934 | **`mov w0,#0; ret` → “是否支持 3D/virgl”** |
| +0x28 | 0x1000c66c4 | |
| +0x30 | 0x1000c6134 | |
| +0x38 | 0x1000c6010 | |
| +0x40 | 0x1000c5e88 | |
| +0x48 | 0x1000c5c28 | |
| +0x50 | 0x1000c5c24 | |
| +0x58 | 0x1000c5c20 | |
| +0x60 | 0x1000c5c1c | |
| +0x68 | 0x1000c5c18 | |
| +0x70 | 0x1000c5c14 | |
| +0x78 | 0x1000c5c10 | |

## virtio-gpu 命令处理

- 主处理函数：**0x100161374**（大函数，读 virtio_gpu_ctrl_hdr、校验 buffer 大小、switch 分发）
- 命令 switch 表（file offsets）：
  - 0x100-0x109：表 @ 0x1001655f8（`adr x17,#0x4128` @ 0x1001614d0）
  - 0x200-0x207：表 @ 0x100165620（`adr x17,#0x4014` @ 0x10016160c）
    - 0x200 CTX_CREATE → 0x100161628
    - 0x201 CTX_DESTROY → 0x100162004
    - 0x202 CTX_ATTACH_RESOURCE → 0x100161b38
    - 0x203 CTX_DETACH_RESOURCE → 0x100161bfc
    - 0x204 RESOURCE_CREATE_3D → 0x100161cc0
    - 0x205 TRANSFER_TO_HOST_3D → 0x1001620cc
    - 0x206 TRANSFER_FROM_HOST_3D → 0x100162194
    - 0x207 SUBMIT_3D → 0x10016225c
- 每个 3D case 开头都做“是否支持 3D”检查：`ldr x0,[x23,#0x1be0]`（取 renderer）
  → `ldr x16,[x0]`（vptr）→ `ldr x8,[x16,#0x20]!` → `blraa` → `tbz w0,#0,bail`
  失败则构造 `Invalid command, VIRTIO_GPU_CMD_... must not be used when VIRTIO_GPU_F_VIRGL is not negotiated.`
- 例：RESOURCE_CREATE_3D 的检查在 0x100161d18-0x100161d2c，失败跳 0x1001626c4
- 设备对象 +0x1be0 = renderer 指针
- SoftwareVirtioGpuRenderer 构造函数：**0x10016566c**（`adr x16,#0x53b6c` → vtable 0x1b9348，+0x10 → vptr，写入 +0x1be0）
  - 0x100165814: `ldr x0,[x20,#0x1be0]; str x19,[x20,#0x1be0]` 替换 renderer

## 待办 / 下一步

1. **找 feature bits**：VIRTIO_GPU_F_VIRGL（bit 0）在哪里设置（设备 feature word）
2. **实现 renderer**：写一个 VirtioGpuRenderer 子类（vtable 对齐上面 16 个槽），
   2D 方法转发给原 SoftwareVirtioGpuRenderer，3D 方法用 virglrenderer 实现；
   或者直接 patch 各槽指向我们的函数
3. **hook 方式**：LaunchServicesCompat.dylib 已在 VMM 进程加载，
   可在 constructor 里做内存 patch（VZ base 可用 `_dyld_get_image_header` 拿到）
4. 需要的 3D 语义：CTX_CREATE / RESOURCE_CREATE_3D / TRANSFER_TO_HOST_3D /
   TRANSFER_FROM_HOST_3D / SUBMIT_3D / GET_CAPSET_INFO / GET_CAPSET

## 已有库（arm64e，CI artifact `gpu-libs-arm64e`）

- MoltenVK.framework/MoltenVK（Vulkan→Metal）
- ANGLE 静态库（libEGL_static.a / libGLESv2_static.a + .o 成员；thin archive，LTO bitcode）
- libepoxy.0.dylib
- libvirglrenderer.1.dylib

## 教训：不能 patch __TEXT 代码段（0.3.96 实测 SIGSEGV）

尝试在 constructor 里 mprotect + 写 `supportsVirgl()` 的函数入口（0x1000c6934），
结果 VMM 进程 `signal=11` SIGSEGV 崩溃。

原因：VMM 是 arm64e 进程，Apple 对 __TEXT 代码页有严格的 code-signing 校验，
即使 mprotect 加了 PROT_WRITE 也**不能**执行被修改的页（arm64e ptrauth + codesign）。

VMOI 的 hook 从来不改 __TEXT，只 rebind __DATA_CONST 的 GOT 槽（数据页可写）。

## 正确的 hook 方向

1. **改 vtable（在 __DATA_CONST）**：SoftwareVirtioGpuRenderer 的 vtable 在
   0x1001b9348（数据页），但条目是 **arm64e 认证指针**（AUTH-REBASE，
   带 diversity）。要替换成我们的函数，必须能正确签名（ptrauth_sign，
   用 `ptrauth_key_function_pointer` + diversity 0xb3fe 等），否则 blraa 校验失败。
   - 简单槽（如 supportsVirgl，diversity=0xb3fe）：可用 `__ptrauth_function_pointer`
     签名我们的函数。
2. **改设备对象的 renderer 指针（+0x1be0）**：在 VMM 运行时（构造完成后），
   把 renderer 换成我们自己的 C++ 对象（自己构造 vtable），这样所有虚调用走我们的实现。
   这是最干净的思路——类似 UTM 的 virglrenderer 替换。

## 后续 POC 计划（安全）

- 不 patch 代码段
- 在 VMM hook 里 hook `SoftwareVirtioGpuRenderer` 构造函数（0x10016566c）之后，
  或 hook 设备对象初始化后，替换 renderer vptr 为我们的实现
- 我们的 renderer：2D 方法转发给原 renderer，3D 方法转给 virglrenderer

## 关键突破：让编译器生成 vtable，绕过手动 ptrauth 签名（0.3.98 实测）

手动用 `ptrauth_sign_unauthenticated` 签名很难匹配 VZ 的 vtable 条目签名
（试了多种 discriminator 都签不出正确 sig）。

**验证**：本地 clang 编译一个 16 虚函数的 C++ 类，dump 它的 vtable：
```
我编译的: 0x80011cb300000000  （auth + sig=0x1cb3, diversity, target=0 占位）
VZ 的:    0x8009b3fe000c6934  （auth + sig=0x9,   diversity, target=0xc6934 rebase后）
```
结构完全一致（auth bit + 签名 + 低32位 target）。dyld rebase 会把 target=0 的占位
替换成正确签名的函数指针。

**结论**：不用手动 ptrauth 签名。在 CI 里编译 C++ renderer 类，
编译器自动生成的 vtable 就是正确的 arm64e 格式。运行时把设备对象的
renderer vptr（`+0x1be0` 指向的对象的第一个字）指向我们的 vtable 即可。

## 运行时真实数据（0.3.98 probe）

```
vtable slot = 0x102c55378 (supportsVirgl 槽，运行时)
slide       = 0x2a9c000
真实值      = 0x166d000102b62934  (target=0x102b62934 = 0x1000c6934+slide ✓)
```

## 下一步：实现 renderer 替换

1. 在 CI 编译 renderer 类（16 虚函数，签名对齐 VZ 的 VirtioGpuRenderer）
2. constructor 里（或 hook device 初始化后）把 device->renderer (+0x1be0) 的 vptr
   改成我们的 vtable
3. 2D 方法转发给原 SoftwareVirtioGpuRenderer（保存原对象指针）
4. 3D 方法（supportsVirgl 返回 true，其余用 virglrenderer）

## 决定性突破：ptrauth 签名公式确认（0.3.98 runtime-disc probe）

```
real  = 0x851600010244a934   (vtable slot 真实值)
RUNTIME = 0x851600010244a934  ← ptrauth_sign_unauthenticated 签出，完全匹配
```

**正确签名公式**（之前失败是用了未 slide 的地址）：
```c
void *sign_vtable_func(void *func_addr, void *vtable_slot_addr, uint16_t diversity) {
    return ptrauth_sign_unauthenticated(
        func_addr,
        ptrauth_key_asia,
        ((uint64_t)diversity << 48) | (uint64_t)vtable_slot_addr);
}
```
- supportsVirgl 槽：diversity = 0xb3fe
- 每个槽的 diversity 不同（从 vtable 条目中间16位读，或从调用点 movk 读）

## vptr 替换方案（最终）

1. 复制源头 renderer vtable 到新分配的可写内存（vm_allocate，__DATA 可写）
2. 修改 slot 4 (supportsVirgl)：用上面公式签我们的函数
3. 把 device->renderer (+0x1be0) 对象的 vptr 改成新 vtable 的地址
   - vptr 本身是认证指针（pacda，diversity=0xfa1），要正确签名
4. 其他 2D 槽保持原函数（转发），3D 槽接 virglrenderer

## 教训 2：__DATA_CONST vtable 页 patch 也触发 codesign SIGSEGV（0.4.0 实测）

流程：mprotect 失败（errno=22 EINVAL，页对齐/权限问题）→ vm_protect + VM_PROT_COPY
成功（kr=0）→ 写入签名的 supportsVirgl 函数指针成功（日志确认）→ 但 VMM 随后 `signal=11` 崩溃。

原因同 __TEXT：arm64e codesign 禁止修改已签名页后执行其中的指针。

**结论：不能修改任何已签名的页（__TEXT 或 __DATA_CONST）。**

## 唯一可行方案：新分配内存 + 替换对象指针

1. 用 `vm_allocate` / `malloc` 分配**新的 vtable**（未签名内存，可自由写）
2. 用编译器生成的 vtable 或手动 ptrauth 签名填槽（公式已确认）
3. 分配新的 renderer 对象，vptr 指向新 vtable
4. 把 device->renderer (+0x1be0) 指针改成指向新对象
5. 不修改任何已签名页 → codesign 不报错

难点：定位 device 对象（VMM 运行时）。思路：
- 扫描 VMM 内存找 VirtioGpuDevice 的 vtable 特征（0x1001be998 等）
- 或 hook 一个已知会被调用的函数（IOSurface 相关），在那时扫描

## 教训总结：三种 VMM hook 方式全部崩溃

| 方式 | 结果 | 原因 |
|---|---|---|
| 1. patch __TEXT 代码段（supportsVirgl 函数） | SIGSEGV | arm64e codesign 保护代码页 |
| 2. patch __DATA_CONST vtable 页（vm_protect 成功写入） | SIGSEGV | arm64e codesign 保护已签名数据页 |
| 3. 扫描内存找 device 对象 | SIGSEGV | 读到不可读页 / 扫描破坏 VMM |

**根本障碍**：arm64e VMM 进程对已签名内存有严格保护，任何修改已签名页的操作都会崩溃。
VMOI 能 hook 是因为它只 rebind __DATA_CONST 的 GOT 槽（dyld 允许的特定入口），不是通用内存修改。

## 现实评估

在 VMM 进程里 hook VZ 的 virtio-gpu 实现，需要：
1. 修改已签名内存（codesign 阻止）→ 不可行
2. 或用 dyld interpose 替换 VZ 导入的函数（VMOI 的方式）→ 但 virtio-gpu 的命令处理是 VZ 内部 C++ 方法，不通过导入函数
3. 或让编译器重建整个 VZ（没有源码）→ 不可行

**结论**：在当前环境（arm64e codesign + 无 VZ 源码）下，hook VZ 内部 virtio-gpu 实现**不可行**。

## 剩余可行方向

1. **guest tools + vsock 渲染**（方案 2）：guest 装专门驱动，渲染命令走 vsock 到 host，
   host 用 virglrenderer/ANGLE/MoltenVK 渲染。不碰 VZ，风险低。缺点：guest 要装驱动。
2. **接受 virtio-gpu 2D 现状**：清理 POC，恢复干净版本。
3. **等 UTM 的方案**：UTM 用 QEMU 而非 VZ，所以能自由 hook virglrenderer。
   VFL 用 VZ 是根本限制。
