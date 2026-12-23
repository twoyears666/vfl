#include <stdio.h>
#include <dlfcn.h>
int main(void) {
    void *h = dlopen("/home/test/vk2/libvulkan_vfl.so", RTLD_NOW | RTLD_GLOBAL);
    if (!h) { printf("dlopen fail: %s\n", dlerror()); return 1; }
    void *(*icd)(void*, const char*) = dlsym(h, "vk_icdGetInstanceProcAddr");
    printf("icd=%p\n", icd); fflush(stdout);
    const char *names[] = {"vkGetPhysicalDeviceProperties2", "vkGetPhysicalDeviceProperties", "vkGetPhysicalDeviceFeatures2", "vkCreateDevice", "vkGetPhysicalDeviceCalibrateableTimeDomainsEXT", "vkGetPhysicalDeviceCalibrateableTimeDomainsKHR", NULL};
    for (int i = 0; names[i]; ++i) {
        void *f = icd(NULL, names[i]);
        void *d = dlsym(h, names[i]);
        printf("%s: icd=%p dlsym=%p\n", names[i], f, d);
    }
    return 0;
}
