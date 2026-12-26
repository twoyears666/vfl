#!/bin/sh
cd /home/test/vk2
export GALLIUM_DRIVER=zink
export LD_LIBRARY_PATH=/home/test/vk2:/home/test/mesa-25.0.7/build/src/gallium/targets/osmesa
export VK_ICD_FILENAMES=/home/test/vk2/vfl_icd.json
timeout 20 ./osmesa_smoke 2>&1 | tail -4
echo "ONE_SHOT_RC=$?"
