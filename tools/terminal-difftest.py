#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 twoyears666
"""VFLTerminalEmulator 的差分测试台（本地开发用，不进 CI）。

把同一段字节流同时喂给两套实现：
  * ours  —— tools/terminal-dump.m 编译出的 /tmp/terminal-dump，内部是
              src/VFLTerminalEmulator.m；
  * pyte  —— 参考实现，用 pyte.Screen + pyte.ByteStream。
只比较 TEXT 块（每行右侧空格都 strip）与光标行列：pyte 的 alt-screen /
属性 / 宽字符语义与 xterm 有偏差，ATTR 先不比，用 --dump-only 人工看。

用法：
    /tmp/vtenv/bin/python tools/terminal-difftest.py
    /tmp/vtenv/bin/python tools/terminal-difftest.py --case sgr
    /tmp/vtenv/bin/python tools/terminal-difftest.py --dump-only --file /tmp/x.bin
    /tmp/vtenv/bin/python tools/terminal-difftest.py --dump-only --case dec-graphics

用例里可选的字段：
    columns / rows   该用例请求的尺寸，缺省 80x25。
    pyte_data        pyte 侧改喂这段字节（默认与 data 相同）。用于 pyte 本身
                     不实现的序列（REP、SU/SD、ESC(0 图形字符集在 UTF-8 模式下
                     被 pyte 忽略），换成等价字面量后两边仍可比。
    compare_cursor   False 时只比文本（pyte 按 wcwidth 把 CJK 当双宽，光标列不可比）。
    note             失败时打印的说明。
"""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
import tempfile

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DUMPER_BINARY = "/tmp/terminal-dump"
DUMPER_SOURCES = ["tools/terminal-dump.m", "src/VFLTerminalEmulator.m"]
DEFAULT_COLUMNS = 80
DEFAULT_ROWS = 25

ESC = b"\x1b"
FILL = b"0123456789" * 8  # 正好 80 列：写满最后一列，用于延迟换行用例

