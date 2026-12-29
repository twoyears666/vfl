#!/bin/sh
cat > /tmp/chvt.c <<'EOF'
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#define VT_ACTIVATE 0x5606
int main(int argc, char**argv){
 int fd=open("/dev/tty0",O_RDWR); if(fd<0){perror("tty0");return 1;}
 int vt=atoi(argv[1]);
 int r=ioctl(fd,VT_ACTIVATE,vt); printf("VT_ACTIVATE %d -> %d\n",vt,r);
 close(fd); return r;
}
EOF

gcc -O2 -o /tmp/chvt /tmp/chvt.c
echo test1234 | sudo -S /tmp/chvt 3
sleep 3
echo test1234 | sudo -S /tmp/fb0
cat /sys/class/tty/tty0/active
