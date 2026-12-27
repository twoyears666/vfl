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
int main(void) {
    Display *d = XOpenDisplay(NULL);
    if (!d) { printf("no display\n"); return 1; }
    void *img = XGetImage(d, XDefaultRootWindow(d), 0, 0, 1600, 1200, ~0UL, 2);
    if (!img) { printf("XGetImage failed\n"); return 1; }
    int w = *(int*)img, h = *(int*)((char*)img+4);
    char *data = *(char**)((char*)img+16);
    int bpl = *(int*)((char*)img+44), bpp = *(int*)((char*)img+48)/8;
    long nb=0;
    for (int y=0;y<h;++y) for (int x=0;x<w;++x) {
        unsigned char *p=(unsigned char*)data+y*bpl+x*bpp;
        if (p[0]|p[1]|p[2]) ++nb;
    }
    printf("img %dx%d nonblack=%ld/%ld (%.2f%%)\n", w,h,nb,(long)w*h,100.0*nb/((double)w*h));
    XDestroyImage(img); XCloseDisplay(d); return 0;
}
EOF
gcc -O2 -o /tmp/pix /tmp/pix.c -Wl,--no-as-needed -l:libX11.so.6 2>&1|head -3
P=$(pgrep -f kwin_x11 | head -1)
export DISPLAY=:0 XAUTHORITY=$(tr '\0' '\n' < /proc/$P/environ | sed -n 's/^XAUTHORITY=//p')
echo "--- pixel:"; /tmp/pix
echo "--- procs:"; pgrep -af 'Xorg|kwin_x11|plasmashell' | head -4
echo PIX_DONE
