#!/bin/sh
# VFL GPU 驱动安装脚本（guest 侧，通过 virtiofs 共享目录执行）。
# 两种用法：
#   sh /mnt/vfl/bin/install.sh                 # 立即安装
#   sh /mnt/vfl/bin/install.sh --register      # 注册开机自启（下次启动自动装）
set -e
SRC="${VFL_SHARE_MOUNT:-/mnt/vfl}"
DEST="${VFL_INSTALL_DIR:-/opt/vfl}"

# --register：写 systemd service 并 enable，用于"按按钮→下次启动自动装"
if [ "$1" = "--register" ]; then
	echo "[vfl-install] 注册开机自动安装服务"
	cat > /etc/systemd/system/vfl-gpu.service <<'SERVICE'
[Unit]
Description=VFL GPU driver auto-install
After=local-fs.target

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStartPre=/bin/mkdir -p /mnt/vfl
ExecStartPre=/bin/sh -c 'mountpoint -q /mnt/vfl || mount -t virtiofs guest /mnt/vfl'
ExecStart=/bin/sh /mnt/vfl/bin/install.sh
StandardOutput=journal
StandardError=journal

[Install]
WantedBy=multi-user.target
SERVICE
	systemctl daemon-reload 2>/dev/null || true
	systemctl enable vfl-gpu.service 2>/dev/null || true
	echo "[vfl-install] 已注册 vfl-gpu.service，下次启动自动安装"
	exit 0
fi

echo "[vfl-install] 从 $SRC 安装 GPU 驱动到 $DEST"
mkdir -p "$DEST/lib" "$DEST/bin" "$DEST/share/vulkan/icd.d" "$DEST/etc"

# App 里选的 GL 后端（ANGLE / Zink / MobileGL），由 App 写进共享目录
if [ -f "$SRC/vfl-gpu.conf" ]; then
	cp "$SRC/vfl-gpu.conf" "$DEST/etc/gpu.conf"
	echo "[vfl-install] GL 后端配置: $(cat "$DEST/etc/gpu.conf")"
fi

# 编译 GL override（guest 侧 gcc，跨发行版通用）
if command -v gcc >/dev/null 2>&1; then
	gcc -shared -fPIC -O2 -o "$DEST/lib/libGL_vfl.so" \
		"$SRC/rpc/libGL_vfl.c" "$SRC/rpc/vfl_present.c" -ldl -lpthread
	echo "[vfl-install] libGL_vfl.so 编译完成"
	# Vulkan ICD（libvulkan_vfl.so）
	# -Wl,-Bsymbolic：避免 vkEnumerateInstanceExtensionProperties 等被系统 loader
	# 的同名符号 interpose（否则 loader 报 "points to the loader" 递归错误）。
	gcc -shared -fPIC -O2 -Wl,-Bsymbolic -o "$DEST/lib/libvulkan_vfl.so" \
		"$SRC/rpc/libvulkan_vfl.c" "$SRC/rpc/vfl_vk_rpc_client.c" \
		"$SRC/rpc/vk_handle_map.c" "$SRC/rpc/vk_gen_stubs.c" -ldl
	echo "[vfl-install] libvulkan_vfl.so 编译完成"
	# virtio-gpu DRM 不支持 modifiers，Xorg+zink glamor 调 AddFB2WithModifiers
	# 会恒返回 -22；装窄兼容层转成 AddFB2，保持 GPU 加速并让桌面模式设上。
	gcc -shared -fPIC -O2 -o "$DEST/lib/libvfl-drmcompat.so" \
		"$SRC/rpc/vfl_drm_compat.c" -ldl
	if [ -f /etc/ld.so.preload ]; then
		grep -qxF "$DEST/lib/libvfl-drmcompat.so" /etc/ld.so.preload ||
			echo "$DEST/lib/libvfl-drmcompat.so" >> /etc/ld.so.preload
	else
		echo "$DEST/lib/libvfl-drmcompat.so" > /etc/ld.so.preload
	fi
	echo "[vfl-install] libvfl-drmcompat.so 已装入 ld.so.preload"
	gcc -O2 -o "$DEST/bin/vfl-frame" "$SRC/rpc/vfl_frame.c" -l:libX11.so.6
	echo "[vfl-install] vfl-frame 编译完成"
else
	echo "[vfl-install] 警告: 未找到 gcc，跳过编译" >&2
fi

