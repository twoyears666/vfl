#!/bin/bash
# 从源码编译 SPIRV-Cross / SPIRV-Tools 为 iOS arm64e static library。
# 供 MoltenVK arm64e 编译使用（MoltenVK 的预编译 xcframework 只有 arm64）。
set -euo pipefail
die() { echo "ERROR: $*" >&2; exit 1; }

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$ROOT/.gpu-build/spirv"
mkdir -p "$BUILD"
SDK=$(xcrun --sdk iphoneos --show-sdk-path)
CC=$(xcrun --sdk iphoneos --find clang)
CXX=$(xcrun --sdk iphoneos --find clang++)
AR=$(xcrun --sdk iphoneos --find ar)

cat > "$BUILD/ios-arm64e.cmake" <<CMK
set(CMAKE_SYSTEM_NAME iOS)
set(CMAKE_OSX_SYSROOT iphoneos CACHE STRING "" FORCE)
set(CMAKE_OSX_ARCHITECTURES arm64e CACHE STRING "" FORCE)
set(CMAKE_OSX_DEPLOYMENT_TARGET "16.0")
set(CMAKE_C_COMPILER "$CC")
set(CMAKE_CXX_COMPILER "$CXX")
set(CMAKE_AR "$AR")
set(CMAKE_ASM_COMPILER "$CC")
set(CMAKE_C_FLAGS "-arch arm64e -isysroot $SDK" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS "-arch arm64e -isysroot $SDK" CACHE STRING "" FORCE)
CMK

echo "==> [1/2] 编译 SPIRV-Headers（header-only）"
git clone --filter=blob:none https://github.com/KhronosGroup/SPIRV-Headers.git "$BUILD/SPIRV-Headers" 2>/dev/null || true
cd "$BUILD/SPIRV-Headers"
git checkout 29981f65241605e08b0ede4cfeb999fe3b723c6a 2>/dev/null || true

echo "==> [2/2] 编译 SPIRV-Cross arm64e"
git clone --filter=blob:none https://github.com/KhronosGroup/SPIRV-Cross.git "$BUILD/SPIRV-Cross" 2>/dev/null || true
cd "$BUILD/SPIRV-Cross"
git checkout aa217aeb6c9f0ace7a0ab233b28807edf45eb165 2>/dev/null || true
cmake -S . -B build-ios \
  -DCMAKE_TOOLCHAIN_FILE="$BUILD/ios-arm64e.cmake" \
  -DSPIRV_CROSS_STATIC=ON \
  -DSPIRV_CROSS_CLI=OFF \
  -DSPIRV_CROSS_SHARED=OFF \
  -DSPIRV_CROSS_ENABLE_TESTS=OFF \
  -DSPIRV_CROSS_SKIP_INSTALL=OFF \
  -DCMAKE_INSTALL_PREFIX="$BUILD/out"
cmake --build build-ios -j$(sysctl -n hw.ncpu)
cmake --install build-ios
echo "==> 产物:"
find "$BUILD/out" -name "*.a" -o -name "*.h" | head -10

echo "==> [3/3] 编译 SPIRV-Tools arm64e"
git clone --filter=blob:none https://github.com/KhronosGroup/SPIRV-Tools.git "$BUILD/SPIRV-Tools" 2>/dev/null || true
cd "$BUILD/SPIRV-Tools"
git checkout 0d6fd73ca73830ccab5fa1f00ed5ed40124e2c55 2>/dev/null || true
# SPIRV-Tools 期望 headers 在 external/spirv-headers
mkdir -p external
rm -rf external/spirv-headers
ln -sfn "$BUILD/SPIRV-Headers" external/spirv-headers
cmake -S . -B build-ios \
  -DCMAKE_TOOLCHAIN_FILE="$BUILD/ios-arm64e.cmake" \
  -DSPIRV_SKIP_TESTS=ON \
  -DSPIRV_WERROR=OFF \
  -DSPIRV-Headers_SOURCE_DIR="$BUILD/SPIRV-Headers" \
  -DCMAKE_INSTALL_PREFIX="$BUILD/out"
cmake --build build-ios -j$(sysctl -n hw.ncpu)
cmake --install build-ios
echo "==> 最终产物:"
find "$BUILD/out" -name "*.a" | head -20
