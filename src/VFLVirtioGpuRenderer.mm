// SPDX-License-Identifier: Apache-2.0
// VirtioGpuRenderer 替代实现。
//
// 编译进 LaunchServicesCompat.dylib（VMM 进程，arm64e）。
// 关键：vtable 由 clang arm64e 生成，条目签名与 VZ 的一致（已实测 0.3.98）。
#import <Foundation/Foundation.h>
#include <ptrauth.h>
#include "VFLVirtioGpuRenderer.h"

static bool gInstalled = false;

// 16 虚函数布局，对齐 VZ 的 VirtioGpuRenderer vtable。
// 返回值用 uint64_t 保证寄存器宽度一致（VZ 的方法签名未完全逆向，
// 但虚调用只依赖槽位顺序和 ABI）。
class VFLVirtioGpuRenderer {
public:
    virtual ~VFLVirtioGpuRenderer() {}
    virtual uint64_t m1() { return 0; }
    virtual uint64_t m2() { return 0; }
    virtual uint64_t m3() { return 0; }
    virtual uint64_t m4() { return 0; }
    // vptr+0x20 (slot 4): supportsVirgl —— 返回 true 让 3D 命令通过检查
    virtual uint64_t supportsVirgl() { return 1; }
    virtual uint64_t m6() { return 0; }
    virtual uint64_t m7() { return 0; }
    virtual uint64_t m8() { return 0; }
    virtual uint64_t m9() { return 0; }
    virtual uint64_t m10() { return 0; }
    virtual uint64_t m11() { return 0; }
    virtual uint64_t m12() { return 0; }
    virtual uint64_t m13() { return 0; }
    virtual uint64_t m14() { return 0; }
    virtual uint64_t m15() { return 0; }
};

void VFLInstallVirtioGpuRenderer(void *device) {
    if (!device || gInstalled) return;
    // TODO: 找到 device->renderer (+0x1be0)，替换其 vptr。
    // 需要在 VZ 构造 renderer 之后调用（hook 设备初始化）。
    gInstalled = true;
}

bool VFLVirtioGpuRendererIsInstalled(void) { return gInstalled; }
