#!/usr/bin/env python3
"""极简 dpkg-deb 兼容层，只用 Python 标准库。

背景：GitHub Actions 的 macos-15-intel 是 Tier 3 runner，`brew install dpkg`
会从源码编译 openssl/libunistring，耗时十几分钟且经常超时。deb 的格式本身很
简单（ar 容器 + control.tar.gz + data.tar.xz），这里实现 Theos 与 CI 校验实际
用到的四个子命令：

  build <staging_dir> <out.deb>   —— 等价于 dpkg-deb -b
  field <deb> <field>            —— 等价于 dpkg-deb -f
  contents <deb>                 —— 等价于 dpkg-deb -c
  extract_control <deb> <dir>    —— 等价于 dpkg-deb -e
  extract_data <deb> <dir>       —— 等价于 dpkg-deb -R

wrapper `tools/dpkg-deb` 会剥掉 -Z<压缩> 等 Theos 传的标志再转到这里。
"""

import io
import os
import stat
import sys
import tarfile


def read_ar(path):
    """读 ar 容器，返回 [(name, bytes)]，保持顺序。"""
    with open(path, "rb") as handle:
        magic = handle.read(8)
        if magic != b"!<arch>\n":
            raise ValueError("不是 ar 文件: %s" % path)
        members = []
        while True:
            header = handle.read(60)
            if len(header) < 60:
                break
            if not header.strip(b" "):
                break
            name = header[:16].decode("ascii", "replace").strip().rstrip("/")
            try:
                size = int(header[48:58].decode("ascii").strip())
            except ValueError as error:
                raise ValueError("ar header 损坏: %s" % error)
            data = handle.read(size)
            if size % 2:
                handle.read(1)
            members.append((name, data))
        return members


def write_ar(path, members):
    """写 ar 容器，成员名短的直接用 16 字节定长头。"""
    with open(path, "wb") as handle:
        handle.write(b"!<arch>\n")
        for name, data in members:
            header = "%-16s%-12s%-6s%-6s%-8s%-10d`\n" % (
                name, "0", "0", "0", "100644", len(data))
            handle.write(header.encode("ascii"))
            handle.write(data)
            if len(data) % 2:
                handle.write(b"\n")


def make_tar(directory, arc_prefix, compression, skip=()):
    """把目录打成 tar.gz / tar.xz；skip 里的顶层名字不打进去。"""
    buffer = io.BytesIO()
    with tarfile.open(fileobj=buffer, mode="w:" + compression) as archive:
        for root, dirs, files in os.walk(directory):
            dirs.sort()
            files.sort()
            relative = os.path.relpath(root, directory)
            if relative == ".":
                dirs[:] = [name for name in dirs if name not in skip]
            for name in files:
                if relative == "." and name in skip:
                    continue
                full = os.path.join(root, name)
                arcname = name if relative == "." else os.path.join(relative, name)
                if arc_prefix:
                    arcname = os.path.join(arc_prefix, arcname)
                archive.add(full, arcname=arcname, recursive=False)
    return buffer.getvalue()


def find_member(members, prefix):
    for name, data in members:
        if name.startswith(prefix):
            return data
    raise KeyError("deb 里找不到 %s*" % prefix)


def command_build(staging, output):
    if not os.path.isdir(staging):
        raise SystemExit("staging 目录不存在: %s" % staging)
    debian = os.path.join(staging, "DEBIAN")
    if not os.path.isdir(debian):
        raise SystemExit("staging 里没有 DEBIAN/: %s" % staging)

    control = make_tar(debian, "", "gz")
    data = make_tar(staging, "", "xz", skip=("DEBIAN",))
    write_ar(output, [
        ("debian-binary", b"2.0\n"),
        ("control.tar.gz", control),
        ("data.tar.xz", data),
    ])
    print("built", output)


def control_data(members):
    raw = find_member(members, "control.tar")
    with tarfile.open(fileobj=io.BytesIO(raw), mode="r:*") as archive:
        for item in archive.getmembers():
            if os.path.basename(item.name) == "control":
                return archive.extractfile(item).read()
    raise KeyError("control.tar 里没有 control 文件")


def command_field(deb, field):
    value = ""
    for line in control_data(read_ar(deb)).decode("utf-8", "replace").splitlines():
        if ":" in line and line.split(":", 1)[0].strip().lower() == field.lower():
            value = line.split(":", 1)[1].strip()
            break
    print(value)
    if not value:
        raise SystemExit(1)


def command_contents(deb):
    raw = find_member(read_ar(deb), "data.tar")
    with tarfile.open(fileobj=io.BytesIO(raw), mode="r:*") as archive:
        for item in archive.getmembers():
            mode = stat.filemode(item.mode)
            print("%s %d/%d %8d %s" % (
                mode, item.uid, item.gid, item.size, item.name))


def extract_tar_member(members, prefix, destination):
    raw = find_member(members, prefix)
    os.makedirs(destination, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(raw), mode="r:*") as archive:
        archive.extractall(destination)


def main(argv):
    if not argv:
        raise SystemExit(__doc__)
    command = argv[0]
    if command == "build":
        command_build(argv[1], argv[2])
    elif command == "field":
        command_field(argv[1], argv[2])
    elif command == "contents":
        command_contents(argv[1])
    elif command == "extract_control":
        extract_tar_member(read_ar(argv[1]), "control.tar", argv[2])
    elif command == "extract_data":
        extract_tar_member(read_ar(argv[1]), "data.tar", argv[2])
    else:
        raise SystemExit("未知命令: %s" % command)


if __name__ == "__main__":
    main(sys.argv[1:])
