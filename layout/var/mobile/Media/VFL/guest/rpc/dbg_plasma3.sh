#!/bin/sh
echo test1234 | sudo -S sh -c 'GALLIUM_DRIVER=zink VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json Xorg :1 -ac -noreset -nolisten tcp -seat seat0 vt3 > /tmp/xorg_root1.log 2>&1 &'
sleep 8
{
echo "=== xorg log ==="
echo test1234 | sudo -S tail -4 /tmp/xorg_root1.log
echo "=== xorg proc ==="
pgrep -a Xorg | head -3
} > /tmp/plasma3.res 2>&1
DISPLAY=:1 dbus-run-session -- startplasma-x11 > /tmp/plasma3.log 2>&1 &
sleep 32
{
echo "=== kwin ==="
pgrep -f kwin_x11 | head -2
pgrep -f kwin_wayland | head -2
echo "=== plasmashell ==="
pgrep -f plasmashell | head -2
echo "=== plasma log ==="
tail -12 /tmp/plasma3.log
} >> /tmp/plasma3.res 2>&1
echo PLASMA3_DONE
