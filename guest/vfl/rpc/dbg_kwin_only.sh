#!/bin/sh
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
Xorg :0 -auth /tmp/xauth_kwin -logfile /tmp/xorg_kwin.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/xorg_kwin.out 2>&1 &
XPID=$!
sleep 8
xauth -f /tmp/xauth_kwin add :0 . $(openssl rand -hex 16) 2>/dev/null || true
su - test -c "DISPLAY=:0 XAUTHORITY=/tmp/xauth_kwin GALLIUM_DRIVER=zink VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json kwin_x11 --replace" > /tmp/kwin.out 2>&1 &
KPID=$!
sleep 18
echo "XORG:"; grep -iE 'glamor X acceleration|Failed to create GL' /tmp/xorg_kwin.log | tail -2
echo "KWIN:"; tail -4 /tmp/kwin.out | cut -c1-140
echo KWIN_ONLY_DONE
