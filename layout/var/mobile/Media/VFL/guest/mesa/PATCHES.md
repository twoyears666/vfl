# VFL patched Mesa driver (25.0.7, arm64)

预编译驱动包，解决 virtio-gpu KMS 扫描输出不接受 zink GEM handle（`drmModeAddFB -22`）的问题。
以独立前缀 `/opt/vfl/mesa` 安装，通过 `GBM_BACKENDS_PATH` /
`LIBGL_DRIVERS_PATH` / `LD_LIBRARY_PATH` 激活，**不覆盖任何系统 Mesa 库**。
`bin/vfl-mesa-driver.sh activate` 启用，`deactivate` 停用回到系统原版。

## 两处源码补丁（Mesa 25.0.7）

1. `src/gallium/drivers/zink/zink_screen.c` — `zink_create_screen()`：
   `ret->drm_fd = -1;` 改为 `ret->drm_fd = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);`
   （DRI 路径原本不打开 DRM fd，导致 `drmPrimeFDToHandle` 必然失败）

2. `src/gbm/backends/dri/gbm_dri.c` — `gbm_dri_bo_get_handle_for_plane()`：
   当 `__DRI_IMAGE_ATTRIB_HANDLE` 返回 -1 时，查询 `__DRI_IMAGE_ATTRIB_FD`
   取得 guest ICD 导出的 dumb prime fd，再用 `drmPrimeFDToHandle(dri->base.fd, fd, &ret.s32)`
   转成合法 GEM handle。

## 重建方式（如需针对其它 Mesa 版本重做）

```sh
meson setup build-dri -Dgallium-drivers=zink -Dvulkan-drivers= \
  -Dglx=dri -Degl=enabled -Dgbm=enabled -Dplatforms=x11 \
  -Dosmesa=false -Dbuildtype=release -Dshared-glapi=enabled
ninja -C build-dri -j4
# 产物：src/gallium/targets/dril/libdril_dri.so
#       src/gbm/backends/dri/dri_gbm.so
#       src/gallium/targets/dri/libgallium-25.0.7.so
```

## 与 MobileGL 切换共存

`vfl-mesa-driver.sh` 只写 `/opt/vfl/mesa/` 和 sddm 的 `10-vfl-gpu.conf` 环境变量，
系统 `/usr/lib/aarch64-linux-gnu/` 下一个文件都不改，因此不会与系统 Mesa、
libEGL/libGLX、MobileGL 或 apt 升级产生 ABI 冲突。

切换到 MobileGL：
```sh
vfl-mesa-driver deactivate     # 删除 sddm drop-in，恢复系统默认 Mesa/GL 环境
```
切回 VFL：`vfl-mesa-driver activate`。两条命令都幂等，可反复切换。
