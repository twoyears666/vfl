// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLVirtualization.h"

#import <dlfcn.h>
#import <mach-o/dyld.h>
#import <objc/runtime.h>
#import <stdlib.h>
#import <sys/utsname.h>
#import <unistd.h>

#import "VFLVMDefinition.h"

static NSString *const VFLVirtualizationRequiredClasses[] = {
	@"VZVirtualMachineConfiguration",
	@"VZLinuxBootLoader",
	@"VZVirtualMachine",
	@"VZDiskImageStorageDeviceAttachment",
	@"VZVirtioBlockDeviceConfiguration",
	@"VZVirtioNetworkDeviceConfiguration",
	@"VZNATNetworkDeviceAttachment",
	@"VZFileHandleSerialPortAttachment",
	@"VZVirtioConsoleDeviceSerialPortConfiguration",
	@"VZVirtioEntropyDeviceConfiguration",
};

/// 自带框架的加载顺序：被依赖的库必须先 RTLD_GLOBAL 加载，
/// 否则 Virtualization 解析不到 Hypervisor / PVG 的符号。
static NSString *const VFLBundledImages[] = {
	@"vmnet.framework/vmnet",
	@"Hypervisor.framework/Hypervisor",
	@"MetalSerializer.framework/MetalSerializer",
	@"ParavirtualizedGraphics.framework/ParavirtualizedGraphics",
	@"Virtualization.framework/Virtualization",
};

/// 独立 CLI/daemon 的 mainBundle 是 /usr/bin，资源其实还在 App bundle 里。
/// 先用 mainBundle，再按 VZHostCompat.dylib 是否存在回退到常见安装目录。
NSString *VFLRuntimeBundlePath(void) {
	static NSString *cached = nil;
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		NSFileManager *manager = NSFileManager.defaultManager;
		NSMutableArray<NSString *> *candidates = [NSMutableArray array];
		NSString *mainPath = NSBundle.mainBundle.bundlePath;
		if (mainPath.length > 0) {
			[candidates addObject:mainPath];
		}
		[candidates addObject:@"/var/jb/Applications/VFL.app"];
		[candidates addObject:@"/Applications/VFL.app"];
		for (NSString *path in candidates) {
			NSString *hook = [path stringByAppendingPathComponent:@"VZHostCompat.dylib"];
			if ([manager fileExistsAtPath:hook]) {
				cached = path;
				NSLog(@"[VFL] 运行时资源目录：%@", path);
				return;
			}
		}
		// 没找到 hook 时仍保留 mainBundle，让后续 prepare 给出明确的缺少 hook 诊断。
		cached = mainPath ?: @"";
		NSLog(@"[VFL] 未找到 VZHostCompat.dylib，继续使用 mainBundle：%@", cached);
	});
	return cached;
}

static NSString *VFLBundleRelativePath(NSString *relative) {
	NSString *frameworks = [VFLRuntimeBundlePath() stringByAppendingPathComponent:@"Frameworks"];
	return [frameworks stringByAppendingPathComponent:relative];
}

/// 依次尝试：App 自带 Frameworks → 常见 rootless/rootful 安装目录 → 系统框架。
static void *VFLOpenImage(NSString *relative, NSMutableArray<NSString *> *failures) {
	NSMutableArray<NSString *> *candidates = [NSMutableArray array];
	[candidates addObject:VFLBundleRelativePath(relative)];

	NSString *top = relative.pathComponents.firstObject;
	NSString *inner = [relative substringFromIndex:MIN(relative.length, top.length + 1)];
	if ([relative containsString:@".framework/"]) {
		[candidates addObject:[@"/var/jb/System/Library/Frameworks" stringByAppendingPathComponent:relative]];
		[candidates addObject:[@"/System/Library/Frameworks" stringByAppendingPathComponent:relative]];
		[candidates addObject:[@"/var/jb/System/Library/PrivateFrameworks" stringByAppendingPathComponent:relative]];
		[candidates addObject:[@"/System/Library/PrivateFrameworks" stringByAppendingPathComponent:relative]];
	} else if (inner.length > 0) {
		[candidates addObject:[@"/var/jb/usr/lib" stringByAppendingPathComponent:inner]];
		[candidates addObject:[@"/usr/lib" stringByAppendingPathComponent:inner]];
	}

	for (NSString *path in candidates) {
		if (![NSFileManager.defaultManager fileExistsAtPath:path]) {
			continue;
		}
		void *handle = dlopen(path.fileSystemRepresentation, RTLD_NOW | RTLD_GLOBAL);
		if (handle != NULL) {
			return handle;
		}
		const char *error = dlerror();
		[failures addObject:[NSString stringWithFormat:@"%@：%s", path, error ?: "未知错误"]];
	}
	return NULL;
}

