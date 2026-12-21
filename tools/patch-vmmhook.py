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
    """POC (DISABLED): patch SoftwareVirtioGpuRenderer::supportsVirgl() 返回 1。

    函数 0x1000c6934 = `mov w0,#0; ret`（机器码 52800000 d65f03c0）。
    改成 `mov w0,#1; ret`（52800020 d65f03c0）只需改 1 字节。
    VZ base 由 hook 的 rebind 逻辑算出（vzbase）。
    """
    return src  # DISABLED: patch 导致 VMM SIGSEGV，待用更安全时机重做
    old = "    logf_(\"[vmmhook] loaded pid %d\", getpid());"
    new = """    logf_("[vmmhook] loaded pid %d", getpid());
    // VFL GPU POC: patch supportsVirgl() 返回 1，让 guest 协商出 VIRGL feature。
    {
        extern uintptr_t vmmhook_get_vz_base(void) __attribute__((weak));
        uintptr_t vzbase = 0;
        if (vmmhook_get_vz_base) vzbase = vmmhook_get_vz_base();
        if (!vzbase) {
            // 兜底：从 __TEXT 段的 image header 算（VMM 主二进制）。
            for (int i = 0; i < 8; i++) {
                const struct mach_header_64 *mh = (const struct mach_header_64 *)
                    _dyld_get_image_header(i);
                if (!mh) break;
                uintptr_t slide = (uintptr_t)_dyld_get_image_vmaddr_slide(i);
                if (mh->filetype == MH_EXECUTE) { vzbase = slide; break; }
            }
        }
        if (vzbase) {
            uintptr_t addr = vzbase + 0xc6934;  // supportsVirgl 函数入口
            void *page = (void *)(addr & ~0xfffUL);
            mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC);
            uint32_t *insn = (uint32_t *)addr;
            uint32_t oldv = *insn;
            if (oldv == 0x52800000U) {
                *insn = 0x52800020U;  // mov w0,#1
                logf_("[vmmhook] VFL patched supportsVirgl -> true (%p)", (void *)addr);
            } else {
                logf_("[vmmhook] VFL supportsVirgl insn unexpected=0x%x", oldv);
            }
        } else {
            logf_("[vmmhook] VFL no vzbase, skip supportsVirgl patch");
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
