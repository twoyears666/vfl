#!/bin/sh
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
gdb -batch \
  -ex "set pagination off" \
  -ex run \
  -ex "bt 8" \
  -ex "info sharedlibrary" \
  -ex "info registers x0 x1 x2 x3 x8" \
  --args /usr/lib/xorg/Xorg :0 -logverbose 7 -logfile /tmp/xorgz10.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/gdb10.out 2>&1
echo GDB_DONE
