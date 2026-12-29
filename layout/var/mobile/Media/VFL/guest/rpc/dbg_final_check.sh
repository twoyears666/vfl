#!/bin/sh
echo test1234 | sudo -S rm -f /etc/X11/xorg.conf.d/10-vfl-shadow.conf
echo test1234 | sudo -S sed -i s/GALLIUM_DRIVER=llvmpipe/GALLIUM_DRIVER=zink/ /etc/systemd/system/sddm.service.d/10-vfl-gpu.conf
echo test1234 | sudo -S sh -c 'grep Environment /etc/systemd/system/sddm.service.d/10-vfl-gpu.conf; systemctl daemon-reload; systemctl restart sddm'
sleep 20
echo test1234 | sudo -S sh -c 'echo ADD_FB=$(grep -c "failed to add fb" /var/log/Xorg.0.log); grep -iE "glamor X acceleration|glamor initialization|using initial mode|failed to set mode" /var/log/Xorg.0.log | tail -4; cat /sys/class/tty/tty0/active; A=$(ls /run/sddm/xauth_*|head -1); DISPLAY=:0 XAUTHORITY=$A glxinfo -B 2>&1 | grep -E "direct rendering|Device:"'
echo FINAL_CHECK_DONE
