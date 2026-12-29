#!/bin/sh
cat > /etc/X11/xorg.conf.d/10-vfl-shadow.conf <<'EOF'
Section "Device"
Identifier "vfl"
Driver "modesetting"
Option "ShadowFB" "true"
EndSection
EOF
systemctl daemon-reload
systemctl restart sddm
sleep 20
grep -iE "ShadowFB|glamor" /var/log/Xorg.0.log | tail -3
sh /tmp/dbg_pix.sh
