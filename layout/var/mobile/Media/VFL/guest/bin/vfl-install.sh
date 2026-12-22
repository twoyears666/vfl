#!/bin/sh
# VFL GPU 加速 guest 侧安装脚本。
# 检测发行版/库路径，复制库和 ICD manifest，创建 vfl-run 软链接。
set -e

VFL_ROOT="${VFL_ROOT:-/opt/vfl}"
[ "$(id -u)" -eq 0 ] || { echo "需要 root" >&2; exit 1; }

echo "[vfl-install] 安装到 $VFL_ROOT"
mkdir -p "$VFL_ROOT/bin" "$VFL_ROOT/lib" "$VFL_ROOT/share/vulkan/icd.d" "$VFL_ROOT/etc"

# 检测 libdir（用于 32 位兼容库，如果需要）
if command -v ldconfig >/dev/null 2>&1; then
    LIBDIR=$(ldconfig -p 2>/dev/null | grep -m1 'libc\.so\.6' | awk '{print $NF}' | xargs dirname)
    echo "[vfl-install] 检测到 libdir=$LIBDIR"
fi

# 创建 ICD manifest（library_path 用绝对路径，跨发行版通用）
cat > "$VFL_ROOT/share/vulkan/icd.d/vfl_icd.json" <<JSON
{
  "file_format_version": "1.0.0",
  "ICD": {
    "library_path": "$VFL_ROOT/lib/libvulkan_vfl.so",
    "api_version": "1.3.0"
  }
}
JSON

ln -sf "$VFL_ROOT/bin/vfl-run" /usr/local/bin/vfl-run
echo "[vfl-install] 完成。用法: vfl-run <游戏命令>"
