#!/bin/sh
export GALLIUM_DRIVER=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
Xorg :0 -logfile /tmp/xorgz13.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/xorgz13.out 2>&1 &
XPID=$!
sleep 8
{
echo "=== glxgears 8s ==="
DISPLAY=:0 timeout 9 stdbuf -oL -eL glxgears 2>&1 | grep -aE "frames|Running|error|ERROR" | tail -4
echo "=== xorg alive ==="
kill -0 $XPID 2>/dev/null && echo yes || echo no
} > /tmp/xorg13.res 2>&1
kill $XPID 2>/dev/null
sleep 1
echo XORG13_DONE
