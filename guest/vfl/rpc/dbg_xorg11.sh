#!/bin/sh
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
gdb -batch \
  -ex "set pagination off" \
  -ex run \
  -ex "bt 6" \
  -ex "frame 1" \
  -ex "x/16i \$pc-32" \
  -ex "info registers x0 x1 x2 x3 x4 x5 x6 x7 x8 x9" \
  -ex "frame 2" \
  -ex "x/12i \$pc-24" \
  --args /usr/lib/xorg/Xorg :0 -logverbose 7 -logfile /tmp/xorgz11.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/gdb11.out 2>&1
echo GDB11_DONE
