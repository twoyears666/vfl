#!/bin/sh
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
Xorg :0 -logfile /tmp/xorgsingle.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/xorgsingle.out 2>&1 &
XPID=$!
sleep 8
grep -iE 'glamor X acceleration|Failed to create GL' /tmp/xorgsingle.log | tail -2
AUTH=$(grep -ao 'XAUTHORITY=[^ ]*' /proc/$XPID/environ 2>/dev/null | head -1 | cut -d= -f2)
echo "AUTH=$AUTH"
DISPLAY=:0 XAUTHORITY=$AUTH timeout 10 glxinfo -B 2>&1 | tail -4
DISPLAY=:0 XAUTHORITY=$AUTH timeout 10 glxgears 2>&1 | grep -a frames | tail -2
kill $XPID 2>/dev/null
sleep 1
echo SINGLE_XORG_DONE
