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

// VFL 共享日志：backend/render server 通过它写 hook 日志（vmmhook.log）。
void (*vfl_hook_logf)(const char *fmt, ...);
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


def patch_virgl_3d(src):
    """在 VMM hook constructor 里启动 virtio-gpu 3D 激活线程。"""
    old = "    VFLRenderServerStart();"
    new = """    VFLRenderServerStart();
    {
        extern void VFLVirtioGpu3DStart(void);
        extern void VFLVirtioGpu3DBind(void);
        VFLVirtioGpu3DBind();
        VFLVirtioGpu3DStart();
    }"""
    if old not in src:
        return src
    return src.replace(old, new, 1)


def patch_metal_probe(src):
    """POC: 在 VMM hook constructor 里探测 Metal 设备，写日志。"""
    old = "    logf_(\"[vmmhook] loaded pid %d\", getpid());"
    new = """    logf_("[vmmhook] loaded pid %d", getpid());
    vfl_hook_logf = logf_;  // 让 VFL 模块复用 hook 日志
    logf_("[vmmhook] VFL shared log pointer set=%d", vfl_hook_logf != 0);
    // VFL 渲染服务：启动 unix socket server（接收 guest GPU RPC）。
    {
        extern void VFLRenderServerStart(void);
        VFLRenderServerStart();
    }
    // VFL GPU POC: 探测 VMM 进程里的 Metal 设备。
    {
        void *metalLib = dlopen("/System/Library/Frameworks/Metal.framework/Metal", RTLD_NOW);
        if (metalLib) {
            id (*createDev)(void) = (id (*)(void))dlsym(metalLib, "MTLCreateSystemDefaultDevice");
            if (createDev) {
                void *dev = (void *)createDev();
                logf_("[vmmhook] VFL Metal device=%p", dev);
            }
        }
    }"""
    if old not in src:
        return src
    return src.replace(old, new, 1)


def patch_virgl_feature(src):
    """POC: 验证 VMM 进程能否 dlopen arm64e GPU 库（只读，不渲染）。"""
    old = "    logf_(\"[vmmhook] loaded pid %d\", getpid());"
    new = """    logf_("[vmmhook] loaded pid %d", getpid());
    // VFL GPU POC: 验证 VMM 进程 dlopen arm64e 库。
    {
        const char *libs[] = {
            "/var/jb/var/mobile/Media/VFL/gpu/epoxy/libepoxy.0.dylib",
            "/var/jb/var/mobile/Media/VFL/gpu/angle/libEGL.dylib",
            "/var/jb/var/mobile/Media/VFL/gpu/angle/libGLESv2.dylib",
            "/var/jb/var/mobile/Media/VFL/gpu/virgl/libvirglrenderer.1.dylib",
        };
        for (unsigned i = 0; i < sizeof(libs)/sizeof(libs[0]); i++) {
            void *h = dlopen(libs[i], RTLD_NOW | RTLD_GLOBAL);
            logf_("[vmmhook] VFL dlopen %s -> %p err=%s", libs[i], h,
                  h ? "" : dlerror());
        }
        void *vr = dlsym(RTLD_DEFAULT, "virgl_renderer_init");
        logf_("[vmmhook] VFL virgl_renderer_init=%p", vr);
        void *eglInit = dlsym(RTLD_DEFAULT, "eglInitialize");
        void *glClear = dlsym(RTLD_DEFAULT, "glClear");
        logf_("[vmmhook] VFL ANGLE eglInitialize=%p glClear=%p", eglInit, glClear);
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
    src = inject_vfl_functions(src)
    src = patch_vmm_create(src)
    src = patch_vmm_map(src)
    src = patch_metal_probe(src)
    src = patch_virgl_feature(src)
    src = patch_virgl_3d(src)
    with open(out_path, "w", encoding="utf8") as f:
        f.write(src)
    print(f"patched vmmhook.m -> {out_path}")


if __name__ == "__main__":
    main()
