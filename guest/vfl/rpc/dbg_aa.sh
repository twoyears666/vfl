#!/bin/sh
cat > /etc/apparmor.d/local/Xorg <<'EOF'
  # VFL GPU 桥：Xorg/zink 需要 vsock 和 dma-buf 设备
  network vsock,
  /dev/dri/** rw,
  /opt/vfl/** r,
  /home/test/vk2/** r,
EOF
apparmor_parser -r /etc/apparmor.d/Xorg 2>&1 | head -5
echo AA_RELOADED
