# VFL — Virtualization Framework Linux（iPadOS）

在越狱 iPad（iPadOS 16.1.1，Dopamine/rootless，**iPad14,6 / Apple Silicon**）上，用 Apple Virtualization.framework（VZ，从 macOS 提取适配到 iOS）跑 arm64 Linux 虚拟机。

- GUI（`/Applications/VFL.app`）：创建/配置虚拟机、串口控制台、画面视图
- CLI（`vfl`）：`list` / `start` / `stop` / `kill` / `input` 等，通过 unix socket `/var/mobile/Media/VFL/run/vfl.sock`

源码仓库：`https://github.com/twoyears666/vfl`（main 分支，CI 自动出 deb）

## 环境要求

- iPadOS **14.0–16.3.1**（16.4 起 XNU 内核移除 Hypervisor 支持，VZ 无法运行；代码里有检测，会直接报错而不是崩）
- rootless 越狱（Dopamine），`/var/jb` 前缀
- 依赖：VZ 私有框架 + VZHostCompat hook（CI 从 VMOI 取，打进 deb）

## 数据目录

```
/var/mobile/Media/VFL/
├── vms/<名称>.json          虚拟机定义（GUI/CLI/daemon 共用同一份）
├── disks/<名称>.img         系统盘
├── images/*.iso             导入的安装镜像
├── boot/<镜像名>/           从 ISO 提取的 vmlinuz / initrd
├── efi/*.nvram              EFI 变量存储
├── run/vfl.sock             CLI/GUI 通信 socket
├── console-<名称>.log       客户机控制台输出（实时追加）
├── app.log                  GUI 进程日志
├── daemon.log               CLI daemon 日志
└── vzxpchook.log            VZ hook 日志（画面/帧更新问题看这里）
```

## 典型用法

### GUI（图形安装器，推荐）

1. 打开 VFL App，点「+」新建虚拟机
2. 导入 Debian arm64 netinst ISO（会自动按 grub.cfg 解析内核/initrd）
3. 启动方式选「内核直启」（EFI 路径见"已知限制"）
4. 安装器选「图形安装器」，启动
5. 进控制台后切到「画面」视图看图形安装器

### CLI（无需开 GUI）

包安装后 daemon 由 launchd 常驻，CLI 直接可用：

```sh
vfl list
vfl start "虚拟机 1"
vfl control "虚拟机 1"       # 连接串口控制台（Ctrl-C 退出）
vfl input "虚拟机 1" 0d        # hex 字节；0d=Enter, 09=Tab
vfl input "虚拟机 1" 1b5b42    # ↓（普通模式）
vfl input "虚拟机 1" 1b4f42    # ↓（DECCKM 应用模式，newt 安装器用这个）
vfl shut "虚拟机 1"        # 正常关机
vfl kill "虚拟机 1"        # 强制关机
```

## 引导方式

- **内核直启（唯一路径）**：host 侧从 ISO 提取 vmlinuz + initrd，用 `VZLinuxBootLoader` 直接启动。按镜像的 grub.cfg / isolinux.cfg 解析内核/参数（`VFLISOBootConfig`），不再靠文件名猜。文本安装器走串口 TUI；图形安装器需要 App 的画面视图。
- **EFI 固件已移除**（0.3.16）：曾做到固件不 panic、shim→GRUB→内核，但 VZ 的 EFI 只提供 ACPI 无 device tree，initrd 传不到内核（`VFS: Unable to mount root fs`），装不完系统。UI 与 builder 里都去掉了，`bootMode` 字段仅为兼容旧 JSON 保留。

## 已知限制（重要）

