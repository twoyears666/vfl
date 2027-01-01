#!/bin/bash
# SPDX-License-Identifier: MIT
# 交叉编译「宿主侧 zink」：Mesa OSMesa target + zink gallium 驱动（arm64e iOS），
# Vulkan 加载指向设备上的 MoltenVK.framework（MoltenVK -> Metal）。
# 全部运行在宿主侧，guest 不需要任何自定义 Linux 库。
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="${BUILD:-$ROOT/.host-zink-build}"
mkdir -p "$BUILD"

MESA_VER="mesa-25.0.7"
if [ ! -d "$BUILD/mesa" ]; then
  git clone --depth 1 --branch "$MESA_VER" https://gitlab.freedesktop.org/mesa/mesa.git "$BUILD/mesa"
fi
cd "$BUILD/mesa"

# 1) 获取 MoltenVK iOS SDK 头文件（与仓库使用的 MoltenVK 版本兼容）
if [ ! -f "$BUILD/mvk-sdk/include/MoltenVK/mvk_vulkan.h" ]; then
  rm -rf "$BUILD/mvk-tar" "$BUILD/mvk-sdk"
  mkdir -p "$BUILD/mvk-tar" "$BUILD/mvk-sdk/include"
  curl -fL --retry 3 "https://github.com/KhronosGroup/MoltenVK/releases/download/v1.4.2/MoltenVK-ios.tar" \
    -o "$BUILD/moltenvk-ios.tar"
  tar -xf "$BUILD/moltenvk-ios.tar" -C "$BUILD/mvk-tar"
  MVK_H="$(find "$BUILD/mvk-tar" -name mvk_vulkan.h | head -1)"
  VK_H="$(find "$BUILD/mvk-tar" -path '*/vulkan/vulkan_core.h' | head -1)"
  [ -n "$MVK_H" ] && [ -n "$VK_H" ] || { echo "MoltenVK 头文件未找到"; exit 1; }
  MVK_SUB="$(dirname "$MVK_H")"       # .../MoltenVK
  cd "$BUILD/mvk-sdk/include"
  ln -sfn "$MVK_SUB" MoltenVK
  cd "$BUILD/mesa"
fi

# 2) 补丁：OSMesa target 链接并启用 zink（GALLIUM_ZINK 宏驱动 inline_sw_helper 走 zink_create_screen）
python3 - <<'PYEOF'
p = 'src/gallium/targets/osmesa/meson.build'
s = open(p).read()
if 'driver_zink' not in s:
    anchor = 'driver_swrast, idep_mesautil,'
    assert anchor in s, 'osmesa deps anchor missing'
    s = s.replace(anchor, 'driver_swrast, driver_zink, idep_mesautil,', 1)
# darwin/Metal 下 zink 是 Objective-C 编译，链接时需要系统框架
if "'-framework', 'IOSurface'" not in s:
    old = "  link_args : [ld_args_gc_sections, osmesa_link_args],"
    assert old in s, 'osmesa link_args anchor missing'
    new = "  link_args : [ld_args_gc_sections, osmesa_link_args, '-framework', 'Foundation', '-framework', 'IOSurface', '-framework', 'QuartzCore', '-framework', 'Metal', '-framework', 'CoreGraphics'],"
    s = s.replace(old, new, 1)
open(p, 'w').write(s)

# 在 osmesa_target.c 顶部直接引入 zink_create_screen 声明（不修改 inline_sw_helper.h 的保护域）
p3 = 'src/gallium/targets/osmesa/osmesa_target.c'
s3 = open(p3).read()
if '#include "zink/zink_public.h"' not in s3:
    a3 = '#include "target-helpers/inline_sw_helper.h"'
    assert a3 in s3, 'osmesa_target include anchor missing'
    s3 = s3.replace(a3, '#include <stdint.h>\n#include "zink/zink_public.h"\n\n' + a3, 1)
    # 宿主无 drirc 配置文件，xmlconfig 的两个查询符号用空实现提供默认选项
    s3 += '''
/* Host zink has no drirc; provide default option behavior without expat. */
void driParseConfigFiles(void *, const void *, int, const char *, const char *, const char *, const char *, uint32_t, const char *, uint32_t);
unsigned char driQueryOptionb(const void *, const char *);
int driQueryOptioni(const void *, const char *);
void driParseConfigFiles(void *cache, const void *info, int screenNum,
                         const char *driverName, const char *kernelDriverName,
                         const char *deviceName, const char *applicationName,
                         uint32_t applicationVersion, const char *engineName,
                         uint32_t engineVersion) {
   (void)cache; (void)info; (void)screenNum; (void)driverName;
   (void)kernelDriverName; (void)deviceName; (void)applicationName;
   (void)applicationVersion; (void)engineName; (void)engineVersion;
}
unsigned char driQueryOptionb(const void *cache, const char *name) {
   (void)cache; (void)name; return 0;
}
int driQueryOptioni(const void *cache, const char *name) {
   (void)cache; (void)name; return 0;
}
'''
    open(p3, 'w').write(s3)

