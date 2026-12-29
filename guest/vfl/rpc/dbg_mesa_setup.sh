#!/bin/sh
set -e
echo "=== apt deps ==="
echo test1234 | sudo -S apt-get update -qq 2>&1 | tail -2
echo test1234 | sudo -S DEBIAN_FRONTEND=noninteractive apt-get install -y -qq libgbm-dev libx11-dev libxext-dev libglvnd-dev libx11-xcb-dev libxcb-randr0-dev libxcb-shm0-dev libxcb-xfixes0-dev libxcb-present-dev libxcb-sync-dev libxcb-dri3-dev libxcb-dri2-0-dev libxcb-glx0-dev libxfixes-dev libxdamage-dev libxrender-dev libxshmfence-dev libxxf86vm-dev libxrandr-dev libxcursor-dev libxi-dev libxpresent-dev 2>&1 | tail -5
echo "=== patch zink_screen.c ==="
cd /home/test/mesa-25.0.7
python3 - <<'PY'
p='src/gallium/drivers/zink/zink_screen.c'
s=open(p).read()
old='''   struct zink_screen *ret = zink_internal_create_screen(config, -1, -1, 0);
   if (ret) {
      ret->drm_fd = -1;
   }'''
new='''   struct zink_screen *ret = zink_internal_create_screen(config, -1, -1, 0);
   if (ret) {
      ret->drm_fd = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
   }'''
if old in s:
    open(p,'w').write(s.replace(old,new,1))
    print('patched zink_screen.c')
else:
    print('already patched')

print('patched zink_screen.c')
PY
echo "=== meson setup ==="
rm -rf build-dri
meson setup build-dri -Dgallium-drivers=zink -Dvulkan-drivers= -Dglx=dri -Degl=enabled \
  -Dgbm=enabled -Dplatforms=x11 -Dosmesa=false -Dbuildtype=release -Dshared-glapi=enabled 2>&1 | tail -20
echo MESA_SETUP_DONE
