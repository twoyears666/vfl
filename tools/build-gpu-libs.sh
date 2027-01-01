#!/bin/bash
# 在 CI (macOS + Xcode) 编译所有 GPU 加速库为 iOS arm64e。
# VMM 进程是 arm64e，必须用 arm64e 库（UTM 的 arm64 库 dlopen 失败已实测）。
set -euo pipefail
die() { echo "ERROR: $*" >&2; exit 1; }

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$ROOT/.gpu-build"
OUT="$ROOT/layout/var/mobile/Media/VFL/gpu"
mkdir -p "$BUILD" "$OUT"

echo "==> [1/3] 编译 MoltenVK (arm64e) - Vulkan→Metal"
git clone --depth 1 --recurse-submodules https://github.com/EternityQwQ/MoltenVK.git "$BUILD/MoltenVK" 2>/dev/null || true
cd "$BUILD/MoltenVK"
# 用源码版 SPIRV-Cross/Tools（预编译 xcframework 只有 arm64）。
SPIRV_SRC="$ROOT/.gpu-build/spirv"
CROSS_ARG=""
TOOLS_ARG=""
if [ -d "$SPIRV_SRC/SPIRV-Cross" ]; then
  CROSS_ARG="--spirv-cross-root $SPIRV_SRC/SPIRV-Cross"
fi
if [ -d "$SPIRV_SRC/SPIRV-Tools" ]; then
  TOOLS_ARG="--spirv-tools-root $SPIRV_SRC/SPIRV-Tools"
  # 传 --spirv-tools-root 时 fetchDependencies 跳过 build.zip 解压，
  # 必须先自己解压（它依赖的 .inc 在 build/ 下，ExternalDependencies 工程
  # 的 HEADER_SEARCH_PATHS 找 External/SPIRV-Tools/build）。
  unzip -o -q -d "$SPIRV_SRC/SPIRV-Tools" Templates/spirv-tools/build.zip
  rm -rf "$SPIRV_SRC/SPIRV-Tools/__MACOSX"
fi
# MoltenVKShaderConverter 的 HEADER_SEARCH_PATHS 指向它自己的 SPIRV-Tools/SPIRV-Cross
# 目录（仓库里是空的），把源码 symlink 进去。
if [ -d "$SPIRV_SRC/SPIRV-Tools" ]; then
  rm -rf MoltenVKShaderConverter/SPIRV-Tools
  ln -sfn "$SPIRV_SRC/SPIRV-Tools" MoltenVKShaderConverter/SPIRV-Tools
fi
if [ -d "$SPIRV_SRC/SPIRV-Cross" ]; then
  rm -rf MoltenVKShaderConverter/SPIRV-Cross
  ln -sfn "$SPIRV_SRC/SPIRV-Cross" MoltenVKShaderConverter/SPIRV-Cross
fi

# fetchDependencies 内部的 xcodebuild 不带 ARCHS，编出来是 arm64。
# 用 XCODE_XCCONFIG_FILE 给它的所有 target 注入 ARCHS=arm64e。
echo 'ARCHS = arm64e' > "$BUILD/arm64e.xcconfig"
echo 'ONLY_ACTIVE_ARCH = NO' >> "$BUILD/arm64e.xcconfig"
XCODE_XCCONFIG_FILE="$BUILD/arm64e.xcconfig" ./fetchDependencies --ios ${CROSS_ARG:-} ${TOOLS_ARG:-} || {
  echo "=== fetchDependencies 失败，dump dependenciesbuild.log ==="
  cat dependenciesbuild.log 2>/dev/null | tail -80
  exit 1
}

xcodebuild -project MoltenVKPackaging.xcodeproj \
  -scheme "MoltenVK Package (iOS only)" \
  -configuration Release -sdk iphoneos \
  ARCHS=arm64e VALID_ARCHS=arm64e ONLY_ACTIVE_ARCH=NO \
  CODE_SIGNING_ALLOWED=NO CODE_SIGNING_REQUIRED=NO \
  SYMROOT="$BUILD/mvk-out" build
MVK=$(find "$BUILD/mvk-out" -path "*Release-iphoneos*/MoltenVK.framework/MoltenVK" -print -quit)
[ -n "$MVK" ] || MVK=$(find "$BUILD/mvk-out" -name "libMoltenVK.dylib" -print -quit)
[ -n "$MVK" ] || die "MoltenVK 编译产物未找到"
mkdir -p "$OUT/MoltenVK.framework"
cp "$MVK" "$OUT/MoltenVK.framework/MoltenVK"
echo "==> MoltenVK 产物: $MVK"
python3 - "$OUT/MoltenVK.framework/MoltenVK" <<'PYEOF'
import struct, sys
d = open(sys.argv[1], 'rb').read(32)
print("cpusub =", hex(struct.unpack_from('<I', d, 8)[0]), "(0x80000002=arm64e)")
PYEOF

