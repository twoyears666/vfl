# GPU 加速方案 2：guest tools + vsock + VMM 渲染服务

## 为什么选这条路线

VZ 内部 virtio-gpu hook 不可行（arm64e codesign 保护已签名内存，三种 hook 方式全部 SIGSEGV）。
方案 2 不碰 VZ 内部，走公开的 vsock 通道，风险低。

## 架构

```
guest Linux 程序 (GL 3.2 / Vulkan)
    ↓ libGL.so / libvulkan.so（标准接口，游戏不用改）
guest 渲染驱动（新写的 DRI driver / ICD，把命令序列化）
    ↓ vsock (AF_VSOCK, guest 内核已支持 PF_VSOCK ✅)
App 主进程 (VZVirtioSocketDevice, API 公开 ✅)
    ↓ unix socket（复用 VMOI USB bridge 模式）
VMM 进程 (有 Metal ✅，LaunchServicesCompat.dylib hook 里开 unix socket server)
    ↓ virglrenderer (arm64e ✅) 或 ANGLE (arm64e ✅) + MoltenVK (arm64e ✅)
Metal GPU
    ↓ 渲染结果（共享内存或回传）
guest framebuffer 显示
```

## 已验证的前提

- guest 内核：`NET: Registered PF_VSOCK protocol family` ✅
- VZ API：VZVirtioSocketDevice / Listener / Connection 齐全 ✅
- VMM 进程 Metal：`VFL Metal device=0x10280b000` ✅
- 所有渲染库 arm64e 编译成功 ✅
- unix socket 模式：VMOI USB bridge 已在 VMM hook 里验证可行 ✅

## 需要实现的组件

### 1. App 主进程：vsock 设备配置
- `VFLMachineConfigurationBuilder.m` 加 `VZVirtioSocketDeviceConfiguration`
- `VFLServerConnection.m` / 新建 manager：监听 vsock port，收到数据转发到 unix socket

### 2. VMM hook：unix socket 渲染服务
- 在 `vmmhook.m` 的 constructor 里开 AF_UNIX socket server（参考 fake_usb_bridge_start）
- 收到渲染命令 → 调 virglrenderer/ANGLE → Metal
- 结果回传

### 3. guest 侧：渲染驱动
- DRI driver（`/usr/lib/dri/vfl_dri.so`）：实现 GL 3.2，命令走 vsock
- 或 Vulkan ICD：实现 Vulkan，命令走 vsock
- 用 ANGLE fork（GL 3.2）+ MoltenVK 的能力

### 4. 结果回传
- 最简单：host 渲染到 framebuffer，通过 VZ framebuffer 显示（但 guest 要能写 framebuffer）
- 或用 virglrenderer 的 resource_blob 共享内存

## 工作量评估

- App 侧 vsock：小（1-2 天）
- VMM hook unix socket 渲染服务：中（2-3 天）
- guest 驱动：大（这是主要工作量，取决于用 DRI 还是 ICD）
- 结果回传：中（1-2 天）

## 风险

- guest 驱动是最大未知数：mesa DRI 驱动开发复杂，可能要做简化版
- vsock 带宽：渲染命令可能很大，vsock 性能未知
- 结果回传路径：需要设计高效的共享内存机制
