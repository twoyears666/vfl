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
# 用源码版 SPIRV-Cross/Tools，让 Xcode 用 arm64e 编译（预编译 xcframework 是 arm64）。
SPIRV_SRC="$ROOT/.gpu-build/spirv"
if [ -d "$SPIRV_SRC/SPIRV-Cross" ]; then
  CROSS_ARG="--spirv-cross-root $SPIRV_SRC/SPIRV-Cross"
fi
if [ -d "$SPIRV_SRC/SPIRV-Tools" ]; then
  TOOLS_ARG="--spirv-tools-root $SPIRV_SRC/SPIRV-Tools"
fi
./fetchDependencies --ios ${CROSS_ARG:-} ${TOOLS_ARG:-} || {
  echo "=== fetchDependencies 失败，dump dependenciesbuild.log ==="
  cat dependenciesbuild.log 2>/dev/null | tail -80
  exit 1
}
# MoltenVKShaderConverter 的 HEADER_SEARCH_PATHS 指向它自己的 SPIRV-Tools/SPIRV-Cross
# 目录（仓库里是空的），把源码 symlink 进去。
SPIRV_SRC="$ROOT/.gpu-build/spirv"
if [ -d "$SPIRV_SRC/SPIRV-Tools" ]; then
  rm -rf MoltenVKShaderConverter/SPIRV-Tools
  ln -sfn "$SPIRV_SRC/SPIRV-Tools" MoltenVKShaderConverter/SPIRV-Tools
fi
if [ -d "$SPIRV_SRC/SPIRV-Cross" ]; then
  rm -rf MoltenVKShaderConverter/SPIRV-Cross
  ln -sfn "$SPIRV_SRC/SPIRV-Cross" MoltenVKShaderConverter/SPIRV-Cross
fi

# 传 --spirv-tools-root 时 fetchDependencies 跳过 build.zip 解压，
# 手动补上 OpenCLDebugInfo100.h 等 header（MoltenVK Xcode 工程需要）。
if [ -d External/SPIRV-Tools ]; then
  unzip -o -q -d External/SPIRV-Tools Templates/spirv-tools/build.zip
  rm -rf External/SPIRV-Tools/__MACOSX
  # build.zip 内容是 build/ 子目录，但 Xcode 工程期望 header 在 SPIRV-Tools 根目录。
  cp External/SPIRV-Tools/build/*.h External/SPIRV-Tools/ 2>/dev/null || true
  cp External/SPIRV-Tools/build/*.inc External/SPIRV-Tools/ 2>/dev/null || true
  ls External/SPIRV-Tools/*.h | head -5
fi

xcodebuild -project MoltenVKPackaging.xcodeproj \
  -scheme "MoltenVK Package (iOS only)" \
  -configuration Release -sdk iphoneos \
  ARCHS=arm64e VALID_ARCHS=arm64e ONLY_ACTIVE_ARCH=NO \
  CODE_SIGNING_ALLOWED=NO CODE_SIGNING_REQUIRED=NO \
  SYMROOT="$BUILD/mvk-out" build
MVK=$(find "$BUILD/mvk-out" -path "*Release-iphoneos*libMoltenVK.dylib" -print -quit)
[ -n "$MVK" ] || die "MoltenVK 编译产物未找到"
mkdir -p "$OUT/MoltenVK.framework"
cp "$MVK" "$OUT/MoltenVK.framework/MoltenVK"

# TODO: epoxy + virglrenderer arm64e 编译（下一步）
echo "==> 完成"
