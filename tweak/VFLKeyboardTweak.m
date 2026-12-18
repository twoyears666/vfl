// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
//
// SpringBoard tweak：VFL VM 活跃且前台时抑制系统快捷键（Command+Tab 等）。
// 参考 nfzerox/VirtualMacOniPad 的 VZKeyboardPassthrough（MIT）。
//
// 为什么必须 hook SpringBoard 自己：Command+Tab 的 UIKeyCommand 由
// -[SpringBoard keyCommands] 重写提供（不是 UIResponder/UIApplication 的
// 父类实现）。只 hook 父类拿不掉这个 key command，SpringBoard 仍会处理
// → -[SpringBoard _handleCommandTab:] → SBCommandTabViewController 崩
// （越狱 iPadOS 的 SIGSEGV）→ SpringBoard 崩溃 → iPad 进安全模式。
//
// 安全措施（照 VMOI）：
//   - gSpringBoardReady：等 UIApplicationDidFinishLaunchingNotification 后才
//     做 frontmost 查询，避免启动期重入崩（VMOI #7）。
//   - frontmost 查询包 @try/@catch。
//   - 锁屏时一律放行（避免压掉 tap-to-wake）。
//   - marker + frontmost 双条件：后台 VM 时不全局屏蔽系统快捷键。

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <objc/runtime.h>
#import <objc/message.h>
#import <dlfcn.h>

static IMP gOriginalSpringBoardKeyCommands;
static IMP gOriginalApplicationKeyCommands;
static BOOL gSpringBoardReady;

static const char *kVFLActiveMarker = "/tmp/vfl-vm-active";
static NSString * const kVFLBundleID = @"com.twoyears666.vfl";

static void VFLLog(NSString *message) {
	FILE *file = fopen("/tmp/vfl-tweak.log", "a");
	if (file == NULL) return;
	fprintf(file, "%s\n", message.UTF8String);
	fclose(file);
}

/// 前台 App 是不是 VFL（等 SpringBoard 启动完成后才查，查询包 try/catch）。
static BOOL VFLIsFrontmost(id springBoard) {
	if (!gSpringBoardReady) {
		static BOOL logged;
		if (!logged) {
			logged = YES;
			VFLLog(@"deferred frontmost check; SpringBoard still bootstrapping");
		}
		return NO;
	}
	SEL frontSelector = sel_registerName("_accessibilityFrontMostApplication");
	if (![springBoard respondsToSelector:frontSelector]) return NO;
	@try {
		id application = ((id (*)(id, SEL))objc_msgSend)(springBoard, frontSelector);
		SEL bundleSelector = sel_registerName("bundleIdentifier");
		if (![application respondsToSelector:bundleSelector]) return NO;
		NSString *bundleIdentifier = ((id (*)(id, SEL))objc_msgSend)(application, bundleSelector);
		return [bundleIdentifier isEqualToString:kVFLBundleID];
	} @catch (NSException *exception) {
		VFLLog(@"frontmost application lookup raised; leaving system input enabled");
		return NO;
	}
}

/// VM 活跃（marker 文件）+ VFL 前台 + 未锁屏。
static BOOL VFLVMIsActive(id springBoard) {
	if (access(kVFLActiveMarker, F_OK) != 0) return NO;
	if (!VFLIsFrontmost(springBoard)) return NO;
	Class lockClass = objc_getClass("SBLockScreenManager");
	id lockManager = lockClass ? ((id (*)(id, SEL))objc_msgSend)(
		lockClass, sel_registerName("sharedInstance")) : nil;
	if (lockManager && [lockManager respondsToSelector:sel_registerName("isUILocked")]
		&& ((BOOL (*)(id, SEL))objc_msgSend)(lockManager, sel_registerName("isUILocked"))) {
		return NO;
	}
	return YES;
}

/// SpringBoard 自己的 keyCommands（Command+Tab 等系统快捷键的来源）。
static id VFLSpringBoardKeyCommands(id self, SEL selector) {
	if (VFLVMIsActive(self)) {
		static unsigned long count;
		if (count++ < 8) VFLLog(@"suppressed SpringBoard key commands for VFL");
		return @[];
	}
	return ((id (*)(id, SEL))gOriginalSpringBoardKeyCommands)(self, selector);
}

/// UIApplication 层的 keyCommands（Command-Space 等在父类路径注册）。
static id VFLApplicationKeyCommands(id self, SEL selector) {
	if (VFLVMIsActive(self)) {
		static unsigned long count;
		if (count++ < 8) VFLLog(@"suppressed UIApplication key commands for VFL");
		return @[];
	}
	return ((id (*)(id, SEL))gOriginalApplicationKeyCommands)(self, selector);
}

/// 等 SpringBoard 启动完成再启用 frontmost 查询（防启动期重入崩）。
static void VFLObserveSpringBoardReady(void) {
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		void *symbol = dlsym(RTLD_DEFAULT, "UIApplicationDidFinishLaunchingNotification");
		if (!symbol) return;
		NSString *name = *(__unsafe_unretained NSString **)symbol;
		static id readyObserver = nil;
		readyObserver = [[NSNotificationCenter defaultCenter]
			addObserverForName:name object:nil queue:[NSOperationQueue mainQueue]
				  usingBlock:^(NSNotification *note) {
			gSpringBoardReady = YES;
			VFLLog(@"SpringBoard finished launching; frontmost checks enabled");
		}];
	});
}

__attribute__((constructor)) static void VFLTweakInit(void) {
	VFLLog(@"VFLKeyboardTweak loaded");
	VFLObserveSpringBoardReady();
	Class springBoard = objc_getClass("SpringBoard");
	Method keyMethod = class_getInstanceMethod(springBoard, sel_registerName("keyCommands"));
	if (keyMethod != NULL) {
		gOriginalSpringBoardKeyCommands = method_setImplementation(keyMethod, (IMP)VFLSpringBoardKeyCommands);
		VFLLog(@"hooked SpringBoard keyCommands");
	} else {
		VFLLog(@"SpringBoard keyCommands method unavailable");
	}
	Method appMethod = class_getInstanceMethod([UIApplication class], @selector(keyCommands));
	if (appMethod != NULL) {
		gOriginalApplicationKeyCommands = method_setImplementation(appMethod, (IMP)VFLApplicationKeyCommands);
	}
}
