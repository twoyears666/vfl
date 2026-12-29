#!/bin/sh
cat > /tmp/fb0.c <<'EOF'
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdint.h>
#define FBIOGET_VSCREENINFO 0x4600
struct fb_var { uint32_t xres,yres,xres_v,yres_v,xoffset,yoffset,bits_per_pixel,grayscale; };
int main(void){
 int fd=open("/dev/fb0",O_RDONLY); if(fd<0){perror("open");return 1;}
 struct fb_var v; if(ioctl(fd,FBIOGET_VSCREENINFO,&v)){perror("ioctl");return 1;}
 printf("fb %ux%u bpp=%u\n",v.xres,v.yres,v.bits_per_pixel);
 unsigned char *buf=malloc((size_t)v.xres*v.yres*4);
 if(read(fd,buf,(size_t)v.xres*v.yres*4)<=0){perror("read");return 1;}
 long nb=0; for(size_t i=0;i<(size_t)v.xres*v.yres*4;i+=4) if(buf[i]|buf[i+1]|buf[i+2]) ++nb;
 printf("nonblack=%ld (%.2f%%)\n",nb,100.0*nb/(v.xres*v.yres));
}
EOF
gcc -O2 -o /tmp/fb0 /tmp/fb0.c
echo test1234 | sudo -S /tmp/fb0
