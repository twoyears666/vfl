#!/bin/sh
set -e
cd /home/test/mesa-25.0.7
# 1) OSMesa target 链接 zink 而非 swrast
sed -i 's/driver_swrast, idep_mesautil/driver_zink, idep_mesautil/' src/gallium/targets/osmesa/meson.build
# 2) 去掉 osmesa 必须 swrast 的检查
sed -i 's/^  if not with_gallium_swrast/  if false and not with_gallium_swrast/' meson.build
# 3) 禁用 dmabuf（iOS/zink 无 dma-buf）
sed -i 's/^#ifdef HAVE_LIBDRM/#if 0 \/\* VFL: no dmabuf on iOS host \*\//' src/gallium/drivers/zink/zink_bo.c
echo PATCH_OK
