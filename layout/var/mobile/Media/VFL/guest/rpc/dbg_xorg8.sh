#!/bin/sh
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
timeout 10 Xorg :0 -logverbose 7 -logfile /tmp/xorgz8.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/xorgz8.out 2>&1
echo "XORG_RC=$?"
grep -iE 'MESA|Vulkan Loader|glamor|Fatal|glamor X acceleration' /tmp/xorgz8.out | tail -8
