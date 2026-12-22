# GPU 加速：guest 侧安装（通用，跨发行版）

## 原理

用户原则：**窗口系统无关，落点在 GL/VK**。guest 侧只需：
1. `libGL_vfl.so` override 拦截 glXXX → vsock RPC → host ANGLE Metal
2. Vulkan 用 ICD（`VK_ICD_FILENAMES`），不碰 LD_PRELOAD
3. 不修改任何系统文件，LD_PRELOAD/ICD 环境变量注入，所有发行版通用

## guest 工具源码位置

deb 安装后，iPad 上：`/var/jb/var/mobile/Media/VFL/guest/`
- `bin/vfl-run` — 启动器（LD_PRELOAD / ICD 环境变量注入）
- `bin/vfl-install.sh` — guest 侧安装脚本
- `rpc/*.c *.h` — GL/VK override 源码（在 guest 里用 gcc 编译）

## 在 guest 里编译

guest 需要有 gcc（Debian/Ubuntu/Fedora/Arch 都自带或 apt 可装）：

```sh
cd <源码目录>
gcc -shared -fPIC -O2 -o libGL_vfl.so libGL_vfl.c vfl_present.c -ldl -lpthread
# Vulkan（需要 libvulkan ICD）
gcc -shared -fPIC -O2 -o libvulkan_vfl.so libvulkan_vfl.c vfl_rpc_client.c -ldl
```

## 使用

```sh
vfl-run glxgears          # GL 应用
vfl-run --vulkan vkcube   # Vulkan 应用
```

## 传输源码到 guest

guest 工具源码在 iPad 的 `/var/jb/var/mobile/Media/VFL/guest/`。传输方式（任选）：
- **串口 base64**：`base64 源码 | vfl input <vm> <hex>`（慢，但通用）
- **HTTP**：guest 起 python3 -m http.server，iPad 上传（快）
- **共享目录**：VZ virtiofs（未来）

## 验证状态

- host 侧渲染闭环：✅（READ_PIXELS 返回 [255,0,0,255]，Metal READY）
- guest → host RPC：✅（glxgears 3283 调用全部转发）
- 像素回贴：GL blit 通用路径（窗口系统无关）；X11/Wayland 显示层按需
