/* gbm_bo_create 最小测试（无头文件，dlopen） */
#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <errno.h>

int main(void) {
    int fd = open("/dev/dri/card0", O_RDWR);
    printf("fd=%d\n", fd);
    void *h = dlopen("libgbm.so.1", RTLD_NOW);
    printf("libgbm=%p\n", h);
    void *(*create_dev)(int) = dlsym(h, "gbm_create_device");
    void *(*bo_create)(void *, uint32_t, uint32_t, uint32_t, uint32_t) = dlsym(h, "gbm_bo_create");
    void *dev = create_dev(fd);
    printf("dev=%p\n", dev);
    errno = 0;
    void *bo = bo_create(dev, 1600, 1200, 0x34325241 /* ARGB8888 */, 4 | 1 /* RENDERING|SCANOUT */);
    printf("bo(ARGB8888,rend|scanout)=%p errno=%d\n", bo, errno);
    errno = 0;
    void *bo2 = bo_create(dev, 64, 64, 0x34325241, 4);
    printf("bo2(64x64,rendering)=%p errno=%d\n", bo2, errno);
    void *bo3 = bo_create(dev, 1600, 1200, 0x34325241, 8 | 1 /* WRITE|SCANOUT */);
    printf("bo3(write|scanout)=%p\n", bo3);
    void *bo4 = bo_create(dev, 1600, 1200, 0x34325241, 0);
    printf("bo4(usage0)=%p\n", bo4);
    void *bo5 = bo_create(dev, 1600, 1200, 0x34325258 /* XRGB8888 */, 1 /* SCANOUT */);
    printf("bo5(XRGB8888,scanout)=%p\n", bo5);
    void *bo6 = bo_create(dev, 1600, 1200, 0x34325258, 4 | 1 /* RENDERING|SCANOUT */);
    printf("bo6(XRGB8888,rend|scanout)=%p\n", bo6);
    void *bo7 = bo_create(dev, 1600, 1200, 0x34325258, 8 | 1 /* WRITE|SCANOUT */);
    printf("bo7(XRGB8888,write|scanout)=%p\n", bo7);
    return 0;
}
