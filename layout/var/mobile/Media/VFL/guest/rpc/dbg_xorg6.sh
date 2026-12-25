#!/bin/sh
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
Xorg :0 -logverbose 7 -logfile /tmp/xorgz6.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/xorgz6.out 2>&1 &
XPID=$!
sleep 10
echo "alive=$(kill -0 $XPID 2>/dev/null && echo yes || echo no)"
kill $XPID 2>/dev/null
sleep 1
tail -12 /tmp/xorgz6.out
