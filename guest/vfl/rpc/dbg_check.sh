#!/bin/sh
echo "=== kwin env ==="
tr '\0' '\n' < /proc/$(pgrep -f kwin_x11 | head -1)/environ 2>/dev/null | grep -E 'DISPLAY|XAUTHORITY|GALLIUM' | head -4
echo "=== xorg glamor ==="
grep -i 'glamor X acceleration' /var/log/Xorg.*.log 2>/dev/null | tail -2
echo "=== glxinfo as test ==="
D=$(tr '\0' '\n' < /proc/$(pgrep -f kwin_x11 | head -1)/environ 2>/dev/null | sed -n 's/^DISPLAY=//p')
A=$(tr '\0' '\n' < /proc/$(pgrep -f kwin_x11 | head -1)/environ 2>/dev/null | sed -n 's/^XAUTHORITY=//p')
echo "D=$D A=$A"
DISPLAY=$D XAUTHORITY=$A timeout 8 glxinfo -B 2>&1 | head -8
echo "=== glxgears ==="
DISPLAY=$D XAUTHORITY=$A timeout 8 stdbuf -oL -eL glxgears 2>&1 | grep -aE 'frames|Running' | tail -3
echo "=== procs ==="
pgrep -af 'kwin_x11|plasmashell' | head -4
echo CHECK_DONE