echo "==> [2/3] 编译 ANGLE (arm64e) - GLES→Vulkan"
# 强制重编标记：改这个数字让所有 CI 重编 ANGLE（产物不完整时）
ANGLE_BUILD_TAG="v2-full-ar"
if [ -f "$OUT/angle/.build-tag" ] && [ "$(cat "$OUT/angle/.build-tag")" = "$ANGLE_BUILD_TAG" ] \
   && [ -f "$BUILD/angle/out/ios-arm64/obj/libGLESv2_static/libGLESv2_autogen.o" ]; then
  echo "ANGLE 产物已存在（缓存），跳过编译"
else
cd "$BUILD"
if [ ! -d angle ]; then
  git clone --depth 1 --branch feat/ios-moltenvk-only-build https://github.com/aaaapai/angle.git angle
fi
cd angle
if [ ! -d depot_tools ]; then
  git clone --depth 1 https://chromium.googlesource.com/chromium/tools/depot_tools.git depot_tools
fi
export PATH="$PWD/depot_tools:$PATH"
if [ ! -f .gclient ]; then
  python3 scripts/bootstrap.py
fi
gclient sync --no-history --shallow --reset --force
if [ -f angle-patches.diff ]; then
  git apply --verbose angle-patches.diff || true
fi
bash scripts/gen_args.sh ios arm64 release ios-arm64
# GN 只支持 target_cpu=arm64；追加 -arch arm64e 让产物是含 arm64e slice 的 fat 二进制。
cat >> out/ios-arm64/args.gn <<'GNEOF'

# VFL: 关掉 ccache（CI 没装）
use_ccache = false
cc_wrapper = ""
c_wrapper = ""
GNEOF
# VFL: 让 iOS target toolchain 编 arm64e（VMM 进程是 arm64e）。
# 只改 toolchain 的 current_cpu，host 工具（x64）不受影响。
python3 - <<'PYEOF'
p = 'build/toolchain/ios/BUILD.gn'
s = open(p).read()
old = """ios_all_toolchains("ios_clang_arm64") {
  toolchain_args = {
    current_cpu = "arm64"
  }
}"""
new = """ios_all_toolchains("ios_clang_arm64") {
  toolchain_args = {
    current_cpu = "arm64e"
  }
}"""
if old in s:
    s = s.replace(old, new, 1)
    open(p, 'w').write(s)
    print("patched ios_clang_arm64 -> arm64e")
else:
    print("WARN: ios toolchain anchor not found")

PYEOF

# arm64e 时 Chromium 用 ld64 链接（lld 对 arm64e ptrauth 支持不全），
# 但静态库走 Xcode 的 libtool，读不了 LLVM24 生成的 .o（Unknown attribute kind 107）。
# 只把静态库打包改成 llvm-ar，链接保持 ld64。
python3 - <<'PYEOF'
p = 'build/toolchain/apple/toolchain.gni'
s = open(p).read()
old = """      if (!toolchain_uses_lld) {
        script = rebase_path("//build/toolchain/apple/filter_libtool.py",
                             root_build_dir)"""
new = """      if (false) {
        script = rebase_path("//build/toolchain/apple/filter_libtool.py",
                             root_build_dir)"""
if old in s:
    s = s.replace(old, new, 1)
    open(p, 'w').write(s)
    print("patched alink to use llvm-ar")
else:
    print("WARN: alink anchor not found")
PYEOF
python3 - <<'PYEOF'
p = '.gn'
s = open(p).read()
if 'expand_directory_allowlist' not in s:
    s += '\nexpand_directory_allowlist = [ "//build/modules/BUILD.gn" ]\n'
    open(p, 'w').write(s)
    print("added expand_directory_allowlist to .gn")
else:
    print("expand_directory_allowlist already present")
