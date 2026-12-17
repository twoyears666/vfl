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

1. **图形安装器操作（0.3.17+ 已支持）**：客户机配了 USB HID 键盘 + 屏幕坐标指针；GUI 按键转成 `_VZKeyEvent`，触屏点击转成 `_VZScreenCoordinatePointerEvent`。文本安装器仍走串口。
2. **内核 Oops（0.3.19 已在 host 层修复）**：早期 Debian 客户机跑到 t≈350–2043s 时偶发 `Internal error: Oops - Undefined instruction: 0000000002000000`，崩在动态加载模块（jbd2 / ext4 / virtio_net / timer）的 `+0x0`，`Code:` 全 0。
   - **根因**：iPadOS host 是 16K 页、Linux guest 是 4K 页。host 内存压缩/换页时 VZ/HVF 的 stage-2 映射短暂不一致，guest 内核页被读成全 0，CPU 执行 `0x00000000`（UDF）触发 Oops。ESR `0x2000000` 就是 UDF 的标准编码（IL=1, ISS=0）。同类问题见 [onexay/msl#42](https://github.com/onexay/msl/issues/42)：4K guest 8/8 崩，16K guest 0/2 崩。
   - **修复（0.3.19，host 层）**：重编译 VMOI 的 `LaunchServicesCompat.dylib`（VMM hook），加两处：
     1. `hv_vm_create` 前 `dlsym("_hv_vm_config_set_ipa_granule")` 强制 stage-2 granule=4096（本机 Hypervisor.framework 确认有该符号，sysctl 显示 4K/16K 都支持）；
     2. `hv_vm_map` 成功后对 guest RAM（≥1MB 且 RWX）`mlock`，阻止 host compressor 把 guest 内存换出。
     两处失败都只记日志、回退原行为。CI 里 `tools/build-vmm-compat.sh` clone VMOI 源码 → patch → iPhoneOS SDK 编译 → ldid 签名 → 覆盖 framework 里的 dylib。
   - **验证**：0.3.19 下完整安装 Debian 28 分钟、console 1.7MB、crash=0，远超之前必崩的时间点；系统成功装完并从系统盘启动到 `debian login:`。早期无效手段（nokaslr、磁盘 Cached+Fsync、换内核版本、调内存 1G/2G/2.5G）均已排除，不再需要。
   - **16K 页内核不再是必需**：因为 4K 已在 host 层修好，默认继续用 4K，保留 FEX/Box64/Box86 等转译层能力。
3. **串口输入不会丢字节**（已实测验证：连续 5 批 4/5/2/6/3 字节全部完整写入）。若界面上看着像丢字符，是 newt 整屏重绘导致的观察误差。
4. **DHCP 偶发失败**：VZ NAT 有时拿不到地址；重启 App（重建 NAT）或手动配静态 IP 可绕过。
5. 客户机只支持单 scanout（多配会报 `More than one scanout is configured`）。

## 画面比例（0.3.20+）

默认"自动"：画面铺满 App 的可用区域，跟容器走（像终端仿真跟着软件比例）。要锁死比例，在 VM 定义 JSON 里加 `displayAspect`：

```json
"displayAspect": "16:9"
```

支持 `4:3` / `16:9` / `16:10` 等任意 `W:H`；画面按该比例居中显示，多余区域留黑边（letterbox/pillarbox），触屏坐标也按显示区域换算。留空或删掉该键 = 自动。改 JSON 后重启 VM 生效（App 启动/VM 创建时读取）。

注：这是 App 显示层的比例适配，不改 guest 显卡分辨率（scanout 固定 1280×800）。guest 运行时改分辨率，锁比例模式下画面仍按设定比例显示。

## 显示 DPI 设置（0.3.28+，X11 only）

iPad 屏幕物理 DPI ~265，Linux guest 经 virtio-gpu 看不到物理 DPI，默认按 96 DPI 画 UI → 按钮偏小。App「设置 → 显示 DPI (X11)」提供 slider（96~384）+ 模拟登录界面实时预览按钮大小，选虚拟机后往其串口注入命令写 `/etc/X11/Xresources/99-vfl-dpi`（`Xft.dpi: N`）。这是 X11 标准机制，KDE/GNOME/XFCE 通用，一次性写入永久生效、以后可再改。前提：目标 VM 正在运行、串口已登录 root shell。**只生效于 X11 会话**——Wayland 不读 Xft.dpi，各家 compositor 需单独设缩放。

## 画面黑屏的修复（已验证）

画面视图依赖 VZHostCompat hook 的 `vz_host_vm_started()`：hook 会扣住启动前的 `process_frame_update`，等这个函数被调用才放行。VFL 早期漏了这一步，导致 framebuffer `observers=1` 但 `_lastFrameUpdate=0`（一帧不来）。修复（0.3.10）：
- `VFLMachineSession` 在 VZ 创建后、start 前发通知，`VFLHostService` 据此**提前建好** `VFLDisplayView` 并 setFramebuffer:
- start 成功回调里调用 `VFLNotifyHostVMStarted()` → `vz_host_vm_started()`

排障看 `app.log` 的 `framebuffer 挂载后/3 秒后` 日志和 `vzxpchook.log` 的 `holding pre-start process_frame_update` / `host marked VM started`。

## 构建

CI（GitHub Actions, `macos-15-intel`）流程：Python `dpkg-deb` 兼容脚本 + 预编译 ldid（不依赖 brew）→ 克隆 Theos → 下载 VZ 私有框架与 VZHostCompat → **重编译 VMM hook（host 层修复：4K IPA granule + mlock guest RAM）** → `make package` → 产出 `com.twoyears666.vfl_<版本>_iphoneos-arm64.deb`。

本地迭代（在 iPad 上）：改源码 → `git commit && push` → 等 CI → `gh run download` → `dpkg -i` → 重启 App/daemon 生效。

维护者脚本红线（**绝不能破**）：`layout/DEBIAN/*` 里禁止 `set -e`/`set -u`、禁止 kill SpringBoard/backboardd/launchd、每条命令 `|| true`、结尾 `exit 0`。CI 有 `verify-maintainer.sh`（45 项）+ `smoke-maintainer.sh`（11 项）检查。原因：曾有 postinst 导致 dpkg 半配置的事故。

## 待办

- **安装自动化产品化**：把已验证的"preseed 自动装 → ext4 读取器提取内核 → 切系统盘启动"做成 CLI 子命令（当前是工作区脚本 `install-and-switch-v2.py` + `ext4read.py`）
- **guest 内直接提取内核**：更干净的做法是装完时由 d-i 把 `/boot/vmlinuz`/`initrd.img` 通过串口分块传回 host，免去 host 侧 ext4 解析

## 从系统盘启动（kernel-direct 闭环）

kernel-direct 下 VFL 用 host 上的 kernel+initrd 启动，装完系统后要切到系统盘的内核才能进装好的系统。已验证流程（工具在工作区）：
1. preseed 全自动装 Debian（initrd 里注入 `/preseed.cfg`，`grub-installer/skip=true` 跳过引导器——我们不需要 GRUB）；
2. host 侧用 `ext4read.py`（最小 ext4 读取器：GPT → superblock → extent tree → 目录遍历）从系统盘 p2 `/boot` 提取 `vmlinuz-*` / `initrd.img-*`；
3. VM 定义：`disks` 移除 ISO、`kernel`/`initrd` 指向提取的文件、`commandLine` 加 `root=/dev/vda3`（GPT 第 3 分区是根）；
4. 重启验证到 `debian login:`。已实测成功（Debian 13，EXT4-fs vda3 mounted，0 oops）。

## 版本历史（近期）

- 0.3.28 — X11 DPI 设置工具（slider 预览 + 选 VM 写 Xresources）
- 0.3.19 — **host 层修 4K guest Oops**：重编译 VMM hook，强制 4K IPA granule + mlock guest RAM；实测完整安装无崩溃并成功从系统盘启动
- 0.3.18 — 触屏鼠标指针（`_VZScreenCoordinatePointerEvent`）
- 0.3.17 — GUI HID 键盘（`_VZKeyEvent`，图形安装器可操作）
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