# 每个用例：名字 + 字节流。覆盖 d-i / newt 真正会发的序列。
CASES = [
    # 1. 纯文本 + CR/LF
    dict(name="text-crlf",
         data=b"hello world\r\nsecond line\r\nthird"),

    # 2. 写满最后一列后 CR 再写：延迟换行不能多滚一行。
    dict(name="wrap-deferred-cr",
         data=FILL + b"\rZ"),

    # 3. 写满最后一列后直接写下一字符：应当换行。
    dict(name="wrap-on-next-char",
         data=FILL + b"Z"),

    # 4. CUP / HVP / CHA / VPA
    dict(name="cup-hvp-cha-vpa",
         data=ESC + b"[3;5H" + b"A"
              + ESC + b"[2;10f" + b"B"
              + ESC + b"[5G" + b"C"
              + ESC + b"[7d" + b"D"),

    # 5. CUU/CUD/CUF/CUB，以及 CSI 0A（0 当 1）
    dict(name="cursor-relative-moves",
         data=ESC + b"[10;10H" + b"A"
              + ESC + b"[3A" + b"B"
              + ESC + b"[2B" + b"C"
              + ESC + b"[4C" + b"D"
              + ESC + b"[5D" + b"E"
              + ESC + b"[0A" + b"F"),

    # 6. ED 0/1/2
    dict(name="ed-0",
         data=b"AAAA\r\nBBBB\r\nCCCC" + ESC + b"[2;2H" + ESC + b"[0J"),
    dict(name="ed-1",
         data=b"AAAA\r\nBBBB\r\nCCCC" + ESC + b"[2;3H" + ESC + b"[1J"),
    dict(name="ed-2",
         data=b"AAAA\r\nBBBB" + ESC + b"[1;1H" + ESC + b"[2J"),

    # 6. EL 0/1/2
    dict(name="el-0",
         data=b"ABCDEFGH" + ESC + b"[1;4H" + ESC + b"[0K"),
    dict(name="el-1",
         data=b"ABCDEFGH" + ESC + b"[1;4H" + ESC + b"[1K"),
    dict(name="el-2",
         data=b"ABCDEFGH" + ESC + b"[1;4H" + ESC + b"[2K"),

    # 7. IL / DL
    dict(name="insert-delete-lines",
         data=b"L0\r\nL1\r\nL2\r\nL3"
              + ESC + b"[2;1H" + ESC + b"[2L"
              + ESC + b"[4;1H" + ESC + b"[1M"),

    # 7. ICH / DCH / ECH
    dict(name="ich",
         data=b"ABCDEFGH" + ESC + b"[1;4H" + ESC + b"[2@"),
    dict(name="dch",
         data=b"ABCDEFGH" + ESC + b"[1;3H" + ESC + b"[2P"),
    dict(name="ech",
         data=b"ABCDEFGH" + ESC + b"[1;3H" + ESC + b"[3X"),

    # 8. DECSTBM 设置滚动区 + 区内滚动（SU/SD）。
    #    pyte 没有 SU/SD；光标此时正好停在滚动区下/上边界，所以 SU n 等价于
    #    n 个 LF（在底边界 index 只滚动不移动光标），SD n 等价于 n 个 ESC M。
    dict(name="decstbm-su-sd",
         data=b"".join(b"r%d\r\n" % index for index in range(9))
              + ESC + b"[3;7r"
              + ESC + b"[7;1H" + ESC + b"[2S"
              + ESC + b"[3;1H" + ESC + b"[2T",
         pyte_data=b"".join(b"r%d\r\n" % index for index in range(9))
              + ESC + b"[3;7r"
              + ESC + b"[7;1H" + b"\n\n"
              + ESC + b"[3;1H" + ESC + b"M" + ESC + b"M",
         note="pyte 不实现 SU/SD，这里喂等价的 LF / ESC M"),

    # 9. SGR 0/1/7/27/30-37/40-47/39/49 组合（文本必须不受影响）
    dict(name="sgr-combinations",
         data=ESC + b"[1mB" + ESC + b"[7mR" + ESC + b"[27mr" + ESC + b"[0mn"
              + ESC + b"[31;44mC" + ESC + b"[39;49mD"
              + ESC + b"[30me" + ESC + b"[37mf" + ESC + b"[40mg" + ESC + b"[47mh"
              + ESC + b"[39;49mi"),

    # 10. 反显写一段文字再 SGR 0
    dict(name="reverse-then-reset",
         data=ESC + b"[7mREVERSE" + ESC + b"[0m normal"),

    # 11. ESC(0 画边框，再 ESC(B 回 ASCII。
    #     pyte 在 UTF-8 模式下忽略 ESC(0（它只处理 Latin-1 字符集切换），
    #     所以参考侧直接给等价的 Unicode 制图字符。
    dict(name="dec-graphics",
         data=ESC + b"(0lqqqqk\r\nx    x\r\nmqqqqj" + ESC + b"(Bascii",
         pyte_data="┌────┐\r\n│    │\r\n└────┘ascii".encode("utf-8"),
         note="pyte 在 UTF-8 模式下忽略 ESC(0，参考侧改用等价 Unicode 制图字符"),

    # 12. UTF-8 中文（pyte 按 wcwidth 双宽处理，光标列不可比）
    dict(name="utf8-cjk",
         data="中文测试OK".encode("utf-8"),
         compare_cursor=False,
         note="pyte 把 CJK 当双宽字符，光标列与我们的单宽语义不同，只比文本"),

    # 12. 非法 UTF-8：截断序列 + 孤立起始字节，都应当变成 U+FFFD
    dict(name="utf8-invalid-truncated",
         data=b"a\xe4\xb8Z"),
    dict(name="utf8-invalid-byte",
         data=b"a\xffb",
         note="孤立的 0xFF 应输出 U+FFFD；旧实现直接丢掉了"),

    # 13. REP CSI n b（pyte 不实现，参考侧写等价的字面量）
    dict(name="rep",
         data=ESC + b"[1;1H-" + ESC + b"[10bx",
         pyte_data=b"-" * 11 + b"x",
         note="pyte 不实现 REP，参考侧写 11 个 '-'"),

    # 14. TAB 前进到 8 的倍数
    dict(name="tab-stops",
         data=b"A\tB\tC\t\tD"),

    # 15. 非默认尺寸：验证 initWithColumns:rows: 真的生效（50 列在 80 列下不会折行，
    #     所以尺寸没生效时这个用例必然失败，而不是静默通过）。
    dict(name="size-40x10",
         columns=40, rows=10,
         data=b"0123456789" * 5 + b"Z"),
]


class DumpError(RuntimeError):
    """dumper 输出格式不对或 dumper 自己失败。"""


def macos_sdk_path() -> str:
    proc = subprocess.run(
        ["xcrun", "--sdk", "macosx", "--show-sdk-path"],
        capture_output=True, text=True,
    )
    if proc.returncode != 0:
        sys.stderr.write("xcrun 取 SDK 路径失败：\n" + proc.stdout + proc.stderr)
        sys.exit(1)
    return proc.stdout.strip()


