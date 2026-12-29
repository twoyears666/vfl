#!/bin/sh
set -e
cd /home/test/mesa-25.0.7
python3 - <<'PY'
p='src/gbm/backends/dri/gbm_dri.c'
s=open(p).read()
if '#include <xf86drm.h>' not in s:
    s=s.replace('#include "gbm_driint.h"','#include <xf86drm.h>\n#include "gbm_driint.h"',1)
old='''    } else {
       assert(plane == 0);
       dri2_query_image(bo->image, __DRI_IMAGE_ATTRIB_HANDLE, &ret.s32);
    }
    return ret;'''
new='''    } else {
       assert(plane == 0);
       dri2_query_image(bo->image, __DRI_IMAGE_ATTRIB_HANDLE, &ret.s32);
       if (ret.s32 < 0) {
          /* zink DRI 不提供 KMS GEM handle；改从 prime fd 转换 */
          int fd = -1;
          if (dri2_query_image(bo->image, __DRI_IMAGE_ATTRIB_FD, &fd) && fd >= 0) {
             if (drmPrimeFDToHandle(dri->base.fd, fd, &ret.s32) != 0)
                ret.s32 = -1;
             close(fd);
          }
       }
    }
    return ret;'''
if old in s:
    s=s.replace(old,new,1)
    open(p,'w').write(s)
    print('patched gbm_dri.c')
else:
    print('gbm_dri.c already patched or pattern changed')
PY
ninja -C build-dri -j4 src/gbm/backends/dri/dri_gbm.so 2>&1 | tail -5
cp -f build-dri/src/gbm/backends/dri/dri_gbm.so /usr/lib/aarch64-linux-gnu/gbm/dri_gbm.so
echo "installed dri_gbm.so"
echo test1234 | sudo -S sh -c 'rm -f /tmp/addfb.log; systemctl restart sddm'
sleep 20
echo test1234 | sudo -S sh -c 'head -4 /tmp/addfb.log; echo ---; echo ADD_FB=$(grep -c "failed to add fb" /var/log/Xorg.0.log); grep -iE "glamor X acceleration|using initial mode" /var/log/Xorg.0.log | tail -2'
echo GBM_PATCH_DONE
