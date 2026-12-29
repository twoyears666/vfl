#!/bin/sh
echo test1234 | sudo -S sh -c 'sed -i s/GALLIUM_DRIVER=zink/GALLIUM_DRIVER=llvmpipe/ /etc/systemd/system/sddm.service.d/10-vfl-gpu.conf; cat > /etc/X11/xorg.conf.d/10-vfl-shadow.conf <<EOF
Section "Device"
Identifier "vfl"
Driver "modesetting"
Option "ShadowFB" "true"
EndSection
EOF
systemctl daemon-reload; systemctl restart sddm'
sleep 40
echo "=== xauth & Xorg ==="
echo test1234 | sudo -S sh -c 'ls /run/sddm/xauth_*; grep -iE "ShadowFB|glamor|using initial mode" /var/log/Xorg.0.log | tail -4; pgrep -af "kwin_x11|plasmashell" | head -2'
echo "=== XGetImage ==="
cat > /tmp/pix.c <<'EOF'
#include <stdio.h>
#include <stdlib.h>
typedef struct _XDisplay Display;
typedef unsigned long Window;
extern Display *XOpenDisplay(const char *);
extern Window XDefaultRootWindow(Display *);
extern void *XGetImage(Display *, Window, int, int, unsigned int, unsigned int, unsigned long, int);
extern void XDestroyImage(void *);
extern void XCloseDisplay(Display *);
int main(void){
 Display *d=XOpenDisplay(NULL); if(!d){printf("no display\n");return 1;}
 void *im=XGetImage(d,XDefaultRootWindow(d),0,0,800,600,~0UL,2);
 if(!im){printf("img fail\n");return 1;}
 int w=*(int*)im,h=*(int*)((char*)im+4);
 char *data=*(char**)((char*)im+16); int bpl=*(int*)((char*)im+44),bpp=*(int*)((char*)im+48)/8;
 long nb=0;
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){unsigned char*p=(unsigned char*)data+y*bpl+x*bpp;if(p[0]|p[1]|p[2])++nb;}
 printf("img %dx%d nonblack=%ld (%.2f%%)\n",w,h,nb,100.0*nb/(w*h));
 XDestroyImage(im);XCloseDisplay(d);return 0;
}
EOF
gcc -O2 -o /tmp/pix /tmp/pix.c -l:libX11.so.6
echo test1234 | sudo -S sh -c 'A=$(ls -t /run/sddm/xauth_*|head -1); DISPLAY=:0 XAUTHORITY=$A /tmp/pix'
echo LLVMPIPE_TEST_DONE
