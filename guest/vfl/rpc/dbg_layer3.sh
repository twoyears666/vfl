#!/bin/sh
su - test -c "DISPLAY=:0 GALLIUM_DRIVER=zink MESA_LOADER_DRIVER_OVERRIDE=zink VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json plasmashell --no-respawn" > /tmp/plasma_layer.out 2>&1 &
PPID_SH=$!
sleep 20
echo "PLASMA_PROCS:"; pgrep -af plasmashell | head -3
echo "PLASMA_OUT:"; tail -6 /tmp/plasma_layer.out | cut -c1-140
echo STAGE_PLASMA_DONE
