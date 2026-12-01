#!/bin/bash
# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 twoyears666
#
# 从 nfzerox/VirtualMacOniPad（MIT）的发布包里取现成的 iOS 版 VZ 运行时，
# 放进 vendor/app，由 Makefile 打进 VFL.app。省掉在本机下载 IPSW、uncache、
# stamp_ios 那一整套流程；需要自己从头提取时用 tools/build-vz-frameworks.sh。
#
# 用法：
#   tools/fetch-vz-frameworks.sh
#   VZ_DEB_VERSION=1.2.4 VZ_DEB_SHA256=<sha> tools/fetch-vz-frameworks.sh

set -euo pipefail

VERSION="${VZ_DEB_VERSION:-1.2.4}"
SHA256="${VZ_DEB_SHA256:-d8765adda6257fa7712aeae126c7992c952f151519375b0224520ecfea50a078}"
REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
VENDOR="${VENDOR:-$REPO_ROOT/vendor/app}"

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

# 基本 Mach-O 校验：可执行位 + magic；有 codesign 时额外做签名校验。
# 发布包签名可能依赖外部信任链，签名告警不阻断 CI；magic / 权限位异常才失败。
check_macho() {
	local file="$1" magic
	# VMOI 包里部分 framework 二进制是 644（dyld 能加载，但我们按可执行工具统一要求）。
	chmod 755 "$file" 2>/dev/null || true
	[[ -f "$file" && -x "$file" ]] || {
		echo "error: 缺少 Mach-O 或可执行位不对：$file" >&2
		exit 1
	}
	magic="$(od -An -N4 -tx1 "$file" | tr -d ' \n')"
	case "$magic" in
		cefaedfe|cffaedfe|feedface|feedfacf|cafebabe|cafebabf) ;;
		*)
			echo "error: 不是 Mach-O（magic=$magic）：$file" >&2
			exit 1
			;;
	esac
	if command -v codesign >/dev/null 2>&1; then
		codesign --verify --strict "$file" >/dev/null 2>&1 ||
			echo "warning: codesign --verify --strict 未通过：$file" >&2
	else
		echo "warning: 未找到 codesign，仅校验 Mach-O magic 与可执行位：$file" >&2
	fi
}

URL="https://github.com/nfzerox/VirtualMacOniPad/releases/download/${VERSION}/VirtualMac_${VERSION}.deb"

echo "==> 下载 VirtualMac ${VERSION}"
curl -fsSL --retry 3 --retry-delay 2 --retry-all-errors "$URL" -o "$TMP/vmoi.deb"

if [[ -n "$SHA256" ]]; then
	actual="$(shasum -a 256 "$TMP/vmoi.deb" | awk '{print $1}')"
	[[ "$actual" == "$SHA256" ]] || {
		echo "error: 校验和不匹配：$actual" >&2
		exit 1
	}
fi

echo "==> 解包"
( cd "$TMP" && ar x vmoi.deb )
# deb 里可能是 data.tar.xz / .gz / .zst 等，tar 会按后缀自动选解压器。
shopt -s nullglob
data_tars=("$TMP"/data.tar.*)
shopt -u nullglob
[[ ${#data_tars[@]} -eq 1 ]] || {
	echo "error: 解包后找不到唯一的 data.tar.*" >&2
	exit 1
}
tar -xf "${data_tars[0]}" -C "$TMP"
PAYLOAD="$TMP/var/root/VirtualMac/payload"
APP="$TMP/var/jb/Applications/VirtualMac.app"
[[ -d "$PAYLOAD/Frameworks" && -f "$APP/VZHostCompat.dylib" ]] || {
	echo "error: 发布包结构与预期不符" >&2
	exit 1
}

echo "==> 组装 $VENDOR"
rm -rf "$VENDOR"
mkdir -p "$VENDOR"

# 1. 框架全部带上：VMM 子进程通过 @loader_path/../../../Frameworks 找它们。
cp -R "$PAYLOAD/Frameworks" "$VENDOR/Frameworks"

# 2. host hook：把 VZ 的方法调用重绑到 iPadOS 实现，并负责拉起 VMM 子进程。
cp "$APP/VZHostCompat.dylib" "$VENDOR/VZHostCompat.dylib"
chmod 755 "$VENDOR/VZHostCompat.dylib"

# 3. VMM 子进程：iOS 16 用 ipados16 变体（本包最低 iOS 16）。
#    VMOI 1.2.4 里无后缀的默认变体与 .ipados16 内容一致，显式复制后者行为不变。
VMM_DIR="$PAYLOAD/VirtualMachine.xpc/Contents/MacOS"
VMM_OUT="$VENDOR/VirtualMachine.xpc/Contents/MacOS"
cp -R "$PAYLOAD/VirtualMachine.xpc" "$VENDOR/VirtualMachine.xpc"
cp "$VMM_DIR/com.apple.Virtualization.VirtualMachine.ipados16" \
	"$VMM_OUT/com.apple.Virtualization.VirtualMachine"
rm -f "$VMM_OUT"/com.apple.Virtualization.VirtualMachine.ipados*
chmod 755 "$VMM_OUT/com.apple.Virtualization.VirtualMachine"

# 4. 运行时校验。固件与 booter 以前完全没查，缺了会在设备上启动阶段才炸。
for probe in \
	"$VENDOR/Frameworks/Virtualization.framework/Virtualization" \
	"$VENDOR/Frameworks/Virtualization.framework/Versions/A/Resources/VZG21.fd" \
	"$VENDOR/Frameworks/Virtualization.framework/Versions/A/Resources/AVPBooter.vmapple2.bin" \
	"$VENDOR/Frameworks/Hypervisor.framework/Hypervisor" \
	"$VENDOR/Frameworks/ParavirtualizedGraphics.framework/ParavirtualizedGraphics" \
	"$VENDOR/Frameworks/MetalSerializer.framework/MetalSerializer" \
	"$VENDOR/Frameworks/vmnet.framework/vmnet" \
	"$VENDOR/VZHostCompat.dylib" \
	"$VMM_OUT/com.apple.Virtualization.VirtualMachine"; do
	[[ -s "$probe" ]] || {
		echo "error: 缺少或为空：$probe" >&2
		exit 1
	}
done

# 5. 关键 Mach-O/dylib：可执行位 + magic 硬校验，签名失败仅告警（信任链问题不阻断 CI）。
for macho in \
	"$VENDOR/Frameworks/Virtualization.framework/Virtualization" \
	"$VENDOR/Frameworks/vmnet.framework/vmnet" \
	"$VENDOR/Frameworks/Hypervisor.framework/Hypervisor" \
	"$VENDOR/Frameworks/ParavirtualizedGraphics.framework/ParavirtualizedGraphics" \
	"$VENDOR/Frameworks/MetalSerializer.framework/MetalSerializer" \
	"$VENDOR/VZHostCompat.dylib" \
	"$VMM_OUT/com.apple.Virtualization.VirtualMachine"; do
	check_macho "$macho"
done

echo "==> 完成"
du -sh "$VENDOR"
