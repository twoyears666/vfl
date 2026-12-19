# VFL GPU 加速 — CI 编译方案设计

## 目标

在 VZ 的 VMM 进程里实现 guest Linux 的 OpenGL/Vulkan 硬件加速。VMM 进程已证实能拿到 Metal 设备（`/tmp/vmmhook.log: VFL Metal device=0x10280b000`）。

## 架构

```
guest MC (OpenGL 3.2 via LWJGL)
   ↓ guest 标准 mesa virtio_gpu_dri.so (virgl)
VZ virtio-gpu 3D 命令  [VMM 进程]
   ↓ VZHostCompat hook: 启用 VIRTIO_GPU_F_VIRGL feature
virglrenderer (MIT, host 侧解码 3D 命令 → GLES)
   ↓ epoxy (GL 函数动态加载)
ANGLE (aaaapai/angle: GLES → Vulkan, iOS 编译)
   ↓
MoltenVK (EternityQwQ/MoltenVK: Vulkan → Metal, MTLHeap/argument buffer 优化)
   ↓
Metal 设备 (VMM 进程 ✅)
   ↓
画面回传 guest framebuffer
```

## 组件来源与许可证

| 组件 | 来源 | 许可证 | 获取方式 |
|---|---|---|---|
| virglrenderer | freedesktop virglrenderer | MIT | **源码编译 arm64e**（UTM.ipa 的 arm64 库在 VMM 进程不可用） |
| epoxy | libepoxy | MIT | **源码编译 arm64e** |
| ANGLE | aaaapai/angle (用户 fork) | BSD-3-Clause | CI 源码编译 |
| MoltenVK | EternityQwQ/MoltenVK (用户 fork) | Apache-2.0 | CI 源码编译 |
| VZHostCompat | VMOI (MIT) | MIT | 已有（CI 现编译） |

许可证义务：加 `THIRD_PARTY_NOTICES.md` 保留各项目版权声明。

## CI 编译步骤设计

CI runner: macos-15-intel（已有 Xcode，THEOS 已装）

### Step 1: 编译 ANGLE for iOS
```bash
git clone --recursive https://github.com/aaaapai/angle.git
cd angle
git checkout <branch>   # develop 或 feat/ios-moltenvk-only-build
python3 scripts/bootstrap.py    # 生成 .gclient
export PATH="$PWD/depot_tools:$PATH"
gclient sync --no-history --shallow --reset --force
bash scripts/gen_args.sh ios arm64 release out/ios-arm64
gn gen out/ios-arm64
autoninja -C out/ios-arm64 -j 16
# 产物: out/ios-arm64/libEGL.dylib / libGLESv2.dylib
```
预估耗时：20-40 分钟（gclient sync 下载 Chromium buildtools + 编译 ANGLE）

### Step 2: 编译 MoltenVK for iOS
```bash
git clone --recursive https://github.com/EternityQwQ/MoltenVK.git
cd MoltenVK
./fetchDependencies --ios
xcodebuild -project MoltenVKPackaging.xcodeproj \
  -scheme "MoltenVK Package (iOS only)" \
  -configuration Release \
  -sdk iphoneos \
  SYMROOT=build
# 产物: build/Release-iphoneos/libMoltenVK.dylib
```
预估耗时：10-20 分钟（fetchDependencies 下载 SPIRV-Cross/glslang 等 + Xcode 编译）

### Step 3: 源码编译 virglrenderer + epoxy for iOS arm64e
UTM.ipa 里的库是 arm64，VMM 进程需要 arm64e，必须源码编译：
- libepoxy：meson 交叉编译 arm64e
- virglrenderer：meson 交叉编译 arm64e（-Drender-server-mode=thread -Dvenus=true）
- 这一步是 UTM build_dependencies.sh 的精简版

### Step 4: 打包进 deb
```
VFL.app/Frameworks/
  virglrenderer.1.framework/virglrenderer.1
  epoxy.0.framework/epoxy.0
  EGL.framework/EGL          ← 我们编译的 ANGLE
  GLESv2.framework/GLESv2    ← 我们编译的 ANGLE
  MoltenVK.framework/MoltenVK
  libvulkan.dylib 或 Vulkan loader
```

## 关键难点（需 POC 验证）

### 难点 1: VZ virtio-gpu feature 协商 hook
VZ 默认不协商 `VIRTIO_GPU_F_VIRGL`。需要在 VZHostCompat（vmmhook.m）里 hook feature 协商，让它启用 virgl bit。

需要找到：VZ virtio-gpu device 的 feature set 函数（C++ 类 VZCore::Hardware::VirtioGpuDevice）。

### 难点 2: virglrenderer 集成到 VZ 的 virtio-gpu
VZ 的 virtio-gpu 用 `SoftwareVirtioGpuRenderer`（2D only），没有 3D 命令处理。需要：
- hook VZ 的 virtio-gpu command 处理函数
- 收到 3D 命令时转给 virglrenderer
- virglrenderer 的结果 blit 回 VZ framebuffer

### 难点 3: ANGLE/MoltenVK 在 VMM 进程加载
VMM 进程有 Metal（已证实），但 ANGLE/MoltenVK 需要正确的 rpath、ICD 配置、entitlements。

## 实施顺序（推荐）

1. **POC 1（本地，快）**：确认 virglrenderer + epoxy 能在 VMM 进程 dlopen（1-2 天）
2. **POC 2（CI）**：编译 ANGLE + MoltenVK iOS 版成功（1-2 天调试）
3. **POC 3（核心）**：VZ virtio-gpu feature hook + virgl 命令桥接（最难，1 周）
4. **集成**：打包 + guest 侧测试 glxgears/MC（1 周）

## 风险

- VZ virtio-gpu 的 C++ 内部实现可能难以 hook（符号混淆、内联）
- ANGLE iOS 编译可能有坑（Chromium 构建系统复杂）
- virglrenderer 和 VZ framebuffer 的 blit 路径需要适配

## 决策点

- ANGLE 用 `develop` 还是 `feat/ios-moltenvk-only-build` 分支？（后者可能专为 MoltenVK-only 设计）
- virglrenderer/epoxy 必须源码编译 arm64e：UTM.ipa 的库是 arm64（cpusub=0x0），VMM 进程是 arm64e（cpusub=0x80000002），架构不匹配 dlopen 必失败（已实测）。
