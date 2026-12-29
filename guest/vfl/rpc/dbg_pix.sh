#!/bin/sh
cat > /tmp/pix.c <<'EOF'
#include <stdio.h>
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
A=$(ls /run/sddm/xauth_*|head -1); DISPLAY=:0 XAUTHORITY=$A /tmp/pix
