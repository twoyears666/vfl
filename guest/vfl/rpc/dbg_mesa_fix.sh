#!/bin/sh
set -e
rm -f /usr/lib/aarch64-linux-gnu/dri_gbm.so
echo test1234 | sudo -S DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --reinstall libegl-mesa0 libglx-mesa0 libgbm1 2>&1 | tail -3
echo "dri driver:"
ls -l /usr/lib/aarch64-linux-gnu/dri/libdril_dri.so
echo test1234 | sudo -S systemctl restart sddm
sleep 20
echo "ADD_FB_FAIL=$(grep -c 'failed to add fb' /var/log/Xorg.0.log)"
grep -iE 'glamor X acceleration|glamor initialization|eglGetDisplay|using initial mode' /var/log/Xorg.0.log | tail -4
echo MESA_FIX_DONE
