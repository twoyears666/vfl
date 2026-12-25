#!/bin/sh
P=$(pgrep -f kwin_x11 | head -1)
A=$(tr '\0' '\n' < /proc/$P/environ | sed -n 's/^XAUTHORITY=//p')
D=$(tr '\0' '\n' < /proc/$P/environ | sed -n 's/^DISPLAY=//p')
echo "pid=$P D=$D A=$A"
ls -l "$A" 2>&1
DISPLAY=$D XAUTHORITY=$A timeout 8 stdbuf -oL -eL glxinfo -B > /tmp/glxinfo.out 2>&1; echo "glxinfo rc=$?"
head -8 /tmp/glxinfo.out
DISPLAY=$D XAUTHORITY=$A timeout 8 stdbuf -oL -eL glxgears > /tmp/glxgears.out 2>&1; echo "glxgears rc=$?"
grep -aE 'frames|Running' /tmp/glxgears.out | tail -3
echo "=== xorg logs ==="
ls -l /var/log/Xorg*.log 2>/dev/null
grep -ai 'glamor X acceleration' /var/log/Xorg*.log 2>/dev/null | tail -2
echo CHECK2_DONE
