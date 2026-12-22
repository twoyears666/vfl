#!/bin/sh
# VFL GPU 驱动安装脚本（guest 侧，通过 virtiofs 共享目录执行）。
# 用法：在 guest 里挂载共享目录后执行：
#   mkdir -p /mnt/vfl && mount -t virtiofs guest /mnt/vfl
#   sh /mnt/vfl/bin/install.sh
set -e
SRC="${VFL_SHARE_MOUNT:-/mnt/vfl}"
DEST="${VFL_INSTALL_DIR:-/opt/vfl}"

echo "[vfl-install] 从 $SRC 安装 GPU 驱动到 $DEST"
mkdir -p "$DEST/lib" "$DEST/bin" "$DEST/share/vulkan/icd.d"

# 编译 GL override（guest 侧 gcc，跨发行版通用）
if command -v gcc >/dev/null 2>&1; then
	gcc -shared -fPIC -O2 -o "$DEST/lib/libGL_vfl.so" \
		"$SRC/rpc/libGL_vfl.c" "$SRC/rpc/vfl_present.c" -ldl -lpthread
	echo "[vfl-install] libGL_vfl.so 编译完成"
else
	echo "[vfl-install] 警告: 未找到 gcc，跳过编译" >&2
fi

# 安装启动器
cp "$SRC/bin/vfl-run" "$DEST/bin/" 2>/dev/null || true
chmod +x "$DEST/bin/vfl-run" 2>/dev/null || true
ln -sf "$DEST/bin/vfl-run" /usr/local/bin/vfl-run 2>/dev/null || true

# Vulkan ICD manifest
cp "$SRC/share/vulkan/icd.d/vfl_icd.json" "$DEST/share/vulkan/icd.d/" 2>/dev/null || true

echo "[vfl-install] 完成。用法: vfl-run <应用>"
