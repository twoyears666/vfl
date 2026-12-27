// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLMachineConfigurationBuilder.h"
#import "VFLHIDInput.h"

#import <objc/message.h>

NSString *const VFLConfigurationBuilderUnderlyingErrorKey = @"VFLConfigurationBuilderUnderlyingError";

/// VZGenericMachineIdentifier 在 iOS SDK 里没有公开声明，这里显式声明用到的选择器。
@protocol VFLGenericMachineIdentifierProtocol <NSObject>
- (NSData *)dataRepresentation;
- (instancetype)initWithDataRepresentation:(NSData *)data;
@end

/// 统一回填：文案原样放进 VFLError，底层错误（如有）挂在 userInfo 里交给 session，
/// 让 session 的 failStartWithCode 仍能按原样收到 detail。
static VZVirtualMachineConfiguration *VFLConfigurationFail(NSError **error,
                                                            VFLErrorCode code,
                                                            NSString *message,
                                                            NSError *detail) {
	NSError *result = VFLError(code, @"%@", message);
	if (detail != nil) {
		NSMutableDictionary *userInfo = [result.userInfo mutableCopy];
		userInfo[VFLConfigurationBuilderUnderlyingErrorKey] = detail;
		result = [NSError errorWithDomain:result.domain code:result.code userInfo:userInfo];
	}
	if (error != NULL) {
		*error = result;
	}
	return nil;
}

/// 创建 virtiofs 共享目录设备（运行时 API，不链接 VZ headers）。
/// 把 hostPath 共享给 guest，tag 由调用方指定（Linux 用 "guest"，guest 里
/// `mount -t virtiofs guest /mnt/vfl` 挂载）。返回 nil 表示当前 VZ 不支持或创建失败。
/// 注意：VZSharedDirectory 的真实 selector 是 initWithURL:readOnly:（无 error 参数），
/// initWithURL:readOnly:error: 是磁盘附件的，别混用。
/// 从 bookmark resolve 出目录 URL。VFL 是 no-sandbox（VMOI 同款），
/// iOS 上不需要 security-scope，用普通 bookmark（options=0）即可。
static NSURL *VFLResolveSharedFolderBookmark(NSData *bookmark, NSError **outError) {
	if (bookmark.length == 0) return nil;
	BOOL stale = NO;
	NSURL *url = [NSURL URLByResolvingBookmarkData:bookmark
										options:0
								  relativeToURL:nil
							bookmarkDataIsStale:&stale
										  error:outError];
	return url;
}

static id VFLSharedDirectoryDevice(NSURL *url, NSString *tag, BOOL readOnly,
                                   NSError **outError) {
	Class sharedDirCls = NSClassFromString(@"VZSharedDirectory");
	Class singleShareCls = NSClassFromString(@"VZSingleDirectoryShare");
	Class fsDevCls = NSClassFromString(@"VZVirtioFileSystemDeviceConfiguration");
	if (sharedDirCls == nil || singleShareCls == nil || fsDevCls == nil) {
		NSLog(@"[VFL share] VZ 共享目录类不可用（iOS 版本不支持）");
		return nil;
	}
	if (url == nil) return nil;
	NSString *hostPath = url.path;
	BOOL isDir = NO;
	if (![[NSFileManager defaultManager] fileExistsAtPath:hostPath isDirectory:&isDir] || !isDir) {
		if (outError) *outError = VFLError(VFLErrorCodeInvalidResourceLimit,
										  @"共享目录不存在或不是目录: %@", hostPath);
		return nil;
	}

	// VZSharedDirectory initWithURL:readOnly: —— 返回 id，无 error 参数。
	id directory = ((id (*)(id, SEL, NSURL *, BOOL))objc_msgSend)(
		[sharedDirCls alloc], NSSelectorFromString(@"initWithURL:readOnly:"), url, readOnly);
	if (directory == nil) return nil;

	// VZSingleDirectoryShare initWithDirectory:
	id share = ((id (*)(id, SEL, id))objc_msgSend)(
		[singleShareCls alloc], NSSelectorFromString(@"initWithDirectory:"), directory);
	if (share == nil) return nil;

	// VZVirtioFileSystemDeviceConfiguration initWithTag: —— tag 空或 >36 字节会抛异常。
	__block id device = nil;
	@try {
		device = ((id (*)(id, SEL, id))objc_msgSend)(
			[fsDevCls alloc], NSSelectorFromString(@"initWithTag:"), tag);
	} @catch (NSException *e) {
		if (outError) *outError = VFLError(VFLErrorCodeInvalidResourceLimit,
										  @"共享目录 tag 无效: %@", e.reason);
		return nil;
	}
	if (device == nil) return nil;
	((void (*)(id, SEL, id))objc_msgSend)(device, NSSelectorFromString(@"setShare:"), share);
	NSLog(@"[VFL share] virtiofs 设备就绪: path=%@ tag=%@ readonly=%d", hostPath, tag, readOnly);
	return device;
}