/// macOS 提取出来的 VZ 需要把 Objective-C 方法里的若干直接调用重绑到 iOS 版本；
/// 这一步由 VMOI 的 VZHostCompat 提供（MIT），没有它 VZ 一启动就会崩。
static void VFLRebindVirtualization(void *hookHandle, NSMutableArray<NSString *> *failures) {
	Class machineClass = NSClassFromString(@"VZVirtualMachine");
	SEL selector = NSSelectorFromString(@"startWithCompletionHandler:");
	Method method = machineClass != Nil ? class_getInstanceMethod(machineClass, selector) : NULL;
	Dl_info image = { 0 };
	if (method == NULL || !dladdr((const void *)method_getImplementation(method), &image) || image.dli_fbase == NULL) {
		[failures addObject:@"无法定位 Virtualization 的镜像基址"];
		return;
	}
	int (*rebind)(void *) = (int (*)(void *))dlsym(hookHandle, "vz_rebind_virtualization");
	if (rebind == NULL) {
		[failures addObject:@"VZHostCompat 缺少 vz_rebind_virtualization"];
		return;
	}
	if (rebind(image.dli_fbase) != 0) {
		[failures addObject:@"VZHostCompat 重绑失败（版本不匹配）"];
	}
}

/// 把 hook 写死的 /tmp 日志改成指向 Media 下的同名文件。
/// 上一次运行的日志先留一份 .prev，App 重启后还能回看。
static void VFLPointLogAtMedia(const char *tmpPath, NSString *destination) {
	NSFileManager *manager = [NSFileManager defaultManager];
	NSString *previous = [destination stringByAppendingPathExtension:@"prev"];
	[manager removeItemAtPath:previous error:NULL];
	if ([manager fileExistsAtPath:destination]) {
		[manager moveItemAtPath:destination toPath:previous error:NULL];
	}
	[manager createFileAtPath:destination contents:nil attributes:nil];
	unlink(tmpPath);
	if (symlink(destination.fileSystemRepresentation, tmpPath) != 0) {
		NSLog(@"[VFL] 无法把 %s 链接到 %@", tmpPath, destination);
	}
}

/// arm64 客户机只能用 VZG21.fd：这是 13.2 那代 VMM 配套的 AArch64 ROM。
/// VZG11.fd 虽在同一目录，但里面的 DXE 驱动是 x86_64（PE 机器码 0x8664，
/// 还带 X86Cache.c），给 arm64 客户机用只会在固件阶段直接异常，所以不再列为候选。
static NSArray<NSString *> *VFLFirmwareNames(void) {
	return @[ @"VZG21.fd" ];
}

NSURL *VFLVirtualizationEFIROMURL(void) {
	return VFLVirtualizationEFIROMURLWithName(nil);
}

NSURL *VFLVirtualizationEFIROMURLWithName(NSString *name) {
	NSString *resources = [VFLRuntimeBundlePath() stringByAppendingPathComponent:
		@"Frameworks/Virtualization.framework/Versions/A/Resources"];
	NSFileManager *manager = NSFileManager.defaultManager;
	NSMutableArray<NSString *> *candidates = [NSMutableArray array];
	if (name.length > 0) {
		// 手工写进 VM 定义里的 VZG11 是 x86 固件，别让它把 arm64 客户机带沟里。
		if ([name isEqualToString:@"VZG11.fd"]) {
			NSLog(@"[VFL] 指定的 %@ 是 x86_64 固件，arm64 客户机忽略，改用 VZG21.fd", name);
			[candidates addObjectsFromArray:VFLFirmwareNames()];
		} else {
			[candidates addObject:name];
		}
	} else {
		[candidates addObjectsFromArray:VFLFirmwareNames()];
	}
	for (NSString *candidate in candidates) {
		NSString *path = [resources stringByAppendingPathComponent:candidate];
		NSDictionary *attributes = [manager attributesOfItemAtPath:path error:NULL];
		if (attributes == nil) {
			continue;
		}
		NSLog(@"[VFL] 使用 EFI 固件 %@（%llu 字节）", candidate,
			  attributes.fileSize);
		return [NSURL fileURLWithPath:path];
	}
	NSLog(@"[VFL] %@ 下没有任何 EFI 固件（找过 %@）", resources,
		  [candidates componentsJoinedByString:@", "]);
	return nil;
}