1. **图形安装器只能看，不能操作**：客户机未配置 USB HID 键盘/鼠标；GUI 的按键只发到串口。要操作图形安装器需先实现 HID 输入（见"待办"）。
2. **内核 Oops（偶发，host 层缺陷，不可根治）**：Debian 客户机跑到 t≈350–2043s 时偶发 `Internal error: Oops - Undefined instruction: 0000000002000000`，崩在动态加载模块（jbd2 / ext4 / virtio_net / timer）的 `+0x0`，`Code:` 全 0。
   - **根因**：iPadOS host 是 16K 页、Linux guest 是 4K 页。host 内存压力（compressor eviction）下 VZ/HVF 把 guest 内核页读成全 0，CPU 执行 `0x00000000`（UDF）触发 Oops。ESR `0x2000000` 就是 UDF 的标准编码（IL=1, ISS=0），不是异常注入。同类问题见 [onexay/msl#42](https://github.com/onexay/msl/issues/42)：4K guest 8/8 崩，16K guest 0/2 崩。
   - **已验证无效的手段**：nokaslr（关 KASLR 后 t=2043s 照样崩）、磁盘 Cached+Fsync（iPadOS 上反而 t=350s 就崩；macOS 上有效的方案在 iPadOS 不成立）、换 6.12.117 内核。
   - **因果验证（差值采样，非累计）**：VM 运行时监测 host compressor，Oops 恰发生在压缩活动高峰之后（comp 1151/s、decomp 483/s；`Pages stored in compressor` 从 4179MB 涨到 5447MB），压缩活动平静后不再崩。不是"可用内存不足"（iOS 的 `Pages free` 很小是正常现象），而是压缩进行时 VZ 的 4K/16K 映射短暂不一致 → 页读回全 0。
   - **换 VZ 框架无效**：本设备（iPadOS 16.1.1）只有 macOS 13.2.1 提取的那一套 VZ，无版本可换；且 macOS 27 的最新 VZ 在 M3 上实测 4K guest 仍 8/8 崩（msl#42）。VZ 与 VMM XPC 必须同 build 配套，4K IPA granule 配置 API 是 macOS 26+ 才有、VZ 不给调用方入口。
   - **16K 页内核的取舍**：Debian 官方有 `linux-image-*-arm64-16k`（能显著减少 Oops），但会牺牲转译层：Box86、FEX 明确不支持 16K，Wine/Proton 打折（Wine≥10.5 能跑但不完美）。而 Asahi 的绕法（16K host + 4K KVM 微 VM）在本设备不可用——嵌套虚拟化需 M3+/macOS 15+，本设备是 M2/iPadOS 16，guest 里没有 `/dev/kvm`。**因此为保留游戏/转译能力，默认仍是 4K 页 + panic_on_oops**。
3. **串口输入不会丢字节**（已实测验证：连续 5 批 4/5/2/6/3 字节全部完整写入）。若界面上看着像丢字符，是 newt 整屏重绘导致的观察误差。
4. **DHCP 偶发失败**：VZ NAT 有时拿不到地址；重启 App（重建 NAT）或手动配静态 IP 可绕过。
5. 客户机只支持单 scanout（多配会报 `More than one scanout is configured`）。

## 画面黑屏的修复（已验证）

画面视图依赖 VZHostCompat hook 的 `vz_host_vm_started()`：hook 会扣住启动前的 `process_frame_update`，等这个函数被调用才放行。VFL 早期漏了这一步，导致 framebuffer `observers=1` 但 `_lastFrameUpdate=0`（一帧不来）。修复（0.3.10）：
- `VFLMachineSession` 在 VZ 创建后、start 前发通知，`VFLHostService` 据此**提前建好** `VFLDisplayView` 并 setFramebuffer:
- start 成功回调里调用 `VFLNotifyHostVMStarted()` → `vz_host_vm_started()`

排障看 `app.log` 的 `framebuffer 挂载后/3 秒后` 日志和 `vzxpchook.log` 的 `holding pre-start process_frame_update` / `host marked VM started`。

## 构建

CI（GitHub Actions, `macos-15-intel`）流程：Python `dpkg-deb` 兼容脚本 + 预编译 ldid（不依赖 brew）→ 克隆 Theos → 下载 VZ 私有框架与 VZHostCompat → patch VZG21.fd → `make package` → 产出 `com.twoyears666.vfl_<版本>_iphoneos-arm64.deb`。

本地迭代（在 iPad 上）：改源码 → `git commit && push` → 等 CI → `gh run download` → `dpkg -i` → 重启 App/daemon 生效。

维护者脚本红线（**绝不能破**）：`layout/DEBIAN/*` 里禁止 `set -e`/`set -u`、禁止 kill SpringBoard/backboardd/launchd、每条命令 `|| true`、结尾 `exit 0`。CI 有 `verify-maintainer.sh`（45 项）+ `smoke-maintainer.sh`（11 项）检查。原因：曾有 postinst 导致 dpkg 半配置的事故。

## 待办

- **HID 输入**：加 `VZUSBKeyboardConfiguration` / `VZUSBPointerConfiguration`，GUI 按键/触摸改发 HID 事件（`_VZKeyEvent.sendKeyEvents:` 等私有 API 已在 VZ 框架里确认存在）
- **内核 Oops**：host 层缺陷，需 Apple/VZ 修复；当前用 `panic_on_oops=1` 止损。若愿意牺牲转译层，可改用 16K 页内核（Debian 官方有现成包，但需重建匹配的 initrd）
- **图形安装器操作**：依赖 HID 输入；未配之前只能看不能点

## 版本历史（近期）

- 0.3.16 — 磁盘 Cached+Fsync（实测 iPadOS 无效但无害）+ 移除 EFI + panic_on_oops
- 0.3.15 — 稳定版：移除调试日志，含以下全部已验证修复
- 0.3.13 — 撤回无效的 nokaslr
- 0.3.12 — （错误尝试）默认加 nokaslr，实测无效
- 0.3.12 — （错误尝试）默认加 nokaslr，实测无效
- 0.3.11 — 修 `com.vfl.console` 队列 `_Block_release` 崩溃（dealloc 时 block 强捕获 self）
- 0.3.10 — 修画面黑屏（`vz_host_vm_started`）
- 0.3.7 — 侧栏/详情刷新、关机自动返回、daemon 默认启动（CLI 免 GUI）
- 0.3.5 — 按运行环境选 initrd（GUI 图形 / CLI 文本）
- 0.3.2 — 通用 kernel-direct（按 grub.cfg 解析）
- 0.2.11 — 固件 patch v4（两个 GUID 比较函数，EFI 无 panic）