p2 = 'src/gallium/drivers/zink/zink_screen.c'
s2 = open(p2).read()
old_vk = '#define VK_LIBNAME "libvulkan.1.dylib"'
new_vk = '#define VK_LIBNAME "/var/jb/var/mobile/Media/VFL/gpu/MoltenVK.framework/MoltenVK"'
assert old_vk in s2 or new_vk in s2, 'VK_LIBNAME anchor missing'
s2 = s2.replace(old_vk, new_vk, 1)
open(p2, 'w').write(s2)
print('Mesa host zink patches applied')
PYEOF

# 3) Meson cross file（iOS arm64e，与 build-gpu-libs.sh 相同体系）
SDK="$(xcrun --sdk iphoneos --show-sdk-path)"
MVK_INC="$BUILD/mvk-sdk/include"
cat > "$BUILD/cross-arm64e.ini" <<CROSS
[binaries]
c = ['xcrun', '--sdk', 'iphoneos', 'clang']
cpp = ['xcrun', '--sdk', 'iphoneos', 'clang++']
ar = ['xcrun', '--sdk', 'iphoneos', 'ar']
strip = ['xcrun', '--sdk', 'iphoneos', 'strip']
objc = ['xcrun', '--sdk', 'iphoneos', 'clang']
objcpp = ['xcrun', '--sdk', 'iphoneos', 'clang++']
pkgconfig = 'pkg-config'

[properties]
needs_exe_wrapper = true

[host_machine]
system = 'darwin'
kernel = 'xnu'
subsystem = 'ios'
cpu_family = 'aarch64'
cpu = 'arm64e'
endian = 'little'

[built-in options]
werror = false
c_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0', '-Wno-error', '-DVK_USE_PLATFORM_METAL_EXT', '-DVK_USE_PLATFORM_IOS_MVK', '-DVK_USE_PLATFORM_MACOS_MVK']
cpp_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0', '-Wno-error', '-DVK_USE_PLATFORM_METAL_EXT', '-DVK_USE_PLATFORM_IOS_MVK', '-DVK_USE_PLATFORM_MACOS_MVK']
c_link_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0']
cpp_link_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0']
objc_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0', '-Wno-error', '-DVK_USE_PLATFORM_METAL_EXT', '-DVK_USE_PLATFORM_IOS_MVK', '-DVK_USE_PLATFORM_MACOS_MVK']
objcpp_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0', '-Wno-error', '-DVK_USE_PLATFORM_METAL_EXT', '-DVK_USE_PLATFORM_IOS_MVK', '-DVK_USE_PLATFORM_MACOS_MVK']
objc_link_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0']
objcpp_link_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0']
CROSS

rm -rf out-hostzink
meson setup out-hostzink --cross-file "$BUILD/cross-arm64e.ini" \
  --prefix "$BUILD/install" --libdir lib --buildtype release \
  -Dosmesa=true -Dgallium-drivers=zink,softpipe -Dllvm=disabled -Ddraw-use-llvm=false \
  -Dplatforms= -Dglx=disabled -Degl=enabled -Degl-native-platform=surfaceless -Dgles1=disabled -Dgles2=enabled -Dgbm=disabled -Dglvnd=disabled \
  -Dshared-glapi=enabled -Dmoltenvk-dir="$BUILD/mvk-sdk" -Dvulkan-drivers= \
  -Dxmlconfig=disabled -Dexpat=disabled -Dexpat=disabled -Dzlib=disabled -Dzstd=disabled \
  -Dvalgrind=disabled -Dshader-cache=disabled -Dbuild-tests=false \
  -Dgallium-va=disabled -Dgallium-vdpau=disabled -Dgallium-nine=false \
  -Dgallium-opencl=disabled -Dgallium-rusticl=false

meson compile -C out-hostzink -j "$(sysctl -n hw.ncpu)" src/gallium/targets/osmesa/libOSMesa.8.dylib || \
  meson compile -C out-hostzink -j "$(sysctl -n hw.ncpu)"

mkdir -p "$ROOT/artifacts-host-zink"
find out-hostzink -name 'libOSMesa*.dylib' -o -name 'libEGL*.dylib' -o -name 'libGLESv2*.dylib' | while read -r f; do cp "$f" "$ROOT/artifacts-host-zink/"; done
ls -lh "$ROOT/artifacts-host-zink/"
ROOT="$ROOT" python3 - <<'PYEOF'
import struct, glob, subprocess, os
files = [f for f in glob.glob(os.environ['ROOT'] + '/artifacts-host-zink/libOSMesa*.dylib')]
assert files, 'libOSMesa dylib not produced'
for f in files:
    d = open(f, 'rb').read(16)
    magic, cpu, sub = struct.unpack('<III', d[:12])
    assert magic == 0xfeedfacf and cpu == 0x100000c and (sub & 0xffffff) == 2, f'bad arch in {f}: {hex(sub)}'
    out = subprocess.check_output(['nm', '-gU', f]).decode()
    assert '_OSMesaCreateContext' in out and '_OSMesaGetProcAddress' in out and '_OSMesaMakeCurrent' in out
    print('verified arm64e OSMesa+zink dylib:', f)
PYEOF
