#!/bin/sh
cat > /tmp/cap.c <<'EOF'
#include <stdio.h>
typedef struct _XDisplay Display;
typedef unsigned long Window;
extern Display *XOpenDisplay(const char *);
extern Window XDefaultRootWindow(Display *);
extern void *XGetImage(Display *, Window, int, int, unsigned int, unsigned int, unsigned long, int);
extern void XDestroyImage(void *);
extern void XCloseDisplay(Display *);
int main(void) {
    Display *d = XOpenDisplay(NULL);
    if (!d) return 1;
    void *img = XGetImage(d, XDefaultRootWindow(d), 0, 0, 1600, 1200, ~0UL, 2);
    if (!img) return 2;
    int w = *(int*)img, h = *(int*)((char*)img+4);
    char *data = *(char**)((char*)img+16);
    int bpl = *(int*)((char*)img+44), bpp = *(int*)((char*)img+48)/8;
    FILE *f = fopen("/tmp/gui.ppm", "wb");
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int y=0;y<h;++y) for (int x=0;x<w;++x) {
        unsigned char *p=(unsigned char*)data+y*bpl+x*bpp;
        fwrite(p+2,1,1,f); fwrite(p+1,1,1,f); fwrite(p,1,1,f);
    }
    fclose(f); XDestroyImage(img); XCloseDisplay(d); return 0;
}
EOF
gcc -O2 -o /tmp/cap /tmp/cap.c -l:libX11.so.6 2>&1|head -3
P=$(pgrep -f kwin_x11 | head -1)
export DISPLAY=:0 XAUTHORITY=$(tr '\0' '\n' < /proc/$P/environ | sed -n 's/^XAUTHORITY=//p')
/tmp/cap; echo "CAP=$?"
wget -q --timeout=20 --post-file=/tmp/gui.ppm http://192.168.64.1:8900/upload -O /tmp/up.out 2>&1
echo "UP=$?"; cat /tmp/up.out
