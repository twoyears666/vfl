// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLAppDelegate.h"

#import <execinfo.h>
#import <signal.h>
#import <stdio.h>

#import "VFLHostService.h"
#import "VFLRootSplitViewController.h"
#import "VFLVMDefinition.h"

@implementation VFLAppDelegate

/// 未捕获的 Objective-C 异常先落到 app.log，闪退后至少能看到原因。
static void VFLHandleUncaughtException(NSException *exception) {
	fprintf(stderr, "[VFL] 未捕获异常：%s\n%s\n",
			exception.reason.UTF8String ?: "",
			exception.callStackSymbols.description.UTF8String ?: "");
	fflush(stderr);
}

/// VZ 内部崩溃是信号不是异常，单独抓 SIGSEGV/SIGABRT 等并打回溯。
static void VFLHandleFatalSignal(int signalNumber) {
	fprintf(stderr, "[VFL] 崩溃信号 %d (%s)\n",
			signalNumber, strsignal(signalNumber) ?: "unknown");
	void *frames[64];
	int count = backtrace(frames, 64);
	backtrace_symbols_fd(frames, count, STDERR_FILENO);
	fflush(stderr);
	signal(signalNumber, SIG_DFL);
	raise(signalNumber);
}

static void VFLInstallCrashHandlers(void) {
	NSSetUncaughtExceptionHandler(VFLHandleUncaughtException);
	for (int number = 0; number < NSIG; number++) {
		switch (number) {
			case SIGSEGV: case SIGABRT: case SIGBUS:
			case SIGILL: case SIGFPE: case SIGTRAP:
				signal(number, VFLHandleFatalSignal);
				break;
		}
	}
}

- (BOOL)application:(UIApplication *)application
	didFinishLaunchingWithOptions:(NSDictionary *)launchOptions {
	[self redirectLogToFile];
	VFLInstallCrashHandlers();
	// 先抢 socket：GUI 要拿到 VZVirtualMachine 才能显示画面。
	[[VFLHostService shared] start];

	self.window = [[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
	self.window.rootViewController = [[VFLRootSplitViewController alloc] init];
	[self.window makeKeyAndVisible];
	return YES;
}

/// App 不在 Xcode 下运行时 NSLog 走 stderr；重定向到 Media/VFL/app.log 方便事后排查。
- (void)redirectLogToFile {
	NSString *directory = VFLDataDirectory();
	[NSFileManager.defaultManager createDirectoryAtPath:directory
						   withIntermediateDirectories:YES
											attributes:nil
												 error:NULL];
	NSString *path = [directory stringByAppendingPathComponent:@"app.log"];
	freopen(path.fileSystemRepresentation, "a", stderr);
	fprintf(stderr, "\n===== VFL 启动 %s =====\n",
			NSProcessInfo.processInfo.operatingSystemVersionString.UTF8String ?: "");
	// 构建指纹：判断设备上跑的到底是不是新包，看这三行就够了。
	NSString *shortVersion = [NSBundle.mainBundle
		objectForInfoDictionaryKey:@"CFBundleShortVersionString"] ?: @"?";
	NSString *buildNumber = [NSBundle.mainBundle
		objectForInfoDictionaryKey:@"CFBundleVersion"] ?: @"?";
	fprintf(stderr, "===== 构建版本 %s (%s) 编译于 %s %s =====\n",
			shortVersion.UTF8String, buildNumber.UTF8String, __DATE__, __TIME__);
	fprintf(stderr, "===== 可执行文件 %s =====\n",
			NSBundle.mainBundle.executablePath.UTF8String ?: "?");
}

@end
