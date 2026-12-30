#!/bin/bash
# 给 layout 里的 GPU 动态库补签名：iOS 上未签名的 dylib 即使 dlopen 成功，代码页也不可执行。
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
LDID="$ROOT/tools/ldid"
n=0
while IFS= read -r -d '' f; do
  "$LDID" -S "$f"
  n=$((n + 1))
done < <(find "$ROOT/layout/var/mobile/Media/VFL/gpu" -name '*.dylib' -print0)
echo "signed $n dylibs"
# 校验：每个 dylib 都要有 LC_CODE_SIGNATURE
python3 - "$ROOT" <<'PY'
import glob, struct, sys
root = sys.argv[1]
for p in glob.glob(root + '/layout/var/mobile/Media/VFL/gpu/**/*.dylib', recursive=True):
    d = open(p, 'rb').read(0x4000)
    off, signed = 32, False
    for _ in range(struct.unpack('<I', d[16:20])[0]):
        cmd, size = struct.unpack('<II', d[off:off + 8])
        if cmd == 0x1d:
            signed = True
        off += size
    if not signed:
        raise SystemExit('unsigned dylib: ' + p)
PY