NSString *VFLVirtualMachineGuestTypeLinux(void) {
	// 设备实测：dlsym("_VZVirtualMachineGuestTypeLinux") 确实能取到东西，但取出来
	// 的 NSString 内容是符号名本身，不是 @"Linux"。把这个值塞给 _setGuestType:
	// 会被框架当成未知类型。所以这里只把 dlsym 结果当诊断信息，真正下发的值
	// 固定用字面量 @"Linux"——这是 VZ 唯一接受的 Linux 类型字符串。
	static NSString *cached = @"Linux";
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		const char *names[] = { "_VZVirtualMachineGuestTypeLinux", "VZVirtualMachineGuestTypeLinux" };
		for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
			NSString *const *slot = (NSString *const *)dlsym(RTLD_DEFAULT, names[i]);
			if (slot == NULL || *slot == nil) {
				continue;
			}
			NSLog(@"[VFL] dlsym(%s) -> %@（仅诊断，不作为类型值）", names[i], *slot);
		}
		NSLog(@"[VFL] 客户机类型固定为 %@", cached);
	});
	return cached;
}

BOOL VFLVirtualizationPrepare(NSString **diagnostic) {
	static dispatch_once_t once;
	static BOOL ready = NO;
	static NSString *reason = nil;
	dispatch_once(&once, ^{
		NSMutableArray<NSString *> *failures = [NSMutableArray array];

		// iPadOS 16.4 起内核移除了 Hypervisor；此时 VZ 一启动就会崩，提前拦住并给出原因。
		NSOperatingSystemVersion os = NSProcessInfo.processInfo.operatingSystemVersion;
		struct utsname systemInfo = { 0 };
		uname(&systemInfo);
		NSLog(@"[VFL] 设备 %s，系统 %ld.%ld.%ld", systemInfo.machine,
			  (long)os.majorVersion, (long)os.minorVersion, (long)os.patchVersion);
		if (os.majorVersion > 16 || (os.majorVersion == 16 && os.minorVersion >= 4)) {
			reason = @"iPadOS 16.4 起内核已移除 Hypervisor 支持，无法硬件虚拟化";
			ready = NO;
			return;
		}

		// 1. 先加载 host hook：它给 VZ 提供 iOS 缺失的 API 与 XPC 桥。
		// 没有 hook 或重绑失败时 VZ 一启动就会崩，这里必须直接判失败。
		NSString *bundlePath = VFLRuntimeBundlePath();
		// hook 默认去找 /var/root/VirtualMac/payload；我们用 App 自带的副本。
		NSString *vmmBinary = [bundlePath stringByAppendingPathComponent:
			@"VirtualMachine.xpc/Contents/MacOS/com.apple.Virtualization.VirtualMachine"];
		if ([NSFileManager.defaultManager fileExistsAtPath:vmmBinary]) {
			setenv("VZ_VMM_BIN", vmmBinary.fileSystemRepresentation, 1);
		}
		NSString *installationBinary = [bundlePath stringByAppendingPathComponent:
			@"Installation.xpc/Contents/MacOS/com.apple.Virtualization.Installation"];
		if ([NSFileManager.defaultManager fileExistsAtPath:installationBinary]) {
			setenv("VZ_INSTALLATION_BIN", installationBinary.fileSystemRepresentation, 1);
		}
		// VMOI 用这几个环境变量绕开 VMM 工厂初始化竞态，并把子进程日志留在设备上。
		// settle 时间必须是 2s：VMM 工厂给每个设备建完节点后会整进程停下，
		// hook 负责定时 SIGCONT 放行。给太短（100ms）设备还没序列化完就被放行，
		// 固件拿到的设备树是残缺的 —— 表现为固件去 0x20000000 读 PCIe ECAM 扑空、
		// 卡在轮询里再也起不来。参考实现用的是 2000000，这里保持一致。
		setenv("VMM_FACTORY_SETTLE_USEC", "2000000", 1);
		setenv("VZ_DEBUG_LOGGING", "1", 1);
		NSString *vmmStderr = [VFLDataDirectory() stringByAppendingPathComponent:@"vmm.stderr.log"];
		setenv("VZ_VMM_STDERR_LOG", vmmStderr.fileSystemRepresentation, 1);
		NSString *booter = [bundlePath stringByAppendingPathComponent:
			@"Frameworks/Virtualization.framework/Resources/AVPBooter.vmapple2.bin"];
		if ([NSFileManager.defaultManager fileExistsAtPath:booter]) {
			setenv("VZ_AVP_BOOTER", booter.fileSystemRepresentation, 1);
		}
		// VMOI 的 hook 把日志路径写死成 /tmp；换成符号链接，统一落到 Media/VFL 方便查看。
		NSString *dataDirectory = VFLDataDirectory();
		[[NSFileManager defaultManager] createDirectoryAtPath:dataDirectory
								  withIntermediateDirectories:YES
												   attributes:nil
														error:NULL];
		VFLPointLogAtMedia("/tmp/vzxpchook.log",
						   [dataDirectory stringByAppendingPathComponent:@"vzxpchook.log"]);
		VFLPointLogAtMedia("/tmp/vmmhook.log",
						   [dataDirectory stringByAppendingPathComponent:@"vmmhook.log"]);
		unlink(vmmStderr.fileSystemRepresentation);

		void *hook = NULL;
		NSString *hookPath = [bundlePath stringByAppendingPathComponent:@"VZHostCompat.dylib"];
		if (![NSFileManager.defaultManager fileExistsAtPath:hookPath]) {
			reason = [NSString stringWithFormat:@"缺少 VZHostCompat hook：%@", hookPath];
			ready = NO;
			return;
		}
		hook = dlopen(hookPath.fileSystemRepresentation, RTLD_NOW | RTLD_GLOBAL);
		if (hook == NULL) {
			reason = [NSString stringWithFormat:@"VZHostCompat 加载失败：%s", dlerror() ?: "未知错误"];
			ready = NO;
			return;
		}

		// 2. 按依赖顺序加载自带框架；系统里已有的镜像会直接命中缓存。
		for (size_t index = 0; index < sizeof(VFLBundledImages) / sizeof(VFLBundledImages[0]); index++) {
			NSString *relative = VFLBundledImages[index];
			void *handle = VFLOpenImage(relative, failures);
			if (handle == NULL) {
				if ([relative hasPrefix:@"Virtualization.framework/"]) {
					reason = [NSString stringWithFormat:@"Virtualization.framework 不可用：%@",
							  [failures.lastObject ?: @"未找到" description]];
					ready = NO;
					return;
				}
				// Hypervisor / PVG / vmnet 缺失时继续，交给后面的类检查报错。
				continue;
			}
		}

		NSMutableArray<NSString *> *missing = [NSMutableArray array];
		for (size_t index = 0;
			 index < sizeof(VFLVirtualizationRequiredClasses) / sizeof(VFLVirtualizationRequiredClasses[0]);
			 index++) {
			NSString *name = VFLVirtualizationRequiredClasses[index];
			if (NSClassFromString(name) == nil) {
				[missing addObject:name];
			}
		}
		if (missing.count > 0) {
			reason = [NSString stringWithFormat:@"Virtualization.framework 缺少类：%@",
					  [missing componentsJoinedByString:@", "]];
			ready = NO;
			return;
		}

		// 重绑失败必须拦住启动；可选框架（vmnet 等）加载失败只是警告，
		// 不能混进同一个 failures 数组，否则 hook 明明正常也会误报致命错误。
		NSMutableArray<NSString *> *rebindFailures = [NSMutableArray array];
		VFLRebindVirtualization(hook, rebindFailures);
		if (rebindFailures.count > 0) {
			reason = [NSString stringWithFormat:@"Virtualization 运行时准备失败：%@",
					  [rebindFailures componentsJoinedByString:@"；"]];
			ready = NO;
			return;
		}
		if (failures.count > 0) {
			NSLog(@"[VFL] Virtualization 加载警告：%@", [failures componentsJoinedByString:@"；"]);
		}
		ready = YES;
	});

	if (diagnostic != NULL) {
		*diagnostic = reason;
	}
	if (!ready && reason.length > 0) {
		NSLog(@"[VFL] Virtualization 准备失败：%@", reason);
	}
	return ready;
}
