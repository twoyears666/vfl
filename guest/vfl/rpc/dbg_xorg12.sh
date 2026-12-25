#!/bin/sh
export GALLIUM_DRIVER=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
Xorg :0 -logfile /tmp/xorgz12.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/xorgz12.out 2>&1 &
XPID=$!
sleep 8
{
echo "=== glxinfo ==="
DISPLAY=:0 glxinfo -B 2>&1 | head -14
echo "=== glxgears ==="
DISPLAY=:0 timeout 6 glxgears 2>&1 | tail -4
} > /tmp/xorg12.res 2>&1
kill $XPID 2>/dev/null
sleep 1
echo XORG12_DONE
