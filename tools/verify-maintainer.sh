#!/bin/sh
#
# 维护者脚本静态检查（第一层防护）。
#
# 背景：postinst 里写 set -e / set -u，或杀掉 SpringBoard 这类系统进程，
# 会直接把 dpkg 弄成「半配置」甚至让设备重启。这类问题必须在构建期拦住，
# 不能等装到设备上才发现——那时用户连包管理器都打不开了。
#
# 用法：sh tools/verify-maintainer.sh
# 退出码 0 表示全部通过；非 0 表示发现红线。

set -u

REPO_ROOT=$(cd "$(dirname "$0")/.." && pwd)
DEBIAN_DIR="$REPO_ROOT/layout/DEBIAN"
FAILURES=0
CHECKS=0

fail() {
	echo "  FAIL $1"
	FAILURES=$((FAILURES + 1))
}

pass() {
	CHECKS=$((CHECKS + 1))
}

# 剥掉注释，避免注释里提到 set -e / kill 造成误报。
strip_comments() {
	sed -e 's/#.*$//' "$1"
}

check_scripts_exist() {
	for name in preinst postinst prerm postrm; do
		script="$DEBIAN_DIR/$name"
		if [ "$name" = "prerm" ]; then
			# prerm 可选，但一旦存在就必须合规。
			[ -f "$script" ] || continue
		fi
		if [ ! -f "$script" ]; then
			fail "缺少 $name"
			continue
		fi
		if [ ! -x "$script" ]; then
			fail "$name 没有可执行位"
			continue
		fi
		pass
	done
}

check_shell_syntax() {
	for name in preinst postinst prerm postrm; do
		script="$DEBIAN_DIR/$name"
		[ -f "$script" ] || continue
		if sh -n "$script" 2>/dev/null; then
			pass
		else
			fail "$name 语法错误（sh -n 失败）"
		fi
	done
}

check_shebang() {
	for name in preinst postinst prerm postrm; do
		script="$DEBIAN_DIR/$name"
		[ -f "$script" ] || continue
		first=$(head -n 1 "$script")
		if [ "$first" = "#!/bin/sh" ]; then
			pass
		else
			fail "$name 的 shebang 必须是 #!/bin/sh，实际是：$first"
		fi
	done
}

# 红线：一旦出现，dpkg 就可能半配置。
check_red_lines() {
	for name in preinst postinst prerm postrm; do
		script="$DEBIAN_DIR/$name"
		[ -f "$script" ] || continue

		if strip_comments "$script" | grep -qE '^[[:space:]]*set[[:space:]]+-[a-zA-Z]*e'; then
			fail "$name 里有 set -e（任何一步失败都会让 dpkg 半配置）"
		else
			pass
		fi

		if strip_comments "$script" | grep -qE '^[[:space:]]*set[[:space:]]+-[a-zA-Z]*u'; then
			fail "$name 里有 set -u（未定义变量会让 dpkg 半配置）"
		else
			pass
		fi

		if strip_comments "$script" | grep -qE 'pkill[[:space:]]+-9'; then
			fail "$name 里有 pkill -9（过于粗暴，可能连带杀掉无关进程）"
		else
			pass
		fi

		if strip_comments "$script" | grep -qE 'nohup'; then
			fail "$name 里有 nohup（安装期不该拉起长期进程）"
		else
			pass
		fi

		if strip_comments "$script" | grep -qE 'kill[[:space:]]+\$\(|kill[[:space:]]+`'; then
			fail "$name 里有裸 PID kill（PID 复用可能杀掉系统进程导致重启）"
		else
			pass
		fi

		if strip_comments "$script" | grep -qE 'launchctl[[:space:]]+disable'; then
			fail "$name 里有 launchctl disable（污染禁用表，之后 bootstrap 会被拒）"
		else
			pass
		fi

		# 以 root 身份杀这些进程会让设备直接重启。
		if strip_comments "$script" | grep -qE 'killall[[:space:]]+(-[0-9]+[[:space:]]+)?(SpringBoard|backboardd|launchd)'; then
			fail "$name 里会杀 SpringBoard/backboardd/launchd（设备会重启）"
		else
			pass
		fi

		if strip_comments "$script" | grep -qE 'pkill.*(SpringBoard|backboardd|launchd)'; then
			fail "$name 里会杀 SpringBoard/backboardd/launchd（设备会重启）"
		else
			pass
		fi
	done
}

# postinst / postrm 必须显式以 exit 0 结束，不能靠最后一条命令的退出码。
check_exit_zero() {
	for name in postinst postrm; do
		script="$DEBIAN_DIR/$name"
		[ -f "$script" ] || continue
		last=$(strip_comments "$script" | grep -vE '^[[:space:]]*$' | tail -n 1 | tr -d '[:space:]')
		if [ "$last" = "exit0" ]; then
			pass
		else
			fail "$name 的最后一条有效语句必须是 exit 0，实际是：$last"
		fi
	done
}

# 可能失败却没用 || true 兜住的命令（警告级，只提示不阻塞）。
check_unguarded() {
	for name in preinst postinst prerm postrm; do
		script="$DEBIAN_DIR/$name"
		[ -f "$script" ] || continue
		unguarded=$(strip_comments "$script" \
			| grep -nE '^[[:space:]]*(chown|chmod|mv|cp|rm|mkdir|ln|find|grep|tail|head|sed|wc)[[:space:]]' \
			| grep -vE '\|\|[[:space:]]*true|\|\|[[:space:]]*exit[[:space:]]+0|if[[:space:]]|while[[:space:]]|&&' \
			| grep -vE '^[0-9]+:[[:space:]]*[a-zA-Z_]+\(\)' 2>/dev/null)
		if [ -n "$unguarded" ]; then
			echo "  WARN $name 有未兜底的命令（建议加 || true）："
			echo "$unguarded" | sed 's/^/         /'
		fi
		pass
	done
}

# control 文件不能有 # 注释行（dpkg 会当成字段解析）。
check_control() {
	control="$REPO_ROOT/control"
	if [ ! -f "$control" ]; then
		fail "缺少 control"
		return
	fi
	if grep -qE '^[[:space:]]*#' "$control"; then
		fail "control 里有 # 注释行"
	else
		pass
	fi
	for field in Package Name Version Architecture Maintainer Description; do
		if grep -qE "^$field:" "$control"; then
			pass
		else
			fail "control 缺少 $field 字段"
		fi
	done
}

echo "== 维护者脚本静态检查 =="
check_scripts_exist
check_shell_syntax
check_shebang
check_red_lines
check_exit_zero
check_unguarded
check_control

echo
if [ "$FAILURES" -eq 0 ]; then
	echo "全部通过（$CHECKS 项检查）"
	exit 0
fi
echo "失败 $FAILURES 项"
exit 1
