#!/bin/sh
P=$(pgrep -f kwin_x11 | head -1)
echo "kwin=$P"
tr '\0' '\n' < /proc/$P/environ | grep -E 'DISPLAY|XAUTHORITY|GALLIUM'
A=$(tr '\0' '\n' < /proc/$P/environ | sed -n 's/^XAUTHORITY=//p')
ls -l "$A" 2>&1
ls -l /run/sddm/ 2>&1 | head -4
ls -l /run/user/1000/ 2>&1 | head -6
ls -l /tmp/xauth* 2>&1 | head -4
echo AUTH_DONE
