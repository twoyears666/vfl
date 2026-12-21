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

### 3. guest 侧：两个前端 + 一套传输层（都要做）

**架构**：GL 和 Vulkan 两个前端，共享同一套 vsock 序列化传输和 host 渲染服务。

```
guest 游戏
   ├─ libGL.so.1 override (GL 3.2 API) ─────┐
   │   基于 ANGLE fork 的 GL 前端            │
   └─ libvulkan.so.1 override / ICD ─────────┤
       标准 Vulkan loader + MoltenVK ICD     │
                                             ↓
                                  统一的命令序列化层
                                             ↓
                                       vsock 通道
                                             ↓
                                  host 渲染服务（VMM 进程）
                                  ├─ ANGLE 处理 GL 命令
                                  └─ MoltenVK 处理 Vulkan 命令
                                             ↓
                                           Metal
```

**为什么两个都做**（用户明确要求）：
- 不是所有游戏用 GL（新游戏用 Vulkan）
- 不是所有游戏用 VK（老游戏/MC 默认走 GL）
- 两个前端都是薄壳，共享传输层，增量成本小
- 覆盖 100% 场景

**GL 前端**：
- libGL.so.1 override（LD_PRELOAD 或替换）
- 实现 GL 3.2 核心 API，命令走 vsock
- 用 ANGLE fork 的 GL 前端适配（已适配 OpenGL 3.2）

**Vulkan 前端**：
- Vulkan ICD（libvulkan_vfl.so + ICD JSON）
- 标准 vk_icdGetInstanceProcAddr 入口
- 命令走 vsock，host 用 MoltenVK 渲染

**传输层**：统一的命令协议（GL 命令 / Vulkan 命令用不同 opcode，共享帧格式）

### 4. 结果回传
- 最简单：host 渲染到 framebuffer，通过 VZ framebuffer 显示（但 guest 要能写 framebuffer）
- 或用 virglrenderer 的 resource_blob 共享内存

## 工作量评估

- App 侧 vsock：小（1-2 天）
- VMM hook unix socket 渲染服务：中（2-3 天）
- guest 双前端：中（两个薄壳 + 共享传输层；GL 前端基于 ANGLE，VK 前端基于 ICD）
- 结果回传：中（1-2 天）

## 风险

- guest 驱动是最大未知数：mesa DRI 驱动开发复杂，可能要做简化版
- vsock 带宽：渲染命令可能很大，vsock 性能未知
- 结果回传路径：需要设计高效的共享内存机制

## VMM dlopen 验证结果（0.4.3 实测）

| 库 | dlopen 结果 |
|---|---|
| epoxy (arm64e) | ✅ 成功 0x1800000012a9d0 |
| virglrenderer (arm64e) | ✅ 成功 0x2500000012b580 |
| MoltenVK (arm64e) | ❌ SIGBUS (signal=10) |

**结论**：VMM 进程能加载 virglrenderer + epoxy（virgl 路径可行）。
MoltenVK 崩溃单独排查（可能 JIT/metal 初始化权限，或 vulkan loader 问题）。

**调整**：优先走 virglrenderer 路径（GLES → ANGLE Metal 后端），MoltenVK/Vulkan 路径后补。
