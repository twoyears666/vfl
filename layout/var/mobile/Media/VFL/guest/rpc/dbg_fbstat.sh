#!/bin/sh
cat > /tmp/fbstat.c <<'EOF'
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdint.h>
#define FBIOGET_VSCREENINFO 0x4600
struct fb_var { uint32_t xres,yres,xres_v,yres_v,xoffset,yoffset,bits_per_pixel,grayscale; };
int main(void){
 int fd=open("/dev/fb0",O_RDONLY); struct fb_var v; ioctl(fd,FBIOGET_VSCREENINFO,&v);
 unsigned char *buf=malloc((size_t)v.xres*v.yres*4);
 read(fd,buf,(size_t)v.xres*v.yres*4);
 int minx=9999,miny=9999,maxx=-1,maxy=-1; long nb=0, bright=0;
 for(uint32_t y=0;y<v.yres;++y) for(uint32_t x=0;x<v.xres;++x){
  unsigned char*p=buf+((size_t)y*v.xres+x)*4;
  if(p[0]|p[1]|p[2]){nb++; if((int)x<minx)minx=(int)x; if((int)x>maxx)maxx=(int)x; if((int)y<miny)miny=(int)y; if((int)y>maxy)maxy=(int)y;
   if(p[0]+p[1]+p[2]>300) bright++;}
 }
 printf("nonblack=%ld bright=%ld bbox=(%d,%d)-(%d,%d)\n",nb,bright,minx,miny,maxx,maxy);
 /* 取 4 个角/中心像素 */
 uint32_t pts[5][2]={{10,10},{800,600},{1590,10},{10,1190},{800,100}};
 for(int i=0;i<5;i++){unsigned char*p=buf+((size_t)pts[i][1]*v.xres+pts[i][0])*4;
  printf("px(%u,%u)=%u,%u,%u\n",pts[i][0],pts[i][1],p[0],p[1],p[2]);}
}
EOF
gcc -O2 -o /tmp/fbstat /tmp/fbstat.c
echo test1234 | sudo -S /tmp/fbstat