PYEOF
# 关掉 LTO：-flto=thin 产物是 LLVM24 bitcode（要 Chromium 的 lld 才能链接），
# 我们的 dylib 用 Xcode 工具链链接，必须用普通对象。
python3 - <<'PYEOF'
p = 'out/ios-arm64/args.gn'
s = open(p).read()
s = s.replace('  "-flto=thin",\n', '')
s = s.replace('use_lto = true', 'use_lto = false')
open(p, 'w').write(s)
print("LTO disabled in ANGLE args")
PYEOF
gn gen out/ios-arm64
autoninja -C out/ios-arm64 -j "$(sysctl -n hw.ncpu)"
# 显式构建 ANGLE 的 shared library 目标（libEGL/libGLESv2 framework），
# 默认 default 目标只构建 static 库，动态库要单独指定。
# 显式构建 framework 目标（iOS 上 angle_shared_library = framework）
autoninja -C out/ios-arm64 :libEGL :libGLESv2 -j "$(sysctl -n hw.ncpu)" || \
  echo "NOTE: framework 目标构建失败，检查上面错误"
echo "==> framework 产物:"
find out/ios-arm64 -name "*.framework" -o -name "libEGL" -o -name "libGLESv2" | head -10
echo "==> ANGLE 产物:"
find out/ios-arm64 -maxdepth 3 \( -name "libEGL*.dylib" -o -name "libGLESv2*.dylib" -o -name "libEGL*.a" -o -name "libGLESv2*.a" \) | head -10
fi

# 无论是否跳过编译，都把产物同步到 layout（缓存命中时 .o 在 .gpu-build 里）。
if [ -d "$BUILD/angle/out/ios-arm64" ]; then
  mkdir -p "$OUT/angle"
  # 只拷贝最终 dylib（自包含 libGLESv2 + dispatch libEGL），不再拷 .a/.o。
  # VMM hook 直接 dlopen libGLESv2，静态库对运行时无用。
  find "$BUILD/angle/out/ios-arm64" -maxdepth 1 \
    \( -name "libEGL.dylib" -o -name "libGLESv2.dylib" \) \
    -exec cp {} "$OUT/angle/" \;
  echo "$ANGLE_BUILD_TAG" > "$OUT/angle/.build-tag"
  echo "ANGLE copied: $(find "$OUT/angle" -name '*.dylib' | wc -l) dylibs"
fi

echo "==> [3/4] 编译 epoxy (arm64e)"
cd "$BUILD"
if [ ! -d epoxy ]; then
  git clone https://github.com/utmapp/libepoxy.git epoxy
fi
cd epoxy
git checkout bf98587477fe68d07b93319ece7b40a7d0e2eabe 2>/dev/null || true
# epoxy 在 iOS 上默认 dlopen("EGL.framework/EGL")（系统里没有），改成我们的 ANGLE 库绝对路径，
# 否则 virglrenderer 走 EGL 时 epoxy 直接 abort。
sed -i '' \
  -e 's|#define EGL_LIB "EGL.framework/EGL"|#define EGL_LIB "/var/jb/var/mobile/Media/VFL/gpu/angle/libEGL.dylib"|' \
  -e 's|#define GLES2_LIB "GLESv2.framework/GLESv2"|#define GLES2_LIB "/var/mobile/Media/VFL/run/current-gl.dylib"|' \
  -e 's|#define OPENGL_LIB ".*"|#define OPENGL_LIB "/var/mobile/Media/VFL/run/current-gl.dylib"|' \
  -e 's|#define GLX_LIB ".*"|#define GLX_LIB "/var/mobile/Media/VFL/run/current-gl.dylib"|' \
  -e 's|#define GLES1_LIB "GLESv1_CM.framework/GLESv1_CM"|#define GLES1_LIB "/var/mobile/Media/VFL/run/current-gl.dylib"|' \
  src/dispatch_common.c
grep -q 'VFL/gpu/angle/libEGL.dylib' src/dispatch_common.c || die "epoxy 补丁没打上"
# 缓存里可能有旧 meson 版本生成的 build 目录，重建避免版本不兼容
rm -rf build-ios
SDK=$(xcrun --sdk iphoneos --show-sdk-path)
cat > "$BUILD/meson-arm64e.cross" <<CROSS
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
system = 'ios'
cpu_family = 'aarch64'
cpu = 'arm64e'
endian = 'little'

[built-in options]
c_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0', '-I$BUILD/angle/include']
c_link_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0']
objc_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0', '-I$BUILD/angle/include']
objc_link_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0']
objcpp_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0', '-I$BUILD/angle/include']
objcpp_link_args = ['-arch', 'arm64e', '-isysroot', '$SDK', '-miphoneos-version-min=16.0']
CROSS
meson setup build-ios --cross-file "$BUILD/meson-arm64e.cross" --prefix "$BUILD/out-epoxy" -Dtests=false -Dglx=no -Degl=yes
meson compile -C build-ios
meson install -C build-ios
mkdir -p "$OUT/epoxy"
cp "$BUILD/out-epoxy/lib/"libepoxy*.dylib "$OUT/epoxy/" 2>/dev/null || cp "$BUILD/out-epoxy/lib/"libepoxy*.a "$OUT/epoxy/" 2>/dev/null || true
ls -la "$OUT/epoxy/" | head

