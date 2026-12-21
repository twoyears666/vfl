#!/usr/bin/env python3
"""给 VMOI 的 vmmhook.m 打 host 层 patch，规避 4K guest 在 16K host 下的内存损坏。

两处改动：
1. hv_vm_create 前调用 _hv_vm_config_set_ipa_granule(config, 4096)，强制 stage-2 4K granule。
   这是 onexay/msl#42 的根因方向；dlsym 失败或调用失败都只记日志，回退原行为。
2. hv_vm_map 成功后对识别为 guest RAM 的大块映射 mlock，阻止 host compressor 换出。
   mlock 失败只记日志，不影响 VM 启动。

用法：python3 tools/patch-vmmhook.py <vmmhook.m 路径> [输出路径]
"""
import sys


def inject_vfl_functions(src):
    """注入 VFL 的 C 函数（supportsVirgl 替换）。"""
    fn = """
// VFL GPU POC: supportsVirgl 替换函数（返回 true 让 3D 命令通过检查）。
uint64_t vfl_supports_virgl(void) { return 1; }
"""
    return src.replace("static void logf_(const char *fmt, ...);", "static void logf_(const char *fmt, ...);\n" + fn, 1)


def patch_vmm_create(src):
    """在 vmm_hv_vm_create 里，hv_vm_create 调用前插入 granule 设置。"""
    old = '''static int vmm_hv_vm_create(void *config) {
    int rc = hv_vm_create(config);'''
    new = '''typedef int (*vfl_set_ipa_granule_fn)(void *, uint32_t);

static int vmm_hv_vm_create(void *config) {
    // VFL host-layer fix: 强制 4K stage-2 IPA granule，规避 4K guest 在
    // 16K host 下 host 内存压缩时 guest 内核页被读成全 0（UDF Oops）。
    // 符号缺失或调用失败都只记日志，保持原行为。
    static vfl_set_ipa_granule_fn setGranule;
    if (!setGranule) {
        setGranule = (vfl_set_ipa_granule_fn)
            dlsym(RTLD_DEFAULT, "_hv_vm_config_set_ipa_granule");
    }
    if (setGranule && config) {
        int grc = setGranule(config, 4096);
        logf_("[vmmhook] VFL force IPA granule 4K rc=%d config=%p", grc, config);
    } else {
        logf_("[vmmhook] VFL granule skip sym=%p config=%p",
              (void *)setGranule, config);
    }
    int rc = hv_vm_create(config);'''
    if old not in src:
        raise SystemExit("vmm_hv_vm_create 锚点未找到（VMOI 版本变化？）")
    return src.replace(old, new, 1)


def patch_vmm_map(src):
    """在 vmm_hv_vm_map 里，记录映射成功后对 guest RAM 调 mlock。"""
    old = '''    int rc = hv_vm_map(addr, ipa, size, flags);
    if (rc == 0 && guest_runtime_policy_enabled) {'''
    new = '''    int rc = hv_vm_map(addr, ipa, size, flags);
    // VFL host-layer fix: 把 guest RAM（大块、RWX 映射）钉在物理内存，
    // 阻止 host compressor 换出导致 guest 内核页读回全 0。失败只记日志。
    if (rc == 0 && size >= (1ULL << 20) && (flags & 0x7) == 0x7) {
        int mrc = mlock(addr, size);
        logf_("[vmmhook] VFL wire guest RAM addr=%p size=0x%zx mlock=%d errno=%d",
              addr, size, mrc, mrc != 0 ? errno : 0);
    }
    if (rc == 0 && guest_runtime_policy_enabled) {'''
    if old not in src:
        raise SystemExit("vmm_hv_vm_map 锚点未找到（VMOI 版本变化？）")
    return src.replace(old, new, 1)


def ensure_includes(src):
    """确保 dlfcn.h / sys/mman.h / errno.h 已 import。"""
    need = []
    if '#include <dlfcn.h>' not in src:
        need.append('#include <dlfcn.h>')
    if '#include <mach/mach.h>' not in src:
        need.append('#include <mach/mach.h>')
    if '#include <sys/mman.h>' not in src:
        need.append('#include <sys/mman.h>')
    if '#include <errno.h>' not in src:
        need.append('#include <errno.h>')
    if need:
        marker = '#include <pthread.h>'
        if marker not in src:
            raise SystemExit("include 锚点 pthread.h 未找到")
        src = src.replace(marker, '\n'.join(need) + '\n' + marker, 1)
    return src


