/* SPDX-License-Identifier: Apache-2.0
 * 激活 VZ virtio-gpu 3D（virgl）。
 *
 * VZ 的 VMM 里 virtio-gpu 3D 命令处理是完整的，但被 renderer->supportsVirgl()
 * （vtable slot 4）门控，VZ 自带的 SoftwareVirtioGpuRenderer 返回 0。
 * 这里在 VMM 进程里找到 device 对象，把 device+0x1BE0 的 renderer 换成我们自己的
 * 对象：vtable 放可写内存，除 slot 4 返回 1 外其余槽重新签名后指向原实现。
 * 这样 VZ 会协商 VIRTIO_GPU_F_VIRGL，guest 的 Mesa virgl 就会开始发 3D 命令。
 *
 * 只在 /var/mobile/Media/VFL/run/virgl3d 存在时启用（安全开关）。
 */
#include "VFLVirtioGpu3D.h"

#include <dlfcn.h>
#include <mach/mach.h>
#include <mach-o/dyld.h>
#include <pthread.h>
#include <ptrauth.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern void (*vfl_hook_logf)(const char *fmt, ...);

#define VFL_VGPU_RENDERER_OFF        0x1BE0u
#define VFL_VGPU_RENDERER_VTABLE_OFF 0x1B9358u
#define VFL_VGPU_DEVICE_VTABLE_OFF   0x1BE9A0u
#define VFL_VGPU_VPTR_DIVERSITY      0x0FA1u

static uint64_t g_vtable[16] __attribute__((aligned(16)));
static uint64_t g_object[2] __attribute__((aligned(16)));
static int g_done = 0;

static void vlog(const char *fmt, ...) {
    char buf[400];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (vfl_hook_logf) vfl_hook_logf("[VFL vgpu3d] %s", buf);
}

/* slot 4: supportsVirgl */
static uint64_t vfl_supports_virgl(void) { return 1; }

static void vfl_build_vtable(uintptr_t base) {
    uintptr_t orig_vt = base + VFL_VGPU_RENDERER_VTABLE_OFF;
    for (int i = 0; i < 16; i++) {
        uint64_t orig = *(volatile uint64_t *)(orig_vt + 8 * i);
        void *fn = ptrauth_strip((void *)(uintptr_t)orig, ptrauth_key_asia);
        uint64_t diversity = (orig >> 32) & 0xFFFF;
        if (i == 4) fn = (void *)vfl_supports_virgl;
        uintptr_t slot = (uintptr_t)&g_vtable[i];
        uint64_t modifier = (uint64_t)slot | (diversity << 48);
        g_vtable[i] = (uint64_t)(uintptr_t)ptrauth_sign_unauthenticated(
            fn, ptrauth_key_asia, modifier);
    }
    g_object[0] = (uint64_t)(uintptr_t)ptrauth_sign_unauthenticated(
        (void *)g_vtable, ptrauth_key_asda,
        (uint64_t)(uintptr_t)g_object | ((uint64_t)VFL_VGPU_VPTR_DIVERSITY << 48));
    g_object[1] = 0;
    vlog("vtable built: slot4=%llx vptr=%llx", (unsigned long long)g_vtable[4],
         (unsigned long long)g_object[0]);
}

/* 在可读、且不大的内存区里找 8 字节值（低 48 位匹配 needle） */
static uintptr_t vfl_scan(uint64_t needle) {
    vm_address_t address = 0;
    vm_size_t size = 0;
    natural_t depth = 0;
    vm_region_submap_info_data_64_t info;
    mach_msg_type_number_t count = VM_REGION_SUBMAP_INFO_COUNT_64;
    uint8_t *buf = malloc(1 << 20);
    if (buf == NULL) return 0;
    for (;;) {
        count = VM_REGION_SUBMAP_INFO_COUNT_64;
        kern_return_t kr = vm_region_recurse_64(mach_task_self(), &address, &size,
                                                  &depth, (vm_region_recurse_info_t)&info, &count);
        if (kr != KERN_SUCCESS) break;
        if (size > (1ULL << 26) || !(info.protection & VM_PROT_READ)) {
            address += size;
            continue;
        }
        vm_address_t p = address;
        while (p < address + size) {
            vm_size_t chunk = address + size - p;
            if (chunk > (1 << 20)) chunk = 1 << 20;
            vm_size_t out = 0;
            if (vm_read_overwrite(mach_task_self(), p, chunk,
                                       (vm_address_t)buf, &out) != KERN_SUCCESS) break;
            for (vm_size_t i = 0; i + 8 <= out; i += 8) {
                uint64_t v = *(uint64_t *)(buf + i);
                if ((v & 0x0000FFFFFFFFFFFFULL) == needle) {
                    free(buf);
                    return (uintptr_t)(p + i);
                }
            }
            p += chunk;
        }
        address += size;
    }
    free(buf);
    return 0;
}

static void *vfl_vgpu3d_thread(void *arg) {
    (void)arg;
    if (access("/var/mobile/Media/VFL/run/virgl3d", F_OK) != 0) {
        vlog("disabled (create /var/mobile/Media/VFL/run/virgl3d to enable)");
        return NULL;
    }
    uintptr_t base = (uintptr_t)_dyld_get_image_header(0);
    vlog("start base=%p renderer_vt=%p device_vt=%p", (void *)base,
         (void *)(base + VFL_VGPU_RENDERER_VTABLE_OFF),
         (void *)(base + VFL_VGPU_DEVICE_VTABLE_OFF));
    vfl_build_vtable(base);
    for (int tries = 0; tries < 1500 && !g_done; tries++) {
        uintptr_t renderer = vfl_scan(base + VFL_VGPU_RENDERER_VTABLE_OFF);
        if (renderer != 0) {
            vlog("renderer object @ %p vptr=%llx", (void *)renderer,
                 (unsigned long long)*(volatile uint64_t *)renderer);
            uintptr_t ref = vfl_scan(renderer);
            if (ref != 0) {
                uintptr_t device = ref - VFL_VGPU_RENDERER_OFF;
                uint64_t dvptr = *(volatile uint64_t *)device;
                vlog("device @ %p (ref @ %p) vptr=%llx", (void *)device, (void *)ref,
                     (unsigned long long)dvptr);
                if ((dvptr & 0x0000FFFFFFFFFFFFULL) == (uint64_t)(base + VFL_VGPU_DEVICE_VTABLE_OFF)) {
                    *(volatile uint64_t *)(device + VFL_VGPU_RENDERER_OFF) =
                        (uint64_t)(uintptr_t)g_object;
                    vlog("REPLACED device->renderer = %p", (void *)g_object);
                    g_done = 1;
                    break;
                }
                vlog("device vtable mismatch, skip");
            }
        }
        usleep(tries < 200 ? 20 * 1000 : 500 * 1000);
    }
    vlog("thread exit done=%d", g_done);
    return NULL;
}

void VFLVirtioGpu3DStart(void) {
    pthread_t tid;
    if (pthread_create(&tid, NULL, vfl_vgpu3d_thread, NULL) == 0) {
        pthread_detach(tid);
    }
}
