#define _GNU_SOURCE
#include <stdio.h>
#include <dlfcn.h>
#include <stdint.h>
#include <errno.h>
int drmModeAddFB2(int fd, uint32_t w, uint32_t h, uint32_t fmt,
    const uint32_t handles[4], const uint32_t pitches[4], const uint32_t offsets[4],
    uint32_t *fb, uint32_t flags) {
    static int (*real)(int,uint32_t,uint32_t,uint32_t,const uint32_t[4],const uint32_t[4],const uint32_t[4],uint32_t*,uint32_t);
    if (!real) real = dlsym(RTLD_NEXT, "drmModeAddFB2");
    errno = 0;
    int r = real(fd,w,h,fmt,handles,pitches,offsets,fb,flags);
    int e = errno;
    fprintf(stderr, "[FBSHIM2] AddFB2 %ux%u fmt=0x%x h=%u p=%u off=%u flags=0x%x -> %d errno=%d\n",
            w,h,fmt,handles[0],pitches[0],offsets[0],flags,r,e);
    return r;
}
int drmModeAddFB(int fd, uint32_t w, uint32_t h, uint8_t depth, uint8_t bpp,
    uint32_t pitch, uint32_t handle, uint32_t *fb) {
    static int (*real)(int,uint32_t,uint32_t,uint8_t,uint8_t,uint32_t,uint32_t,uint32_t*);
    if (!real) real = dlsym(RTLD_NEXT, "drmModeAddFB");
    errno = 0;
    int r = real(fd,w,h,depth,bpp,pitch,handle,fb);
    int e = errno;
    fprintf(stderr, "[FBSHIM2] AddFB %ux%u depth=%u bpp=%u p=%u h=%u -> %d errno=%d\n",
            w,h,depth,bpp,pitch,handle,r,e);
    return r;
}
int drmModeAddFB2WithModifiers(int fd, uint32_t w, uint32_t h, uint32_t fmt,
    const uint32_t handles[4], const uint32_t pitches[4], const uint32_t offsets[4],
    const uint64_t modifiers[4], uint32_t *fb, uint32_t flags) {
    static int (*real)(int,uint32_t,uint32_t,uint32_t,const uint32_t[4],const uint32_t[4],const uint32_t[4],const uint64_t[4],uint32_t*,uint32_t);
    if (!real) real = dlsym(RTLD_NEXT, "drmModeAddFB2WithModifiers");
    errno = 0;
    int r = real(fd,w,h,fmt,handles,pitches,offsets,modifiers,fb,flags);
    int e = errno;
    fprintf(stderr, "[FBSHIM2] AddFB2WM %ux%u fmt=0x%x h=%u p=%u mod=0x%llx flags=0x%x -> %d errno=%d\n",
            w,h,fmt,handles[0],pitches[0],(unsigned long long)modifiers[0],flags,r,e);
    return r;
}
