#!/bin/sh
echo test1234 | sudo -S systemctl stop sddm
sleep 2
export GALLIUM_DRIVER=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
Xorg :1 -ac -noreset -nolisten tcp -seat seat0 vt3 > /tmp/xorg1.log 2>&1 &
sleep 6
DISPLAY=:1 dbus-run-session -- startplasma-x11 > /tmp/plasma1.log 2>&1 &
sleep 28
{
echo "=== kwin ==="
pgrep -a kwin_x11 | head -2
pgrep -a kwin_wayland | head -2
echo "=== plasmashell ==="
pgrep -a plasmashell | head -2
echo "=== plasma log ==="
tail -8 /tmp/plasma1.log
echo "=== xorg ==="
grep -i "glamor X acceleration" /tmp/xorg1.log | tail -1
} > /tmp/plasma1.res 2>&1
echo PLASMA_TEST_DONE
