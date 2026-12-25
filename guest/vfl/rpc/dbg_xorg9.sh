#!/bin/sh
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
gdb -batch -ex run -ex "bt 10" --args /usr/lib/xorg/Xorg :0 -logverbose 7 -logfile /tmp/xorgz9.log -nolisten tcp -noreset -seat seat0 vt2 2>&1 | tail -25
