// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
//
// SpringBoard tweak：VFL VM 活跃时抑制系统快捷键（Command+Tab 等）。
// 参考 nfzerox/VirtualMacOniPad 的 VZKeyboardPassthrough（MIT）。
//
// 为什么需要：iPadOS 的 Command+Tab 由 SpringBoard 处理
// （-[SpringBoard _handleCommandTab:] → SBCommandTabViewController），
// 越狱环境下 SBCommandTabViewController viewDidLoad 会 SIGSEGV 崩，
// 导致 SpringBoard 崩溃 → iPad 进安全模式。App 层的 keyCommands 拦不住
// （系统快捷键优先），只能像 VMOI 一样用 tweak 注入 SpringBoard，
// 在 VFL VM 活跃时让 UIResponder/UIApplication 的 keyCommands 返回空。

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <objc/runtime.h>
#import <objc/message.h>

static IMP gOriginalKeyCommands;
static IMP gOriginalApplicationKeyCommands;

/// VFL VM 活跃标记（VFL App 在 VM 运行时创建 /tmp/vfl-vm-active）。
static BOOL VFLVMIsActive(void) {
	return access("/tmp/vfl-vm-active", F_OK) == 0;
}

static id VFLKeyCommands(id self, SEL selector) {
	if (VFLVMIsActive()) {
		return @[];
	}
	return ((id (*)(id, SEL))gOriginalKeyCommands)(self, selector);
}

static id VFLApplicationKeyCommands(id self, SEL selector) {
	if (VFLVMIsActive()) {
		return @[];
	}
	return ((id (*)(id, SEL))gOriginalApplicationKeyCommands)(self, selector);
}

__attribute__((constructor)) static void VFLTweakInit(void) {
	Method keyMethod = class_getInstanceMethod([UIResponder class], @selector(keyCommands));
	if (keyMethod != NULL) {
		gOriginalKeyCommands = method_setImplementation(keyMethod, (IMP)VFLKeyCommands);
	}
	Method appMethod = class_getInstanceMethod([UIApplication class], @selector(keyCommands));
	if (appMethod != NULL) {
		gOriginalApplicationKeyCommands = method_setImplementation(appMethod, (IMP)VFLApplicationKeyCommands);
	}
}
