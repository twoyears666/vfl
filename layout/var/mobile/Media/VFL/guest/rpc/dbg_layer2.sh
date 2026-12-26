#!/bin/sh
su - test -c "DISPLAY=:0 GALLIUM_DRIVER=zink MESA_LOADER_DRIVER_OVERRIDE=zink VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json kwin_x11 --replace" > /tmp/kwin_layer.out 2>&1 &
KPID=$!
sleep 18
echo "KWIN_PROCS:"; pgrep -af kwin_x11 | head -3
echo "KWIN_OUT:"; tail -5 /tmp/kwin_layer.out | cut -c1-140
echo STAGE_KWIN_DONE
