#!/bin/sh
set -e
B=/home/test/mesa-25.0.7/build-dri
echo "=== patched source check ==="
grep -n -A2 'zink_internal_create_screen(config' /home/test/mesa-25.0.7/src/gallium/drivers/zink/zink_screen.c | head -5
echo "=== new dri driver ==="
find $B -name 'zink_dri.so' -o -name 'libdril_dri.so' | head -5
