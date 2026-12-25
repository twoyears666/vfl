#!/bin/sh
export GALLIUM_DRIVER=zink
export MESA_LOADER_DRIVER_OVERRIDE=zink
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
export EGL_LOG_LEVEL=debug
export LIBGL_DEBUG=verbose
export MESA_DEBUG=1
timeout 9 Xorg :0 -logfile /tmp/xorg_egl.log -nolisten tcp -noreset -seat seat0 vt2 > /tmp/xorg_egl.out 2>&1
echo "RC=$?"
tail -25 /tmp/xorg_egl.out | cut -c1-160
