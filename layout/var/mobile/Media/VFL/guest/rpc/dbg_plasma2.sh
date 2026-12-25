#!/bin/sh
export GALLIUM_DRIVER=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
echo test1234 | sudo -S sh -c 'GALLIUM_DRIVER=zink VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json Xorg :1 -ac -noreset -nolisten tcp -seat seat0 vt3 > /tmp/xorg1.log 2>&1 &'
sleep 8
DISPLAY=:1 dbus-run-session -- startplasma-x11 > /tmp/plasma1.log 2>&1 &
sleep 32
{
echo "=== kwin ==="
pgrep -f kwin_x11 | head -2
pgrep -f kwin_wayland | head -2
echo "=== plasmashell ==="
pgrep -f plasmashell | head -2
echo "=== plasma log ==="
tail -10 /tmp/plasma1.log
echo "=== xorg ==="
grep -i "glamor X acceleration" /tmp/xorg1.log | tail -1
} > /tmp/plasma1.res 2>&1
echo PLASMA2_DONE
