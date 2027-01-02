#!/bin/bash
# 只编译 epoxy + virglrenderer（iOS arm64e），产物放 layout/var/mobile/Media/VFL/gpu/。
# 用于更新 libvirglrenderer（例如修 HAVE_EPOXY_EGL_H 缺失导致的
# "EGL is not supported on this platform"）。完整构建见 tools/build-gpu-libs.sh。
set -euo pipefail
die() { echo "ERROR: $*" >&2; exit 1; }

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$ROOT/.gpu-build"
OUT="$ROOT/layout/var/mobile/Media/VFL/gpu"
mkdir -p "$BUILD" "$OUT"

# epoxy 需要 EGL 头文件（EGL/eglplatform.h）；完整构建里由 ANGLE 提供，这里只取头文件。
if [ ! -d "$BUILD/angle/include/EGL" ]; then
  git clone --depth 1 https://github.com/google/angle.git "$BUILD/angle" 2>/dev/null || true
fi
[[ -f "$BUILD/angle/include/EGL/eglplatform.h" ]] || die "缺少 ANGLE 头文件"

echo "==> 编译 epoxy (arm64e)"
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
# host-zink 模式下 OSMesa 不通过 dlsym 导出扩展入口，改走 OSMesaGetProcAddress，
# 缺失时返回 NULL 而不是 abort（ANGLE 模式无 VFL_HOST_ZINK，行为不变）。
python3 - <<'PYEOF'
p = 'src/dispatch_common.c'
s = open(p).read()
helper = """
#ifdef __APPLE__
static void *vfl_osm_proc(const char *name) {
    if (!getenv("VFL_HOST_ZINK"))
        return NULL;
    static void *(*getp)(const char *) = NULL;
    if (!getp) {
        void *h = dlopen("/var/jb/var/mobile/Media/VFL/gpu/zink/libOSMesa.dylib",
                         RTLD_NOLOAD | RTLD_LAZY);
        if (h)
            getp = (void *(*)(const char *))dlsym(h, "OSMesaGetProcAddress");
    }
    return getp ? getp(name) : NULL;
}
#endif
"""
a0 = "static void *\ndo_dlsym(void **handle, const char *name, bool exit_on_fail)"
assert s.count(a0) == 1, 'do_dlsym anchor missing'
s = s.replace(a0, helper + "\n" + a0, 1)
a1 = "epoxy_gl_dlsym(const char *name)\n{\n"
assert s.count(a1) == 1, 'epoxy_gl_dlsym anchor missing'
s = s.replace(a1, a1.replace("{\n", "{\n#ifdef __APPLE__\n    void *vfl_p = vfl_osm_proc(name);\n    if (vfl_p) return vfl_p;\n    if (getenv(\"VFL_HOST_ZINK\")) return NULL;\n#endif\n"), 1)
a2 = "epoxy_gles2_dlsym(const char *name)\n{\n"
assert s.count(a2) == 1, 'epoxy_gles2_dlsym anchor missing'
s = s.replace(a2, a2.replace("{\n", "{\n#ifdef __APPLE__\n    void *vfl_p = vfl_osm_proc(name);\n    if (vfl_p) return vfl_p;\n    if (getenv(\"VFL_HOST_ZINK\")) return NULL;\n#endif\n"), 1)
open(p, 'w').write(s)
print('epoxy OSMesaGetProcAddress patch applied')
PYEOF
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

echo "==> 编译 virglrenderer (arm64e)"
cd "$BUILD"
if [ ! -d virglrenderer ]; then
  git clone https://github.com/utmapp/virglrenderer.git virglrenderer
fi
cd virglrenderer
git checkout dd0652b13e589c4c124ea79123a3adcd85173f4f 2>/dev/null || true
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
         /* EGL-less host (OSMesa/zink): v4 GL callbacks handle context
          * creation and make_current; no EGL winsys is needed. */
         virgl_info("no EGL display supplied; external GL callbacks without EGL winsys\n");
      }"""
assert s.count(old) == 1, 'virgl_renderer_init EGL anchor missing'
open(p, 'w').write(s.replace(old, new, 1))
print('virglrenderer EGL-less patch applied')
PYEOF
python3 - <<'PYEOF'
# 诊断：GL 报错时打印当前正在解码的 virgl 命令号，便于定位是哪个命令触发 GL_INVALID_ENUM 等。
p = 'src/vrend/vrend_decode.c'
s = open(p).read()
old = "      ret = decode_table[cmd](gdctx->grctx, buf, len);"
new = "      vrend_vfl_cur_cmd = (int)cmd;\n      ret = decode_table[cmd](gdctx->grctx, buf, len);"
assert s.count(old) == 1, 'vrend_decode cmd anchor missing'
s = s.replace(old, new, 1)
inc = '#include "vrend_debug.h"'
assert s.count(inc) == 1
s = s.replace(inc, inc + "\nextern int vrend_vfl_cur_cmd;", 1)
open(p, 'w').write(s)

p = 'src/vrend/vrend_renderer.c'
s = open(p).read()
old = "bool vrend_check_no_error(struct vrend_context *ctx)"
new = "int vrend_vfl_cur_cmd = -1;\n\nbool vrend_check_no_error(struct vrend_context *ctx)"
assert s.count(old) == 1, 'vrend_check_no_error anchor missing'
s = s.replace(old, new, 1)
old = 'virgl_warn("GL error reported (%d) for context %d\\n", err, ctx->ctx_id);'
new = 'virgl_warn("GL error reported (%d) for context %d cmd=%d\\n", err, ctx->ctx_id, vrend_vfl_cur_cmd);'
assert s.count(old) == 1, 'GL error warn anchor missing'
s = s.replace(old, new, 1)
open(p, 'w').write(s)
print('virglrenderer GL-error command diagnostic patch applied')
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
  "$ROOT/tools/ldid" -S "$dylib" 2>/dev/null || true
done
ls -la "$OUT/virgl/" | head

echo "==> 完成"