def patch_metal_probe(src):
    """POC: 在 VMM hook constructor 里 dlopen virglrenderer + epoxy 验证。"""
    old = "    logf_(\"[vmmhook] loaded pid %d\", getpid());"
    new = """    logf_("[vmmhook] loaded pid %d", getpid());
    // VFL GPU POC: 探测 Metal + 加载 virglrenderer/epoxy 全套。
    {
        void *metalLib = dlopen("/System/Library/Frameworks/Metal.framework/Metal", RTLD_NOW);
        if (metalLib) {
            id (*createDev)(void) = (id (*)(void))dlsym(metalLib, "MTLCreateSystemDefaultDevice");
            if (createDev) {
                void *dev = (void *)createDev();
                logf_("[vmmhook] VFL Metal device=%p", dev);
            }
        }
        // dlopen virglrenderer 依赖链（epoxy → vulkan → Metal）。
        const char *libs[] = {
            "/var/jb/var/mobile/Media/VFL/gpu/epoxy.framework/epoxy.0",
            "/var/jb/var/mobile/Media/VFL/gpu/virglrenderer.framework/virglrenderer.1",
        };
        for (unsigned i = 0; i < sizeof(libs)/sizeof(libs[0]); i++) {
            void *h = dlopen(libs[i], RTLD_NOW | RTLD_GLOBAL);
            logf_("[vmmhook] VFL dlopen %s -> %p err=%s", libs[i], h, h ? "" : dlerror());
        }
        void *vr = dlsym(RTLD_DEFAULT, "virgl_renderer_init");
        logf_("[vmmhook] VFL virgl_renderer_init=%p", vr);
    }"""
    if old not in src:
        return src
    return src.replace(old, new, 1)

def patch_virgl_feature(src):
    """POC: 扫描 VMM 内存找 VirtioGpuDevice 对象（vptr 特征）。"""
    old = "    logf_(\"[vmmhook] loaded pid %d\", getpid());"
    new = """    logf_("[vmmhook] loaded pid %d", getpid());
    // VFL GPU POC: 扫描内存找 VirtioGpuDevice 对象（延迟到 VM 启动后）。
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(5.0 * NSEC_PER_SEC)),
        dispatch_get_global_queue(QOS_CLASS_UTILITY, 0), ^{
        for (int i = 0; i < 8; i++) {
            const struct mach_header_64 *mh = (const struct mach_header_64 *)_dyld_get_image_header(i);
            if (!mh) break;
            if (mh->filetype == MH_EXECUTE) {
                intptr_t slide = _dyld_get_image_vmaddr_slide(i);
                // VirtioGpuDevice 主 vtable address point ≈ 0x1001be998+0x10
                uint64_t target_vptr = 0x1001be9a8UL + (uint64_t)slide;
                // 扫描 MALLOC 区域（粗略：从堆低到高，步长 8）
                extern int vm_region_64(void *, void **, vm_size_t *, int, void *, unsigned int *, void *);
                vm_address_t addr = 0;
                vm_size_t size = 0;
                int found = 0;
                unsigned long scanned = 0;
                while (vm_region_64(mach_task_self(), &addr, &size, 1 /*VM_REGION_BASIC_INFO*/,
                                    NULL, NULL, NULL) == 0 && addr < 0x3000000000UL) {
                    // 只读扫描每个 region，总量限制 32MB，避免卡死
                    vm_address_t p = addr;
                    vm_address_t end = addr + size;
                    if (end - p > 0x100000) end = p + 0x100000; // 每 region 最多 1MB
                    while (p + 8 <= end && found < 5 && scanned < (32UL<<20)) {
                        uint64_t val = *(volatile uint64_t *)p;
                        uint64_t stripped = (uint64_t)ptrauth_strip((void *)val, ptrauth_key_asia);
                        if (stripped == target_vptr) {
                            logf_("[vmmhook] VFL found device-like obj at %p vptr=0x%lx", (void*)p, val);
                            found++;
                        }
                        p += 8; scanned += 8;
                    }
                    addr = addr + size;
                }
                logf_("[vmmhook] VFL device scan done found=%d scanned=%lu", found, scanned);
                break;
            }
        }
    });"""
    if old not in src:
        return src
    return src.replace(old, new, 1)


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    src_path = sys.argv[1]
    out_path = sys.argv[2] if len(sys.argv) > 2 else src_path
    with open(src_path, "r", encoding="utf8") as f:
        src = f.read()
    src = ensure_includes(src)
    src = inject_vfl_functions(src)
    src = patch_vmm_create(src)
    src = patch_vmm_map(src)
    src = patch_metal_probe(src)
    src = patch_virgl_feature(src)
    with open(out_path, "w", encoding="utf8") as f:
        f.write(src)
    print(f"patched vmmhook.m -> {out_path}")


if __name__ == "__main__":
    main()
