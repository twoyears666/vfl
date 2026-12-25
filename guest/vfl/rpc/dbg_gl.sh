#!/bin/sh
P=$(pgrep -f kwin_x11 | head -1)
A=$(tr '\0' '\n' < /proc/$P/environ | sed -n 's/^XAUTHORITY=//p')
D=$(tr '\0' '\n' < /proc/$P/environ | sed -n 's/^DISPLAY=//p')
echo "D=$D A=$A"
DISPLAY=$D XAUTHORITY=$A timeout 8 stdbuf -oL -eL glxinfo -B > /tmp/gi.out 2>&1
echo "glxinfo rc=$?"
head -9 /tmp/gi.out
DISPLAY=$D XAUTHORITY=$A timeout 9 stdbuf -oL -eL glxgears > /tmp/gg.out 2>&1
echo "glxgears rc=$?"
grep -aE 'frames|Running' /tmp/gg.out | tail -3
echo GL_DONE
