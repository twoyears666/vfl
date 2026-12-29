#!/bin/sh
# VFL 补丁 Mesa 驱动包（独立前缀，不覆盖系统库）。
# 用法：
#   vfl-mesa-driver.sh activate    # 激活 VFL 补丁驱动（仅写 sddm drop-in 环境变量）
#   vfl-mesa-driver.sh deactivate  # 停用，恢复系统原版 Mesa（切换 MobileGL 前执行）
#   vfl-mesa-driver.sh status      # 查看状态
set -e
SRC="${VFL_SHARE_MOUNT:-/mnt/vfl}"
PREFIX=/opt/vfl/mesa
CONF=/etc/systemd/system/sddm.service.d/10-vfl-gpu.conf

case "${1:-activate}" in
activate)
	if [ ! -f "$SRC/mesa/libdril_dri.so" ]; then
		echo "[vfl-mesa] 驱动包缺失: $SRC/mesa" >&2; exit 1
	fi
	mkdir -p "$PREFIX/dri" "$PREFIX/gbm"
	cp -f "$SRC/mesa/libdril_dri.so"     "$PREFIX/dri/libdril_dri.so"
	cp -f "$SRC/mesa/dri_gbm.so"         "$PREFIX/gbm/dri_gbm.so"
	cp -f "$SRC/mesa/libgallium-25.0.7.so" "$PREFIX/libgallium-25.0.7.so"
	chmod 755 "$PREFIX/libgallium-25.0.7.so"
	chmod 644 "$PREFIX/dri/libdril_dri.so" "$PREFIX/gbm/dri_gbm.so"
	mkdir -p "$(dirname "$CONF")"
	cat > "$CONF" <<'ENV'
[Service]
Environment=GALLIUM_DRIVER=zink
Environment=GBM_BACKEND=dri
Environment=GBM_BACKENDS_PATH=/opt/vfl/mesa/gbm
Environment=LIBGL_DRIVERS_PATH=/opt/vfl/mesa/dri
Environment=LD_LIBRARY_PATH=/opt/vfl/mesa
ENV
	systemctl daemon-reload 2>/dev/null || true
	echo "[vfl-mesa] 已激活独立前缀驱动 $PREFIX（系统库未改动）"
	;;
deactivate)
	rm -f "$CONF"
	systemctl daemon-reload 2>/dev/null || true
	echo "[vfl-mesa] 已停用，恢复系统原版 Mesa（可切换 MobileGL）"
	;;
status)
	if grep -q GBM_BACKENDS_PATH "$CONF" 2>/dev/null; then
		echo "active: vfl-patched-mesa ($PREFIX)"
	else
		echo "active: system mesa / other"
	fi
	;;
*) echo "用法: $0 {activate|deactivate|status}" >&2; exit 2 ;;
esac