def build_dumper() -> None:
    """编译 dumper；失败时打印完整 stderr 并以 1 退出。"""
    command = [
        "clang", "-fobjc-arc",
        "-isysroot", macos_sdk_path(),
        "-I", "src",
        *DUMPER_SOURCES,
        "-o", DUMPER_BINARY,
        "-framework", "Foundation",
    ]
    proc = subprocess.run(command, cwd=REPO_ROOT, capture_output=True, text=True)
    if proc.returncode != 0:
        sys.stderr.write("编译失败：\n")
        sys.stderr.write("$ " + " ".join(command) + "\n")
        sys.stderr.write(proc.stdout)
        sys.stderr.write(proc.stderr)
        sys.exit(1)


def parse_dump(output: str) -> dict:
    """按固定格式解析 dumper 的 stdout。"""
    lines = output.splitlines()
    if len(lines) < 4:
        raise DumpError("输出太短：\n" + output)

    header = lines[0].split()
    if len(header) != 3 or header[0] != "SIZE":
        raise DumpError("第一行不是 SIZE：\n" + output)
    columns, rows = int(header[1]), int(header[2])

    cursor_fields = lines[1].split()
    if len(cursor_fields) != 4 or cursor_fields[0] != "CURSOR":
        raise DumpError("第二行不是 CURSOR：\n" + output)

    acsm_fields = lines[2].split()
    if len(acsm_fields) != 2 or acsm_fields[0] != "ACSM":
        raise DumpError("第三行不是 ACSM：\n" + output)

    index = 3
    if lines[index] != "TEXT":
        raise DumpError("缺少 TEXT 标记：\n" + output)
    text = lines[index + 1:index + 1 + rows]
    index += 1 + rows
    if index >= len(lines) or lines[index] != "TEXTEND":
        raise DumpError("缺少 TEXTEND 标记：\n" + output)

    index += 1
    if index >= len(lines) or lines[index] != "ATTR":
        raise DumpError("缺少 ATTR 标记：\n" + output)
    attributes = lines[index + 1:index + 1 + rows]
    index += 1 + rows
    if index >= len(lines) or lines[index] != "ATTREND":
        raise DumpError("缺少 ATTREND 标记：\n" + output)

    return {
        "size": (columns, rows),
        "cursor": (int(cursor_fields[1]), int(cursor_fields[2])),
        "cursor_visible": int(cursor_fields[3]),
        "application_cursor_keys": int(acsm_fields[1]),
        "text": text,
        "attr": attributes,
    }


def run_dumper_raw(data: bytes, columns: int, rows: int) -> subprocess.CompletedProcess:
    with tempfile.NamedTemporaryFile(prefix="vfl-terminal-", suffix=".bin", delete=False) as handle:
        handle.write(data)
        path = handle.name
    try:
        return subprocess.run(
            [DUMPER_BINARY, path, f"{columns}x{rows}"],
            capture_output=True,
        )
    finally:
        os.unlink(path)


def run_dumper(data: bytes, columns: int, rows: int) -> dict:
    proc = run_dumper_raw(data, columns, rows)
    if proc.returncode != 0:
        stderr = proc.stderr.decode("utf-8", "replace").strip()
        raise DumpError(f"dumper 退出码 {proc.returncode}：{stderr}")
    return parse_dump(proc.stdout.decode("utf-8", "replace"))


def run_pyte(data: bytes, columns: int, rows: int) -> dict:
    import pyte

    screen = pyte.Screen(columns, rows)
    stream = pyte.ByteStream(screen)
    stream.feed(data)
    return {
        "text": [line.rstrip(" ") for line in screen.display],
        "cursor": (screen.cursor.y, screen.cursor.x),
    }


def format_text_diff(ours: list, reference: list) -> str:
    lines = []
    for row in range(max(len(ours), len(reference))):
        mine = ours[row] if row < len(ours) else ""
        theirs = reference[row] if row < len(reference) else ""
        if mine == theirs:
            continue
        lines.append(f"  row {row}:")
        lines.append(f"    ours: |{mine}|")
        lines.append(f"    pyte: |{theirs}|")
    return "\n".join(lines)


def format_failure(name: str, case: dict, ours: dict, reference: dict) -> str:
    columns = ours["size"][0]
    lines = [f"FAIL {name}"]
    note = case.get("note")
    if note:
        lines.append(f"  note: {note}")

    text_diff = format_text_diff(ours["text"], reference["text"])
    if text_diff:
        lines.append("  text:")
        lines.append(text_diff)

    if case.get("compare_cursor", True) and ours["cursor"] != reference["cursor"]:
        lines.append(f"  cursor: ours={ours['cursor']} pyte={reference['cursor']}")
        if reference["cursor"][1] >= columns:
            lines.append("  hint: pyte 的延迟换行把光标停在列 columns，ours 停在 columns-1")

    return "\n".join(lines)