@implementation VFLMachineConfigurationBuilder

+ (nullable VZVirtualMachineConfiguration *)configurationWithDefinition:(VFLVMDefinition *)definition
                                                           serialPorts:(NSArray *)serialPorts
                                                                 error:(NSError **)error {
	VZVirtualMachineConfiguration *configuration = VFLNewInstance(VZVirtualMachineConfiguration);
	configuration.serialPorts = serialPorts;
	configuration.CPUCount = definition.cpuCount;
	if (configuration.CPUCount < 1 || configuration.CPUCount > 16) {
		return VFLConfigurationFail(error, VFLErrorCodeInvalidResourceLimit,
			[NSString stringWithFormat:@"CPU 数量必须在 1–16 之间：%lu",
			 (unsigned long)definition.cpuCount],
			nil);
	}
	// 先校验上限再做 MB→字节乘法，避免 unsigned long long 溢出。
	if (definition.memoryMB < 512 || definition.memoryMB > 16384) {
		return VFLConfigurationFail(error, VFLErrorCodeInvalidResourceLimit,
			[NSString stringWithFormat:@"内存必须在 512–16384 MB 之间：%llu",
			 definition.memoryMB],
			nil);
	}
	configuration.memorySize = definition.memoryMB * 1024ULL * 1024ULL;

	// EFI Linux 需要通用平台配置；iPadOS 运行时不接受手动设置 Linux guestType，
	// guest_type 会由 EFI bootloader 在序列化配置里自动生成。
	Class platformClass = NSClassFromString(@"VZGenericPlatformConfiguration");
	Class identifierClass = NSClassFromString(@"VZGenericMachineIdentifier");
	if (platformClass == Nil) {
		return VFLConfigurationFail(error, VFLErrorCodePlatformConfigFailed,
			@"找不到 VZGenericPlatformConfiguration，无法配置 Linux 平台", nil);
	}
	id platform = [[platformClass alloc] init];
	NSString *identifierPath =
		[definition.efiVariableStorePath stringByAppendingPathExtension:@"machineid"];
	[NSFileManager.defaultManager createDirectoryAtPath:[identifierPath stringByDeletingLastPathComponent]
						   withIntermediateDirectories:YES
											attributes:nil
											   error:NULL];
	NSData *savedData = [NSData dataWithContentsOfFile:identifierPath];
	id<VFLGenericMachineIdentifierProtocol> identifier = nil;
	if (identifierClass == Nil) {
		return VFLConfigurationFail(error, VFLErrorCodeMachineIdentifierFailed,
			@"找不到 VZGenericMachineIdentifier，无法生成机器标识", nil);
	}
	if (savedData.length > 0) {
		id<VFLGenericMachineIdentifierProtocol> allocated = [identifierClass alloc];
		identifier = [allocated initWithDataRepresentation:savedData];
		if (identifier == nil) {
			// 旧 machineid 损坏时不要静默生成新身份，否则快照/磁盘兼容性会变。
			return VFLConfigurationFail(error, VFLErrorCodeMachineIdentifierFailed,
				[NSString stringWithFormat:@"机器标识无法解析：%@", identifierPath], nil);
		}
	} else {
		// 首次启动：生成新标识并保存；下次启动必须复用同一个。
		identifier = [[identifierClass alloc] init];
	}
	if (identifier == nil) {
		return VFLConfigurationFail(error, VFLErrorCodeMachineIdentifierFailed,
			[NSString stringWithFormat:@"机器标识不可用：%@", identifierPath], nil);
	}
	NSData *identifierData = [identifier dataRepresentation];
	if (identifierData.length == 0 || ![identifierData writeToFile:identifierPath atomically:YES]) {
		return VFLConfigurationFail(error, VFLErrorCodeMachineIdentifierFailed,
			[NSString stringWithFormat:@"机器标识无法写入：%@", identifierPath], nil);
	}
	[platform setValue:identifier forKey:@"machineIdentifier"];
	// iPadOS 的 VZ 运行时不接受 Linux guestType（会报 guesttype linux is not supported）。
	// 实测不显式设置时，EFI bootloader 自己会让序列化平台字典得到 guest_type=1，
	// 所以这里只配置 machineIdentifier，不碰 _guestType。
	NSLog(@"[VFL] 通用平台已配置（客户机类型由 EFI bootloader 决定），机器标识：%@", identifierPath);
	[configuration setValue:platform forKey:@"platform"];

	// 内核直启：host 侧从 ISO 提取的内核/initrd，按镜像启动配置里的参数直接启动。
	// EFI 固件路径已移除：VZ 的 EFI 只提供 ACPI 无 device tree，initrd 传不到内核。
	id bootLoader = nil;
		if (![NSFileManager.defaultManager fileExistsAtPath:definition.kernelPath]) {
			return VFLConfigurationFail(error, VFLErrorCodeKernelMissing,
				[NSString stringWithFormat:@"内核不存在：%@", definition.kernelPath], nil);
		}
		VZLinuxBootLoader *loader = [(VZLinuxBootLoader *)VFLAlloc(@"VZLinuxBootLoader")
									 initWithKernelURL:[NSURL fileURLWithPath:definition.kernelPath]];
		loader.commandLine = [definition effectiveCommandLine];
		// 图形安装器要靠 App 的画面视图承载；CLI（守护进程）只有串口，
		// 那里只能用文本安装器。App 二进制里才有 VFLHostService 这个类。
		BOOL graphicalHost = NSClassFromString(@"VFLHostService") != nil;
		NSString *initrd = definition.initrdPath;
		// 不再让用户选安装器类型（冷配置项已移除）：GUI 有图形 initrd 就用图形，
		// CLI（无 GUI 类）自动用文本 initrd。
		// 但只在「安装器模式」（ISO 还挂在 disks 里）才用 graphicalInitrd——
		// 装好的系统用 initrd（installed-initrd），否则会被安装器 initrd 覆盖，
		// 启动后回到安装器（0.3.60 的回归）。
		BOOL installerMode = NO;
		for (NSString *path in definition.diskPaths) {
			if ([path hasPrefix:VFLImagesDirectory()]) { installerMode = YES; break; }
		}
		if (graphicalHost && installerMode && definition.graphicalInitrdPath.length > 0) {
			initrd = definition.graphicalInitrdPath;
			// 图形安装器要在 framebuffer 上跑。installer 的 detect-console 只在
			// stdin 是 /dev/tty* 时才启用图形前端；/dev/console 指向串口就会判成
			// serial 并退回文本界面。把 console=tty0 放最后，/dev/console 就落在
			// framebuffer 上（内核输出仍会同时送到前面那些串口 console）。
			if ([loader.commandLine rangeOfString:@"console=tty0"].location == NSNotFound) {
				loader.commandLine = [loader.commandLine stringByAppendingString:@" console=tty0"];
			}
		}
		if (initrd.length > 0) {
			loader.initialRamdiskURL = [NSURL fileURLWithPath:initrd];
		}
		bootLoader = loader;
	configuration.bootLoader = bootLoader;

	NSMutableArray *storage = [NSMutableArray array];
	NSArray<NSNumber *> *readOnly = definition.readOnlyDisks;
	NSUInteger diskIndex = 0;
	for (NSString *path in definition.diskPaths) {
		if (path.length == 0) {
			diskIndex++;
			continue;
		}
		BOOL isReadOnly = [readOnly containsObject:@(diskIndex)];
		NSError *diskError = nil;
		VZDiskImageStorageDeviceAttachment *disk =
			[(VZDiskImageStorageDeviceAttachment *)VFLAlloc(@"VZDiskImageStorageDeviceAttachment")
			 initWithURL:[NSURL fileURLWithPath:path]
				readOnly:isReadOnly
				   error:&diskError];
		if (disk == nil) {
			return VFLConfigurationFail(error, VFLErrorCodeDiskOpenFailed,
				[NSString stringWithFormat:@"磁盘打开失败：%@", path], diskError);
		}
		VZVirtioBlockDeviceConfiguration *block =
			[(VZVirtioBlockDeviceConfiguration *)VFLAlloc(@"VZVirtioBlockDeviceConfiguration")
			 initWithAttachment:disk];
		[storage addObject:block];
		diskIndex++;
	}
	configuration.storageDevices = storage;

	if (definition.networkEnabled) {
		VZVirtioNetworkDeviceConfiguration *network = VFLNewInstance(VZVirtioNetworkDeviceConfiguration);
		network.attachment = VFLNewInstance(VZNATNetworkDeviceAttachment);
		// 用户填了 MAC 就固定下来，否则留给系统随机生成。
		if (definition.macAddress.length > 0 && NSClassFromString(@"VZMACAddress") != nil) {
			VZMACAddress *address = [(VZMACAddress *)VFLAlloc(@"VZMACAddress")
									 initWithString:definition.macAddress];
			if (address != nil) {
				network.MACAddress = address;
			}
		}
		configuration.networkDevices = @[ network ];
	}

	configuration.entropyDevices = @[ VFLNewInstance(VZVirtioEntropyDeviceConfiguration) ];

	// GPU 加速（方案2）：virtio-vsock 设备，guest 渲染驱动经此与 host 通信。
	// 运行时检查类是否存在，兼容不同 iOS/VZ 版本。
	if (NSClassFromString(@"VZVirtioSocketDeviceConfiguration") != nil) {
		id vsock = [[NSClassFromString(@"VZVirtioSocketDeviceConfiguration") alloc] init];
		if (vsock != nil) {
			[configuration setValue:@[ vsock ] forKey:@"socketDevices"];
			NSLog(@"[VFL] virtio-vsock device configured for GPU rendering");
		}
	}

	// 共享目录（virtiofs）：把 guest 工具目录送进 VM，供驱动安装脚本使用。
	// 运行时检查类是否存在，iOS 版本不支持时静默跳过（不影响 VM 启动）。
	if (definition.sharedFolderPath.length > 0 || definition.sharedFolderBookmark.length > 0) {
		NSError *shareError = nil;
		// 参考 VMOI：优先用纯路径重建 URL（App 与独立 daemon 都能打开）。
		NSURL *folderURL = definition.sharedFolderPath.length > 0
			? [NSURL fileURLWithPath:definition.sharedFolderPath isDirectory:YES]
			: VFLResolveSharedFolderBookmark(definition.sharedFolderBookmark, &shareError);
		id fsDevice = folderURL != nil
			? VFLSharedDirectoryDevice(folderURL, @"guest", YES, &shareError) : nil;
		if (fsDevice == nil) {
			// 独立 daemon 无法打开 AppGroup 目录时，用 Media/VFL/share 回退，
			// 保证 guest 里 /mnt/vfl 仍能挂载并拿到驱动安装脚本。
			NSString *fallback = VFLSharedFolderFallbackPath();
			NSURL *fallbackURL = [NSURL fileURLWithPath:fallback isDirectory:YES];
			if ([[NSFileManager defaultManager] fileExistsAtPath:fallback]) {
				shareError = nil;
				fsDevice = VFLSharedDirectoryDevice(fallbackURL, @"guest", YES, &shareError);
				if (fsDevice != nil) {
					NSLog(@"[VFL share] 用户目录不可访问，回退到 %@ (tag=guest)", fallback);
				}
			}
		}
		if (fsDevice != nil) {
			[configuration setValue:@[ fsDevice ] forKey:@"directorySharingDevices"];
			NSLog(@"[VFL] virtiofs shared folder configured: %@ (tag=guest)",
				  definition.sharedFolderName ?: folderURL.path);
		} else {
			NSLog(@"[VFL] virtiofs shared folder failed: %@", shareError.localizedDescription);
		}
	}

	// USB HID 键鼠：图形安装器（tty1 framebuffer）只吃 HID 事件，不吃串口输入。
	if (VFLHIDSupported()) {
		id keyboard = [[NSClassFromString(@"VZUSBKeyboardConfiguration") alloc] init];
		id pointing = [[NSClassFromString(@"VZUSBScreenCoordinatePointingDeviceConfiguration") alloc] init];
		if (keyboard != nil) {
			[configuration setValue:@[ keyboard ] forKey:@"keyboards"];
		}
		if (pointing != nil) {
			[configuration setValue:@[ pointing ] forKey:@"pointingDevices"];
		}
	}

	// 这台 VZ 只允许一个 scanout（多配会报 "More than one scanout is configured."）。
	// 多显示设备先按单屏处理，等确认固件能把画面跑起来再谈切换。
	// POC：graphicsBackend="mac" 时用 VZMacGraphicsDeviceConfiguration（PVG），
	// 验证 Linux guest 能否借用 macOS 的 Metal 加速图形设备。
	if ([definition.graphicsBackend isEqualToString:@"mac"]
		&& NSClassFromString(@"VZMacGraphicsDeviceConfiguration") != nil
		&& NSClassFromString(@"VZMacGraphicsDisplayConfiguration") != nil) {
		NSUInteger scanWidth = definition.displayWidth > 0 ? definition.displayWidth : 1600;
		NSUInteger scanHeight = definition.displayHeight > 0 ? definition.displayHeight : 1200;
		id graphics = [[NSClassFromString(@"VZMacGraphicsDeviceConfiguration") alloc] init];
		id displayClass = NSClassFromString(@"VZMacGraphicsDisplayConfiguration");
		id display = ((id (*)(id, SEL, NSUInteger, NSUInteger, NSInteger))objc_msgSend)(
			[displayClass alloc], NSSelectorFromString(@"initWithWidthInPixels:heightInPixels:pixelsPerInch:"),
			scanWidth, scanHeight, (NSInteger)265);
		NSArray *displays = display != nil ? @[ display ] : @[];
		((void (*)(id, SEL, id))objc_msgSend)(graphics,
			NSSelectorFromString(@"setDisplays:"), displays);
		configuration.graphicsDevices = @[ graphics ];
		NSLog(@"[VFL] graphicsBackend=mac (PVG) %lux%lu",
			  (unsigned long)scanWidth, (unsigned long)scanHeight);
	} else if (definition.displayCount > 0
		&& NSClassFromString(@"VZVirtioGraphicsDeviceConfiguration") != nil
		&& NSClassFromString(@"VZVirtioGraphicsScanoutConfiguration") != nil) {
		// scanout 分辨率：默认 1600x1200（4:3），比旧的 1280x800 多 56% 像素，
		// 显示时是缩小而非放大插值，明显更清晰。可在 VM JSON 里用
		// displayWidth/displayHeight 覆盖（VZ 只在启动前接受这些配置）。
		NSUInteger scanWidth = definition.displayWidth > 0 ? definition.displayWidth : 1600;
		NSUInteger scanHeight = definition.displayHeight > 0 ? definition.displayHeight : 1200;
		id scanout = [[NSClassFromString(@"VZVirtioGraphicsScanoutConfiguration") alloc]
					  initWithWidthInPixels:scanWidth heightInPixels:scanHeight];
		NSLog(@"[VFL] scanout 配置：%lux%lu (mode=%@)",
			  (unsigned long)scanWidth, (unsigned long)scanHeight,
			  definition.displayMode ?: @"window");
		if (scanout != nil) {
			VZVirtioGraphicsDeviceConfiguration *graphics =
				VFLNewInstance(VZVirtioGraphicsDeviceConfiguration);
			graphics.scanouts = @[ scanout ];
			configuration.graphicsDevices = @[ graphics ];
		}
	}

	return configuration;
}

@end
