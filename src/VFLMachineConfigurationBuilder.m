// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLMachineConfigurationBuilder.h"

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

	// EFI 模式由固件自己找 ISO / 系统盘上的 EFI 引导器：安装阶段从 ISO 起，
	// 装完删掉 ISO 后直接从系统盘起，不需要 host 上有内核文件。
	id bootLoader = nil;
	if (definition.bootMode == VFLBootModeEFI) {
		Class storeClass = NSClassFromString(@"VZEFIVariableStore");
		Class efiLoaderClass = NSClassFromString(@"VZEFIBootLoader");
		if (storeClass == Nil || efiLoaderClass == Nil) {
			return VFLConfigurationFail(error, VFLErrorCodeEFIClassesMissing,
				@"这套 Virtualization 框架没有 EFI 引导类", nil);
		}
		[NSFileManager.defaultManager createDirectoryAtPath:VFLEFIDirectory()
							   withIntermediateDirectories:YES
												attributes:nil
												   error:NULL];
		NSString *storePath = definition.efiVariableStorePath;
		NSURL *storeURL = [NSURL fileURLWithPath:storePath];
		NSError *storeError = nil;
		VZEFIVariableStore *store = nil;
		if ([NSFileManager.defaultManager fileExistsAtPath:storePath]) {
			store = [(VZEFIVariableStore *)[storeClass alloc] initWithURL:storeURL];
		} else {
			store = [(VZEFIVariableStore *)[storeClass alloc]
					 initCreatingVariableStoreAtURL:storeURL
										   options:0
											 error:&storeError];
		}
		if (store == nil) {
			return VFLConfigurationFail(error, VFLErrorCodeEFIVariableStoreFailed,
				storeError.localizedDescription ?: @"EFI 变量存储创建失败", storeError);
		}
		VZEFIBootLoader *efiLoader = [(VZEFIBootLoader *)[efiLoaderClass alloc] init];
		efiLoader.variableStore = store;
		// 把这一轮 EFI 启动的关键参数一次打全：下次拿到日志就不用再回头猜
		// 内存/CPU/变量存储是不是和设备树对不上。
		NSLog(@"[VFL] EFI 启动参数：内存 %llu MB，CPU %lu，模式 %ld，变量存储 %@",
			  configuration.memorySize / (1024ULL * 1024ULL),
			  (unsigned long)configuration.CPUCount, (long)definition.bootMode, storePath);
		// VMM 里 EFI 固件路径写死成 /System/.../Virtualization.framework/.../VZG21.fd，
		// iPad 上没有这个文件（日志里的 FATAL: Failed to open EFI ROM）。
		// VZEFIBootLoader 有私有 _ROMImageURL，塞进去后框架会把它当 fd 传给 VMM。
		NSURL *romURL = VFLVirtualizationEFIROMURLWithName(definition.efiFirmwareName);
		SEL romSelector = NSSelectorFromString(@"_setROMImageURL:");
		if (romURL == nil) {
			return VFLConfigurationFail(error, VFLErrorCodeROMFailed,
				[NSString stringWithFormat:@"找不到 EFI 固件：%@",
				 definition.efiFirmwareName ?: VFLVirtualizationEFIROMURL().lastPathComponent],
				nil);
		}
		if (![efiLoader respondsToSelector:romSelector]) {
			return VFLConfigurationFail(error, VFLErrorCodeROMFailed,
				@"VZEFIBootLoader 不支持 _setROMImageURL:", nil);
		}
		typedef void (*VFLSetROMFunction)(id, SEL, NSURL *);
		VFLSetROMFunction setROM = (VFLSetROMFunction)[efiLoader methodForSelector:romSelector];
		@try {
			setROM(efiLoader, romSelector, romURL);
		} @catch (NSException *exception) {
			return VFLConfigurationFail(error, VFLErrorCodeROMFailed,
				[NSString stringWithFormat:@"设置 EFI 固件失败：%@",
				 exception.reason ?: @"未知异常"],
				nil);
		}
		NSLog(@"[VFL] 使用自带 EFI 固件：%@", romURL.path);
		bootLoader = efiLoader;
	} else {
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
		if (graphicalHost && definition.installerMode == VFLInstallerModeGraphical
			&& definition.graphicalInitrdPath.length > 0) {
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
	}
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

	// 这台 VZ 只允许一个 scanout（多配会报 "More than one scanout is configured."）。
	// 多显示设备先按单屏处理，等确认固件能把画面跑起来再谈切换。
	if (definition.displayCount > 0
		&& NSClassFromString(@"VZVirtioGraphicsDeviceConfiguration") != nil
		&& NSClassFromString(@"VZVirtioGraphicsScanoutConfiguration") != nil) {
		id scanout = [[NSClassFromString(@"VZVirtioGraphicsScanoutConfiguration") alloc]
					  initWithWidthInPixels:1280 heightInPixels:800];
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