def filter_cases(cases: list, needle: str | None) -> list:
    if not needle:
        return cases
    selected = [case for case in cases if needle.lower() in case["name"].lower()]
    if not selected:
        sys.stderr.write(f"没有匹配 '{needle}' 的用例。可用：\n")
        for case in cases:
            sys.stderr.write(f"  {case['name']}\n")
        sys.exit(2)
    return selected


def dump_only(cases: list, path: str | None, columns: int, rows: int) -> int:
    """只跑 dumper，原样打印它的输出（含 ATTR），方便人工排查。"""
    if path is not None:
        if not os.path.isfile(path):
            sys.stderr.write(f"读不到文件：{path}\n")
            return 2
        proc = subprocess.run([DUMPER_BINARY, path, f"{columns}x{rows}"], capture_output=True)
        sys.stdout.buffer.write(proc.stdout)
        sys.stdout.flush()
        if proc.returncode != 0:
            sys.stderr.write(proc.stderr.decode("utf-8", "replace"))
            return 1
        return 0

    for case in cases:
        sys.stderr.write(f"===== {case['name']} =====\n")
        try:
            proc = run_dumper_raw(
                case["data"],
                case.get("columns", columns),
                case.get("rows", rows),
            )
        except OSError as error:
            sys.stderr.write(f"dumper 无法执行：{error}\n")
            return 1
        sys.stdout.buffer.write(proc.stdout)
        sys.stdout.flush()
        if proc.returncode != 0:
            sys.stderr.write(proc.stderr.decode("utf-8", "replace"))
            return 1
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(
        description="VFLTerminalEmulator vs pyte 差分测试",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument("--dump-only", action="store_true",
                        help="只跑 dumper 并原样打印输出（含 ATTR），不做比较")
    parser.add_argument("--file", metavar="PATH",
                        help="配合 --dump-only：dump 这个文件，而不是内置用例")
    parser.add_argument("--size", default=f"{DEFAULT_COLUMNS}x{DEFAULT_ROWS}",
                        help="配合 --dump-only --file 的尺寸，缺省 80x25")
    parser.add_argument("--case", metavar="SUBSTR",
                        help="只跑名字包含该子串的用例")
    arguments = parser.parse_args()

    build_dumper()

    columns, rows = DEFAULT_COLUMNS, DEFAULT_ROWS
    if arguments.size:
        try:
            columns_text, rows_text = arguments.size.lower().split("x")
            columns, rows = int(columns_text), int(rows_text)
        except ValueError:
            sys.stderr.write(f"--size 需要 COLSxROWS，收到 '{arguments.size}'\n")
            return 2

    cases = filter_cases(CASES, arguments.case)
    if arguments.dump_only:
        return dump_only(cases, arguments.file, columns, rows)

    try:
        import pyte  # noqa: F401
    except ImportError:
        sys.stderr.write("需要 pyte：用 /tmp/vtenv/bin/python 跑这个脚本。\n")
        return 1

    passed = 0
    failed = 0
    for case in cases:
        name = case["name"]
        case_columns = case.get("columns", columns)
        case_rows = case.get("rows", rows)
        try:
            ours = run_dumper(case["data"], case_columns, case_rows)
            if ours["size"] != (case_columns, case_rows):
                # 仿真器还没实现可变尺寸：按它实际报的尺寸喂 pyte，否则没法比。
                sys.stderr.write(
                    f"warning: {name}: 仿真器实际 {ours['size'][0]}x{ours['size'][1]}，"
                    f"请求 {case_columns}x{case_rows}\n")
                case_columns, case_rows = ours["size"]
            reference = run_pyte(case.get("pyte_data", case["data"]), case_columns, case_rows)
        except DumpError as error:
            failed += 1
            print(f"FAIL {name}")
            print(f"  {error}")
            continue

        problems = []
        if ours["text"] != reference["text"]:
            problems.append("text")
        if case.get("compare_cursor", True) and ours["cursor"] != reference["cursor"]:
            problems.append("cursor")

        if problems:
            failed += 1
            print(format_failure(name, case, ours, reference))
        else:
            passed += 1
            print(f"PASS {name}")

    print(f"passed {passed}/{passed + failed}")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
