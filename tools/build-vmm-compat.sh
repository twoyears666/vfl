#!/bin/bash
# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 twoyears666
#
# 在 CI（macOS + iPhoneOS SDK）上重新编译 VMOI 的 LaunchServicesCompat.dylib，
# 加入 host 层修复：强制 4K IPA granule + mlock guest RAM，规避 Apple VZ
# 在 4K guest / 16K host 下偶发把 guest 内核页读成全 0 的 Oops。
#
# 产物覆盖 vendor/app/Frameworks/LaunchServicesCompat.dylib，
# 由 Makefile 打进 VFL.app 的 Frameworks 目录，VMM 子进程自动加载。
#
# 用法：VZ_VMM_PATCH=1 tools/build-vmm-compat.sh   （默认关闭，保持 CI 稳定）

set -euo pipefail
. "$(dirname "$0")/lib/common.sh"

REPO_ROOT="$(resolve_repo_root)"
VENDOR="${VENDOR:-$REPO_ROOT/vendor/app}"
OUT="$VENDOR/Frameworks/LaunchServicesCompat.dylib"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

VMOI_REF="${VMOI_REF:-main}"
VMOI_URL="https://github.com/nfzerox/VirtualMacOniPad.git"

echo "==> 克隆 VMOI 源码 ($VMOI_REF)"
git clone --depth 1 --branch "$VMOI_REF" "$VMOI_URL" "$TMP/vmoi" >/dev/null 2>&1
VMM_SRC="$TMP/vmoi/VirtualMac/vz/host"

for f in lsshim.m vmmhook.m VZNativeTouchBackend.m pvg_trace.m; do
	[[ -f "$VMM_SRC/$f" ]] || { echo "error: VMOI 缺少 $f" >&2; exit 1; }
done
ENT="$TMP/vmoi/VirtualMac/vz/patches/vmm.ents.xml"
[[ -f "$ENT" ]] || { echo "error: VMOI 缺少 vmm.ents.xml" >&2; exit 1; }

echo "==> patch vmmhook.m（4K granule + guest RAM mlock）"
python3 "$REPO_ROOT/tools/patch-vmmhook.py" "$VMM_SRC/vmmhook.m" "$VMM_SRC/vmmhook.m"

echo "==> 检查 dlsym 依赖（patch 里新增）"
grep -q "dlsym(RTLD_DEFAULT, \"_hv_vm_config_set_ipa_granule\")" "$VMM_SRC/vmmhook.m" || {
	echo "error: patch 未生效" >&2; exit 1; }

SDK="$(xcrun --sdk iphoneos --show-sdk-path)"
echo "==> 编译 LaunchServicesCompat.dylib"
xcrun --sdk iphoneos clang \
	-arch arm64e -miphoneos-version-min=16.0 -isysroot "$SDK" \
	-dynamiclib -fblocks -Wl,-undefined,dynamic_lookup \
	-framework CoreFoundation -framework CoreServices \
	-framework Foundation -framework IOKit -framework Metal -framework IOSurface \
	-Wl,-reexport_framework,CoreServices \
	-install_name "@rpath/LaunchServicesCompat.dylib" \
	"$VMM_SRC/lsshim.m" \
	"$VMM_SRC/vmmhook.m" \
	"$VMM_SRC/VZNativeTouchBackend.m" \
	"$VMM_SRC/pvg_trace.m" \
	"$REPO_ROOT/src/VFLRenderServer.c" \
	"$REPO_ROOT/src/VFLDisplaySurface.c" \
	"$REPO_ROOT/src/VFLGpuTrace.c" \
	"$REPO_ROOT/src/VFLVirtioGpu3D.c" \
	"$REPO_ROOT/src/VFLRendererImport.c" \
	"$REPO_ROOT/src/VFLANGLEBackend.c" \
	"$REPO_ROOT/src/VFLGLDispatch.c" \
	"$REPO_ROOT/src/VFLVulkanBackend.c" \
	"$REPO_ROOT/guest/vfl/rpc/vk_gen_dispatch.c" \
	-I"$REPO_ROOT/src" \
	-o "$TMP/LaunchServicesCompat.dylib"

echo "==> 编译纯 arm64 渲染辅助进程（用于只有 arm64 切片的渲染库导入）"
xcrun --sdk iphoneos clang \
	-arch arm64 -miphoneos-version-min=16.0 -isysroot "$SDK" \
	"$REPO_ROOT/src/vfl_render_helper.c" -o "$TMP/vfl-render-helper"
"$REPO_ROOT/tools/ldid" -S"$ENT" "$TMP/vfl-render-helper"
cp "$TMP/vfl-render-helper" "$VENDOR/Frameworks/vfl-render-helper"
chmod 755 "$VENDOR/Frameworks/vfl-render-helper"

echo "==> ldid 签名"
"$REPO_ROOT/tools/ldid" -S"$ENT" "$TMP/LaunchServicesCompat.dylib"
CDHASH=$("$REPO_ROOT/tools/ldid" -h "$TMP/LaunchServicesCompat.dylib" | sed -n 's/^CDHash=//p')
echo "CDHash: $CDHASH"
[[ -n "$CDHASH" ]] || { echo "error: ldid 签名失败" >&2; exit 1; }

echo "==> 验证 host 层 patch 符号"
grep -a -q "VFL force IPA granule 4K" "$TMP/LaunchServicesCompat.dylib" || {
	echo "error: 编译产物里没有 host patch 日志" >&2; exit 1; }
grep -a -q "VFL wire guest RAM" "$TMP/LaunchServicesCompat.dylib" || {
	echo "error: 编译产物里没有 mlock patch 日志" >&2; exit 1; }

echo "==> 覆盖 $OUT"
cp "$TMP/LaunchServicesCompat.dylib" "$OUT"
chmod 755 "$OUT"
echo "完成"
