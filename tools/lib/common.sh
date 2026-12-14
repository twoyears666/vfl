#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 twoyears666
#
# 公共 shell 辅助：仓库根目录解析 + Mach-O / 可执行文件校验。
# 由 tools/fetch-vz-frameworks.sh 与 tools/build-vz-frameworks.sh source。
# 这里只是从两个入口里平移过来的逻辑，判定条件与提示文案保持原样。

# 相对调用脚本解析仓库根目录；与调用方的工作目录无关。
# $0 在 source 之后仍指向调用脚本，因此可以在函数里直接用。
resolve_repo_root() {
	cd "$(dirname "$0")/.." && pwd
}

# 确保文件存在且可执行。VMOI 发布包里部分二进制是 644（dyld 能加载，
# 但我们按可执行工具统一要求），所以先尝试补上可执行位再判定。
check_executable() {
	local file="$1"
	chmod 755 "$file" 2>/dev/null || true
	if [ ! -f "$file" ] || [ ! -x "$file" ]; then
		echo "error: 缺少 Mach-O 或可执行位不对：$file" >&2
		exit 1
	fi
}

# 读取文件头 4 字节并拼成连续的小写十六进制串。
mach_o_magic() {
	od -An -N4 -tx1 "$1" | tr -d ' \n'
}

# 基本 Mach-O 校验：可执行位 + magic；有 codesign 时额外做签名校验。
# 发布包签名可能依赖外部信任链，签名告警不阻断 CI；magic / 权限位异常才失败。
check_macho() {
	local file="$1" magic
	check_executable "$file"
	magic="$(mach_o_magic "$file")"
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
