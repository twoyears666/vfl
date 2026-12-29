#!/bin/sh
# VFL 补丁 Mesa 驱动包管理器（guest 侧）。
# 只替换 zink DRI/GBM 相关的三个库，不改动系统其它 GL/VK/MobileGL 组件。
# 用法：
#   vfl-mesa-driver.sh install   # 安装 VFL 补丁驱动（幂等，首次自动备份原版）
#   vfl-mesa-driver.sh restore   # 恢复系统原版（切换 MobileGL 等前先执行）
#   vfl-mesa-driver.sh status    # 查看当前状态
set -e
PKG="${VFL_SHARE_MOUNT:-/mnt/vfl}/mesa"
STOCK=/opt/vfl/mesa-stock
ACTIVE=/opt/vfl/mesa-active
D=/usr/lib/aarch64-linux-gnu
FILES="dri/libdril_dri.so:gbm/dri_gbm.so:libgallium-25.0.7.so"

file_installed() { [ -f "$D/dri/libdril_dri.so" ] && grep -q 'VFL-patched' "$D/dri/libdril_dri.so" 2>/dev/null; }

case "${1:-install}" in
install)
	if [ ! -d "$PKG" ] || [ ! -f "$PKG/libdril_dri.so" ]; then
		echo "[vfl-mesa] 驱动包缺失: $PKG" >&2; exit 1
	fi
	# 首次安装前备份系统原版；只备份一次，避免覆盖掉原版备份
	if [ ! -d "$STOCK" ]; then
		mkdir -p "$STOCK/dri" "$STOCK/gbm"
		for rel in $FILES; do
			[ -f "$D/$rel" ] && cp -a "$D/$rel" "$STOCK/$rel" || true
		done
		echo "[vfl-mesa] 已备份系统原版到 $STOCK"
	fi
	cp -f "$PKG/libdril_dri.so" "$D/dri/libdril_dri.so"
	cp -f "$PKG/dri_gbm.so"     "$D/gbm/dri_gbm.so"
	cp -f "$PKG/libgallium-25.0.7.so" "$D/libgallium-25.0.7.so"
	chmod 644 "$D/dri/libdril_dri.so" "$D/gbm/dri_gbm.so"
	chmod 755 "$D/libgallium-25.0.7.so"
	command -v ldconfig >/dev/null 2>&1 && ldconfig || true
	echo "vfl-patched-mesa" > "$ACTIVE"
	echo "[vfl-mesa] 已安装 VFL 补丁 Mesa 驱动"
	;;
restore)
	if [ -d "$STOCK" ]; then
		for rel in $FILES; do
			[ -f "$STOCK/$rel" ] && cp -a "$STOCK/$rel" "$D/$rel" || true
		done
		command -v ldconfig >/dev/null 2>&1 && ldconfig || true
	fi
	rm -f "$ACTIVE"
	echo "[vfl-mesa] 已恢复系统原版驱动（可安全切换 MobileGL）"
	;;
status)
	if [ -f "$ACTIVE" ]; then echo "active: $(cat "$ACTIVE")"; else echo "active: stock"; fi
	[ -d "$STOCK" ] && echo "backup: $STOCK" || echo "backup: none"
	;;
*) echo "用法: $0 {install|restore|status}" >&2; exit 2 ;;
esac
