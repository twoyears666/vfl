#!/bin/sh
cat > /tmp/pitchshim.c <<'EOF'
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <stdint.h>
int drmModeAddFB(int fd, uint32_t w, uint32_t h, uint8_t depth, uint8_t bpp,
                 uint32_t pitch, uint32_t handle, uint32_t *fb) {
    static int (*real)(int,uint32_t,uint32_t,uint8_t,uint8_t,uint32_t,uint32_t,uint32_t*);
    if (!real) real = dlsym(RTLD_NEXT, "drmModeAddFB");
    int r = real(fd,w,h,depth,bpp,pitch,handle,fb);
    FILE *f = fopen("/tmp/addfb.log", "a");
    if (f) { fprintf(f, "%ux%u depth=%u bpp=%u pitch=%u handle=%u -> %d\n", w,h,depth,bpp,pitch,handle,r); fclose(f); }
    return r;
}
EOF
gcc -shared -fPIC -O2 -o /tmp/pitchshim.so /tmp/pitchshim.c -ldl
grep -qxF /tmp/pitchshim.so /etc/ld.so.preload || echo /tmp/pitchshim.so >> /etc/ld.so.preload
echo test1234 | sudo -S sh -c 'rm -f /tmp/addfb.log; systemctl restart sddm'
sleep 18
echo test1234 | sudo -S sh -c 'head -5 /tmp/addfb.log; echo ---; grep -c "failed to add fb" /var/log/Xorg.0.log'
