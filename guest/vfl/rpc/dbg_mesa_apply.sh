#!/bin/sh
set -e
B=/home/test/mesa-25.0.7/build-dri
mkdir -p /opt/vfl/mesa-backup
cp -f "$B/src/gallium/targets/dril/libdril_dri.so" /usr/lib/aarch64-linux-gnu/dri/libdril_dri.so
echo "installed libdril_dri.so"
cp -f "$B/src/gbm/backends/dri/dri_gbm.so" /usr/lib/aarch64-linux-gnu/dri_gbm.so 2>/dev/null || true
cp -f "$B/src/egl/libEGL_mesa.so.0.0.0" /usr/lib/aarch64-linux-gnu/libEGL_mesa.so.0.0.0
cp -f "$B/src/glx/libGLX_mesa.so.0.0.0" /usr/lib/aarch64-linux-gnu/libGLX_mesa.so.0.0.0
echo "installed EGL/GLX"
sed -i s/GALLIUM_DRIVER=llvmpipe/GALLIUM_DRIVER=zink/ /etc/systemd/system/sddm.service.d/10-vfl-gpu.conf
systemctl daemon-reload
systemctl restart sddm
sleep 20
echo "ADD_FB_FAIL=$(grep -c 'failed to add fb' /var/log/Xorg.0.log)"
grep -iE 'glamor X acceleration|using initial mode|failed to set mode' /var/log/Xorg.0.log | tail -3
echo MESA_APPLY2_DONE
