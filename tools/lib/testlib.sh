#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 twoyears666
#
# 维护者脚本共用的检查计数与汇总。
# 由 tools/verify-maintainer.sh 与 tools/smoke-maintainer.sh source。
# 计数变量放在调用方作用域里，因此 check_* 函数直接改的就是脚本自己的计数器。

FAILURES=0
CHECKS=0

fail() {
	echo "  FAIL $1"
	FAILURES=$((FAILURES + 1))
}

pass() {
	CHECKS=$((CHECKS + 1))
}

# 打印汇总并按结果退出：0 项失败 -> 0，否则 -> 1。
summary() {
	echo
	if [ "$FAILURES" -eq 0 ]; then
		echo "全部通过（$CHECKS 项检查）"
		exit 0
	fi
	echo "失败 $FAILURES 项"
	exit 1
}
