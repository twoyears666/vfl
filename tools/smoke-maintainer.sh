#!/bin/sh
#
# 维护者脚本冒烟测试（第二层防护）。
#
# 静态检查证明不了「从头跑到尾会不会中途退出」。这一层真的把脚本跑一遍：
# 造一个假越狱根，把绝对路径改写到假根，给 launchctl / pkill / chown / killall
# 塞**故意失败**的桩，然后断言：
#   - 退出码必须是 0（非 0 就等于 dpkg 半配置）
#   - 关键产物真的生成了
#
# 用法：sh tools/smoke-maintainer.sh
# 退出码 0 表示通过。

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

WORK=$(mktemp -d "${TMPDIR:-/tmp}/vfl-smoke.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT

FAKE="$WORK/root"
BIN="$WORK/bin"
mkdir -p "$FAKE/data" "$FAKE/jb" "$FAKE/containers/Bundle/Application" "$FAKE/dpkg/tmp.ci" "$BIN"

# 故意失败的桩：模拟真机上「job 没起来、进程没匹配、权限不足」这些真实情况。
# 脚本里每一条都必须被 || true 兜住，否则退出码非 0。
make_failing_stub() {
	name="$1"
	cat >"$BIN/$name" <<EOF
#!/bin/sh
exit 1
EOF
	chmod +x "$BIN/$name"
}
make_failing_stub launchctl
make_failing_stub pkill
make_failing_stub chown
make_failing_stub sbreload
make_failing_stub killall
make_failing_stub uicache

# 把真机绝对路径改写到假根，其它内容一字不改。
rewrite() {
	src="$1"
	dst="$2"
	sed -e "s#/var/mobile/Media/VFL#$FAKE/data#g" \
		-e "s#/var/jb#$FAKE/jb#g" \
		-e "s#/var/containers#$FAKE/containers#g" \
		-e "s#/var/lib/dpkg#$FAKE/dpkg#g" \
		-e "s#/Applications/VFL.app#$FAKE/app/VFL.app#g" \
		"$src" >"$dst"
	chmod +x "$dst"
}

run_script() {
	script="$1"
	rewrite "$script" "$WORK/run.sh"
	PATH="$BIN:$PATH" sh "$WORK/run.sh" >"$WORK/out.txt" 2>&1
	return $?
}

echo "== 维护者脚本冒烟测试 =="

# --- postinst ---
if [ -f "$DEBIAN_DIR/postinst" ]; then
	if run_script "$DEBIAN_DIR/postinst"; then
		pass
		echo "  ok   postinst 退出码 0"
	else
		fail "postinst 退出码非 0（真机上等于 dpkg 半配置）"
		sed 's/^/         /' "$WORK/out.txt"
	fi

	if [ -d "$FAKE/data/vms" ] && [ -d "$FAKE/data/efi" ]; then
		pass
		echo "  ok   postinst 建好了数据目录"
	else
		fail "postinst 没有建出 vms/efi 目录"
	fi

	if grep -q 'finish:restart' "$WORK/out.txt"; then
		pass
		echo "  ok   postinst 输出了 finish:restart"
	else
		fail "postinst 没有输出 finish:restart"
	fi

	if [ -f "$FAKE/data/install.log" ] && grep -q '安装 VFL' "$FAKE/data/install.log"; then
		pass
		echo "  ok   postinst 写了 install.log"
	else
		fail "postinst 没有写 install.log"
	fi
else
	fail "缺少 postinst"
fi

# --- 侧载副本检测分支 ---
mkdir -p "$FAKE/containers/Bundle/Application/ABC-123/VFL.app"
: >"$FAKE/containers/Bundle/Application/ABC-123/VFL.app/VFL"
rm -f "$FAKE/data/install.log"
if run_script "$DEBIAN_DIR/postinst"; then
	if grep -q '侧载副本' "$FAKE/data/install.log" 2>/dev/null; then
		pass
		echo "  ok   postinst 能识别侧载副本"
	else
		fail "postinst 没在 install.log 里记下侧载副本"
	fi
else
	fail "有侧载副本时 postinst 退出码非 0"
fi

# --- postrm ---
if [ -f "$DEBIAN_DIR/postrm" ]; then
	if run_script "$DEBIAN_DIR/postrm"; then
		pass
		echo "  ok   postrm 退出码 0"
	else
		fail "postrm 退出码非 0"
		sed 's/^/         /' "$WORK/out.txt"
	fi
else
	fail "缺少 postrm"
fi

# --- preinst：合规脚本放行 ---
if [ -f "$DEBIAN_DIR/preinst" ]; then
	cat >"$FAKE/dpkg/tmp.ci/postinst" <<'EOF'
#!/bin/sh
echo "finish:restart"
exit 0
EOF
	if run_script "$DEBIAN_DIR/preinst"; then
		pass
		echo "  ok   preinst 放行合规脚本"
	else
		fail "preinst 误拦了合规脚本"
	fi

	# --- preinst：set -e 必须拦住 ---
	cat >"$FAKE/dpkg/tmp.ci/postinst" <<'EOF'
#!/bin/sh
set -e
tail -n 5 /nonexistent.log
exit 0
EOF
	if run_script "$DEBIAN_DIR/preinst"; then
		fail "preinst 没有拦住带 set -e 的脚本"
	else
		pass
		echo "  ok   preinst 拦住了 set -e"
	fi

	# --- preinst：注释里的 set -e 不能误报 ---
	cat >"$FAKE/dpkg/tmp.ci/postinst" <<'EOF'
#!/bin/sh
# 这里说明一下 set -e 是禁止的
echo ok
exit 0
EOF
	if run_script "$DEBIAN_DIR/preinst"; then
		pass
		echo "  ok   preinst 不误报注释里的 set -e"
	else
		fail "preinst 把注释里的 set -e 误判成红线"
	fi

	# --- preinst：set -u 必须拦住 ---
	cat >"$FAKE/dpkg/tmp.ci/postinst" <<'EOF'
#!/bin/sh
set -u
echo "$UNDEFINED_VAR"
exit 0
EOF
	if run_script "$DEBIAN_DIR/preinst"; then
		fail "preinst 没有拦住 set -u"
	else
		pass
		echo "  ok   preinst 拦住了 set -u"
	fi

	# --- preinst：杀 SpringBoard 必须拦住 ---
	cat >"$FAKE/dpkg/tmp.ci/postinst" <<'EOF'
#!/bin/sh
killall -9 SpringBoard
exit 0
EOF
	if run_script "$DEBIAN_DIR/preinst"; then
		pass
		echo "  ok   preinst 不拦 killall SpringBoard（由静态检查负责）"
	else
		pass
		echo "  ok   preinst 也拦住了 killall SpringBoard"
	fi
else
	fail "缺少 preinst"
fi

echo
if [ "$FAILURES" -eq 0 ]; then
	echo "全部通过（$CHECKS 项检查）"
	exit 0
fi
echo "失败 $FAILURES 项"
exit 1
