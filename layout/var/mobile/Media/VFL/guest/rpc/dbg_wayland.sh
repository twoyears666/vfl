#!/bin/sh
systemctl stop sddm 2>/dev/null
sleep 3
export XDG_RUNTIME_DIR=/run/user/1000
mkdir -p $XDG_RUNTIME_DIR
chown test:test $XDG_RUNTIME_DIR
su - test -c "XDG_RUNTIME_DIR=/run/user/1000 GALLIUM_DRIVER=zink VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json timeout 20 kwin_wayland --xwayland --socket wayland-vfl --no-lockscreen > /tmp/kwin_wl.out 2>&1"
echo "RC=$?"
grep -aiE 'drm|egl|opengl|error|fail|gpu' /tmp/kwin_wl.out | head -15
echo WAYLAND_DONE