# 安装 VFL 补丁 Mesa 驱动包（zink drm_fd + gbm_dri fd->handle，修 AddFB -22）
# 备份/恢复由 vfl-mesa-driver.sh 管理，便于后续切换 MobileGL
if [ -f "$SRC/bin/vfl-mesa-driver.sh" ] && [ -f "$SRC/mesa/libdril_dri.so" ]; then
	cp "$SRC/bin/vfl-mesa-driver.sh" "$DEST/bin/"
	chmod +x "$DEST/bin/vfl-mesa-driver.sh"
	ln -sf "$DEST/bin/vfl-mesa-driver.sh" /usr/local/bin/vfl-mesa-driver 2>/dev/null || true
	VFL_SHARE_MOUNT="$SRC" sh "$DEST/bin/vfl-mesa-driver.sh" install || \
		echo "[vfl-install] 警告: Mesa 驱动包安装失败" >&2
fi

cp "$SRC/bin/vfl-run" "$DEST/bin/" 2>/dev/null || true
chmod +x "$DEST/bin/vfl-run" 2>/dev/null || true
ln -sf "$DEST/bin/vfl-run" /usr/local/bin/vfl-run 2>/dev/null || true
mkdir -p "$DEST/share/vulkan/icd.d"
cp "$SRC/share/vulkan/icd.d/vfl_icd.json" "$DEST/share/vulkan/icd.d/" 2>/dev/null || true

# 系统级 ICD 清单：Vulkan loader 默认就会枚举到（无需 VK_ICD_FILENAMES）
mkdir -p /usr/share/vulkan/icd.d
cp "$SRC/share/vulkan/icd.d/vfl_icd.json" /usr/share/vulkan/icd.d/vfl_icd.json 2>/dev/null || true

# 让 GL 应用与桌面（Xorg glamor / sddm / 用户会话）默认走 Zink → Vulkan → Metal：
# Mesa 的 swrast DRI 驱动内含 zink，GALLIUM_DRIVER=zink 即切到 Zink。
mkdir -p /etc/environment.d
cat > /etc/environment.d/90-vfl-gpu.conf <<'ENV'
GALLIUM_DRIVER=zink
ENV
cat > /etc/profile.d/vfl-gpu.sh <<'ENV'
export GALLIUM_DRIVER=zink
ENV
# Xorg 自身 2D 合成/扫描输出走本地 CPU (llvmpipe)：virtio-gpu 不接受 zink 的
# GEM handle，zink 下桌面无法 KMS 输出且 XGetImage 读回需 4~8 秒；llvmpipe 下
# 本地帧缓冲读回仅 5~17ms，vfl-frame 可 5~10fps 经 vsock 送 App 显示。
# 所有桌面 GL/VK 3D 应用仍由 /etc/environment.d/90-vfl-gpu.conf 走 zink GPU。
mkdir -p /etc/systemd/system/sddm.service.d
cat > /etc/systemd/system/sddm.service.d/10-vfl-gpu.conf <<'ENV'
[Service]
Environment=GALLIUM_DRIVER=zink
ENV
# 桌面帧流服务：Xorg 本地帧缓冲 → vsock → host frame.rgba → App 显示
if [ -x "$DEST/bin/vfl-frame" ]; then
	cat > /etc/systemd/system/vfl-frame.service <<'SERVICE'
[Unit]
Description=VFL desktop frame stream over vsock
After=display-manager.service
Wants=display-manager.service

[Service]
Type=simple
Restart=always
RestartSec=2
ExecStart=/opt/vfl/bin/vfl-frame

[Install]
WantedBy=multi-user.target
SERVICE
	systemctl daemon-reload 2>/dev/null || true
	systemctl disable --now vfl-frame.service 2>/dev/null || true
fi

systemctl daemon-reload 2>/dev/null || true

# AppArmor：Xorg 的 profile 默认是 complain 模式，会对每次 vsock 访问打
# "ALLOWED" 审计日志（zink 每秒上千次 RPC → 控制台/日志被淹没）。把 GPU
# 桥需要的权限显式加进去，这些访问就不再产生 complain 日志。
if [ -d /etc/apparmor.d ]; then
	mkdir -p /etc/apparmor.d/local
	cat > /etc/apparmor.d/local/Xorg <<'AA'
  # VFL GPU 桥：Xorg/zink 需要 vsock 和 dma-buf 设备
  network vsock,
  /dev/dri/** rw,
  /opt/vfl/** r,
AA
	if command -v apparmor_parser >/dev/null 2>&1; then
		apparmor_parser -r /etc/apparmor.d/Xorg 2>/dev/null || true
	fi
fi

echo "[vfl-install] 完成。用法: vfl-run <应用>"