echo "==> [4/4] 编译 virglrenderer (arm64e)"
cd "$BUILD"
if [ ! -d virglrenderer ]; then
  git clone https://github.com/utmapp/virglrenderer.git virglrenderer
fi
cd virglrenderer
git checkout dd0652b13e589c4c124ea79123a3adcd85173f4f 2>/dev/null || true
# 允许 v4 GL 回调在无 EGL display 的宿主上初始化（OSMesa+zink 不需要 EGL winsys），
# 否则 virgl_renderer_init 直接 goto fail，state.vrend_initialized=false 导致 fill_caps 全 0。
python3 - <<'PYEOF'
p = 'src/virglrenderer.c'
s = open(p).read()
old = r"""      if (!egl_display) {
         virgl_error("failed to get egl display\n");
         ret = -1;
         goto fail;
      }
      ret = vrend_winsys_init_external(egl_display);

      if (ret) {
         virgl_error("failed to initialize vrend winsys\n");
         ret = -1;
         goto fail;
      }

      state.external_winsys_initialized = true;"""
new = r"""      if (egl_display) {
         ret = vrend_winsys_init_external(egl_display);
         if (ret) {
            virgl_error("failed to initialize vrend winsys\n");
            ret = -1;
            goto fail;
         }
         state.external_winsys_initialized = true;
      } else {
         /* EGL-less host (e.g. OSMesa/zink): v4 GL callbacks handle
          * context creation and make_current; no EGL winsys is needed. */
         virgl_info("no EGL display supplied; using external GL callbacks without EGL winsys\n");
      }"""
assert s.count(old) == 1, 'virgl_renderer_init EGL anchor missing'
open(p, 'w').write(s.replace(old, new, 1))
print('virglrenderer EGL-less patch applied')
PYEOF
python3 "$ROOT/tools/patch-vrend-es3.py" src/vrend/vrend_formats.c
rm -rf build-ios
export PKG_CONFIG_PATH="$BUILD/out-epoxy/lib/pkgconfig"
# virglrenderer 用 host_machine.system() == 'darwin' 判断 Apple 平台；
# iOS 要像 UTM 那样用 system='darwin' + subsystem='ios'（否则 objc 语言不开，
# vrend_metal.m 编译报 "No host machine compiler"）。
sed 's/^system = .ios./system = '"'"'darwin'"'"'\nkernel = '"'"'xnu'"'"'\nsubsystem = '"'"'ios'"'"'/' \
  "$BUILD/meson-arm64e.cross" > "$BUILD/meson-virgl.cross"
meson setup build-ios --cross-file "$BUILD/meson-virgl.cross" --prefix "$BUILD/out-virgl" \
  -Dtests=false -Dcheck-gl-errors=false -Dvenus=false -Dneptune=false \
  -Drender-server-mode=thread -Dplatforms=egl
meson compile -C build-ios
meson install -C build-ios
mkdir -p "$OUT/virgl"
cp "$BUILD/out-virgl/lib/"libvirglrenderer*.dylib "$OUT/virgl/" 2>/dev/null || \
  cp "$BUILD/out-virgl/lib/"libvirglrenderer*.a "$OUT/virgl/" 2>/dev/null || true
# 修依赖路径：CI 绝对路径 → 设备相对路径（@loader_path），否则 dlopen 找不到 epoxy。
for dylib in "$OUT/virgl/"libvirglrenderer*.dylib; do
  [ -f "$dylib" ] || continue
  install_name_tool -id "@loader_path/$(basename "$dylib")" "$dylib" 2>/dev/null || true
  # meson 编出来的依赖是 @rpath/libepoxy.0.dylib，改成设备绝对路径
  install_name_tool -change "@rpath/libepoxy.0.dylib" \
    "/var/jb/var/mobile/Media/VFL/gpu/epoxy/libepoxy.0.dylib" "$dylib" 2>/dev/null || true
  install_name_tool -change "$BUILD/out-epoxy/lib/libepoxy.0.dylib" \
    "/var/jb/var/mobile/Media/VFL/gpu/epoxy/libepoxy.0.dylib" "$dylib" 2>/dev/null || true
  "$GITHUB_WORKSPACE/tools/ldid" -S "$dylib" 2>/dev/null || true
done
ls -la "$OUT/virgl/" | head

echo "==> 完成"
