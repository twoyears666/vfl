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
    """POC: 验证 arm64e vtable 条目的 ptrauth 签名算法（只读，不改内存）。

    从我们的函数地址签出和 vtable 条目同格式的指针，打印对比。
    """
    old = "    logf_(\"[vmmhook] loaded pid %d\", getpid());"
    new = """    logf_("[vmmhook] loaded pid %d", getpid());
    // VFL GPU POC: 验证 vtable 条目的 ptrauth 签名格式（只读）。
    {
        // vtable 条目 raw = 0x8009b3fe000c6934
        // target=0xc6934, diversity=0xb3fe, addrDiv=1, key=asia(0), auth bit=1
        // blraa 时 x17 = vptr_addr | (0xb3fe << 48)
        // 所以签名 diversity = vptr_addr | (0xb3fe << 48)
        // 读运行时真实的 vtable 条目（dyld rebase 后的值）+ 我们的函数签名值
        void *vt = (void *)0x1001b9378UL; // supportsVirgl 槽（运行时地址，slide 可能非0）
        // 用 MH_EXECUTE slide 修正
        for (int i = 0; i < 8; i++) {
            const struct mach_header_64 *mh = (const struct mach_header_64 *)_dyld_get_image_header(i);
            if (!mh) break;
            if (mh->filetype == MH_EXECUTE) {
                intptr_t slide = _dyld_get_image_vmaddr_slide(i);
                vt = (void *)(0x1001b9378UL + slide);
                void *real = *(void **)vt;
                logf_("[vmmhook] VFL real vtable slot=%p slide=0x%lx value=%p", vt, slide, real);
                // 用真实 target 测签名：target = real stripped
                void *rawtarget = ptrauth_strip(real, ptrauth_key_asia);
                unsigned long disc = 0xb3fe000000000000UL | (unsigned long)vt;
                void *s1 = ptrauth_sign_unauthenticated(rawtarget, ptrauth_key_asia, disc);
                void *s2 = ptrauth_sign_unauthenticated(rawtarget, ptrauth_key_asia, (unsigned long)vt | 0xb3fe);
                void *s3 = ptrauth_sign_unauthenticated(rawtarget, ptrauth_key_asib, disc);
                logf_("[vmmhook] VFL real=%p RUNTIME=%p alt=%p asib=%p", real, s1, s2, s3);
                break;
            }
        }
    }"""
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
    src = patch_vmm_create(src)
    src = patch_vmm_map(src)
    src = patch_metal_probe(src)
    src = patch_virgl_feature(src)
    with open(out_path, "w", encoding="utf8") as f:
        f.write(src)
    print(f"patched vmmhook.m -> {out_path}")


if __name__ == "__main__":
    main()
