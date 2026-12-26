#!/bin/sh
pkill -f '/usr/lib/xorg/Xorg' 2>/dev/null || true
sleep 2
rm -f /tmp/.X0-lock
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
Xorg :0 -ac -logfile /tmp/xorg_layer.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/xorg_layer.out 2>&1 &
XPID=$!
sleep 8
echo "XORG:"; grep -iE 'glamor X acceleration|Failed to create GL' /tmp/xorg_layer.log | tail -2
DISPLAY=:0 timeout 8 glxinfo -B 2>&1 | grep -E 'direct rendering|Device:' | head -2
echo STAGE_XORG_DONE
