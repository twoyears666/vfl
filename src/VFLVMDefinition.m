// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLVMDefinition.h"

#import "VFLError.h"

/// 虚拟机名只在这一个地方判定，GUI、store 与 NVRAM 路径共用同一套规则。
BOOL VFLIsSafeVMName(NSString *name) {
	if (name.length == 0 || name.length > 80) {
		return NO;
	}
	// 点开头（含 "." / ".."）会变成隐藏文件或目录跳转，一律拒绝。
	if ([name hasPrefix:@"."]) {
		return NO;
	}
	for (NSUInteger index = 0; index < name.length; index++) {
		unichar character = [name characterAtIndex:index];
		// '/' 与 ':' 是路径 / 盘符分隔符；控制字符（含换行、NUL）会破坏文件名与日志。
		if (character == '/' || character == ':' || character < 0x20 || character == 0x7F) {
			return NO;
		}
	}
	// 中文、空格等普通字符允许，已有名字如“虚拟机 1”继续可用。
	return YES;
}

/// 老版本可能已经存过带冒号/点开头的定义。新建名字必须过 VFLIsSafeVMName，
/// 但读写删已有定义只要求“拼路径安全”：拒绝路径分隔符、控制字符和 . / ..。
/// 否则历史定义升级后既打不开也删不掉，用户没法自救。
static BOOL VFLIsPathSafeVMName(NSString *name) {
	if (name.length == 0 || name.length > 255) {
		return NO;
	}
	if ([name isEqualToString:@"."] || [name isEqualToString:@".."]) {
		return NO;
	}
	for (NSUInteger index = 0; index < name.length; index++) {
		unichar character = [name characterAtIndex:index];
		if (character == '/' || character < 0x20 || character == 0x7F) {
			return NO;
		}
	}
	return YES;
}

/// JSON 里的 NSNull 或类型不对的字段都当作缺失，避免向 NSString 发 unsignedLongLongValue 之类的消息。
static id VFLJSONValue(id value, Class expectedClass) {
	return [value isKindOfClass:expectedClass] ? value : nil;
}

/// 已知字段不参与未知字段往返；新增字段时记得同步这里。
static NSArray<NSString *> *VFLKnownDefinitionKeys(void) {
	static NSArray<NSString *> *keys = nil;
	static dispatch_once_t onceToken;
	dispatch_once(&onceToken, ^{
		keys = @[
			@"name", @"kernel", @"initrd", @"disks", @"readOnlyDisks", @"memoryMB", @"sharedFolderPath",
			@"cpuCount", @"commandLine", @"distro", @"network", @"mac", @"displays",
			@"firstBoot", @"bootMode", @"efiFirmware",
			@"graphicalInitrd", @"installerMode", @"displayAspect", @"displayMode", @"displayWidth", @"displayHeight", @"graphicsBackend",
		];
	});
	return keys;
}

@interface VFLVMDefinition ()
/// 用户手写进 JSON 的未知键：服务端更新 firstBoot、GUI 改设置时原样带回去。
@property (nonatomic, strong) NSMutableDictionary<NSString *, id> *additionalEntries;
@end

/// 放在 Media 下：文件 App / Filza 能直接看到虚拟机、镜像和日志。
NSString *VFLDataDirectory(void) {
	return @"/var/mobile/Media/VFL";
}

NSString *VFLVirtualMachinesDirectory(void) {
	return [VFLDataDirectory() stringByAppendingPathComponent:@"vms"];
}

NSString *VFLDisksDirectory(void) {
	return [VFLDataDirectory() stringByAppendingPathComponent:@"disks"];
}

NSString *VFLImagesDirectory(void) {
	return [VFLDataDirectory() stringByAppendingPathComponent:@"images"];
}

NSString *VFLBootDirectory(void) {
	return [VFLDataDirectory() stringByAppendingPathComponent:@"boot"];
}

NSString *VFLEFIDirectory(void) {
	return [VFLDataDirectory() stringByAppendingPathComponent:@"efi"];
}

NSString *VFLRunDirectory(void) {
	return [VFLDataDirectory() stringByAppendingPathComponent:@"run"];
}

NSString *VFLSocketPath(void) {
	return [VFLRunDirectory() stringByAppendingPathComponent:@"vfl.sock"];
}

NSString *VFLSocketLockPath(void) {
	return [VFLRunDirectory() stringByAppendingPathComponent:@"vfl.sock.lock"];
}

/// daemon 可访问的共享目录回退：App 文件选择器返回的 AppGroup/FileProvider
/// 目录只有 App 进程能打开，独立 vfl daemon 拿不到，virtiofs 会直接缺失。
NSString *VFLSharedFolderFallbackPath(void) {
	return [VFLDataDirectory() stringByAppendingPathComponent:@"share"];
}

NSString *VFLGuestPayloadDirectory(void) {
	// rootless 越狱下 deb 把 guest 载荷装进 /var/jb/var/mobile/Media/VFL/guest，
	// 而运行时数据（vfl.sock / disks / vms）在 /var/mobile/Media/VFL。
	NSArray *candidates = @[
		@"/var/jb/var/mobile/Media/VFL/guest",
		[VFLDataDirectory() stringByAppendingPathComponent:@"guest"],
	];
	for (NSString *path in candidates) {
		if ([NSFileManager.defaultManager fileExistsAtPath:[path stringByAppendingPathComponent:@"bin/install.sh"]]) {
			return path;
		}
	}
	return candidates.firstObject;
}

@implementation VFLVMDefinition

- (instancetype)init {
	self = [super init];
	if (self) {
		// JSON 字典里不能出现 nil：GUI 建新对象时未必填满所有字段。
		_name = @"linux";
		_kernelPath = @"";
		_initrdPath = @"";
		_graphicalInitrdPath = @"";
		_commandLine = @"";
		_distroIdentifier = @"linux";
		_macAddress = @"";
		_diskPaths = @[];
		_readOnlyDisks = @[];
		_memoryMB = 2048;
		_cpuCount = 2;
		_displayCount = 1;
		// sharedFolderBookmark / sharedFolderName 默认 nil（未启用共享目录）
		_firstBoot = YES;
		// EFI 已移除；新对象与旧 JSON 一律按内核直启处理。
		// 保留 bootMode 字段只为兼容已保存的 JSON，不再有 EFI 行为。
		_bootMode = VFLBootModeKernel;
		_installerMode = VFLInstallerModeGraphical;
	_displayAspect = @"";
	_displayMode = @"window";
	_displayWidth = 1600;
	_displayHeight = 1200;
	}
	return self;
}

+ (instancetype)definitionWithDictionary:(NSDictionary *)dictionary {
	// 手写的 JSON 顶层可能不是字典：一律退回空字典，别让后面的下标访问崩掉。
	NSDictionary *source = VFLJSONValue(dictionary, NSDictionary.class) ?: @{};
	VFLVMDefinition *definition = [[VFLVMDefinition alloc] init];
	definition.name = VFLJSONValue(source[@"name"], NSString.class) ?: @"linux";
	definition.kernelPath = VFLJSONValue(source[@"kernel"], NSString.class) ?: @"";
	definition.initrdPath = VFLJSONValue(source[@"initrd"], NSString.class) ?: @"";
	definition.graphicalInitrdPath = VFLJSONValue(source[@"graphicalInitrd"], NSString.class) ?: @"";
	definition.displayAspect = VFLJSONValue(source[@"displayAspect"], NSString.class) ?: @"";
	definition.graphicsBackend = VFLJSONValue(source[@"graphicsBackend"], NSString.class);
	definition.displayMode = VFLJSONValue(source[@"displayMode"], NSString.class) ?: @"window";
	NSNumber *dw = VFLJSONValue(source[@"displayWidth"], NSNumber.class);
	NSNumber *dh = VFLJSONValue(source[@"displayHeight"], NSNumber.class);
	definition.displayWidth = dw != nil ? dw.unsignedIntegerValue : 1600;
	definition.displayHeight = dh != nil ? dh.unsignedIntegerValue : 1200;
	definition.installerMode = [VFLJSONValue(source[@"installerMode"], NSString.class) isEqualToString:@"text"]
		? VFLInstallerModeText : VFLInstallerModeGraphical;

	// 数组元素也逐个校验类型，脏数据直接丢弃，不让守护进程按错误路径启动。
	NSMutableArray<NSString *> *disks = [NSMutableArray array];
	for (id path in VFLJSONValue(source[@"disks"], NSArray.class) ?: @[]) {
		if ([path isKindOfClass:NSString.class]) {
			[disks addObject:path];
		}
	}
	definition.diskPaths = disks;
	NSMutableArray<NSNumber *> *readOnly = [NSMutableArray array];
	for (id index in VFLJSONValue(source[@"readOnlyDisks"], NSArray.class) ?: @[]) {
		if ([index isKindOfClass:NSNumber.class]) {
			[readOnly addObject:index];
		}
	}
	definition.readOnlyDisks = readOnly;

	definition.memoryMB = [VFLJSONValue(source[@"memoryMB"], NSNumber.class) unsignedLongLongValue] ?: 2048;
	definition.cpuCount = [VFLJSONValue(source[@"cpuCount"], NSNumber.class) unsignedIntegerValue] ?: 2;
	definition.commandLine = VFLJSONValue(source[@"commandLine"], NSString.class) ?: @"";
	definition.distroIdentifier = VFLJSONValue(source[@"distro"], NSString.class) ?: @"linux";
	definition.networkEnabled = [VFLJSONValue(source[@"network"], NSNumber.class) boolValue];
	// bookmark 是 base64 字符串（NSData 无法直接进 JSON）
	NSString *bookmarkBase64 = VFLJSONValue(source[@"sharedFolderBookmark"], NSString.class);
	definition.sharedFolderBookmark = bookmarkBase64.length > 0
		? [[NSData alloc] initWithBase64EncodedString:bookmarkBase64 options:0] : nil;
	definition.sharedFolderName = VFLJSONValue(source[@"sharedFolderName"], NSString.class);
	definition.sharedFolderPath = VFLJSONValue(source[@"sharedFolderPath"], NSString.class);
	definition.macAddress = VFLJSONValue(source[@"mac"], NSString.class) ?: @"";
	definition.displayCount = [VFLJSONValue(source[@"displays"], NSNumber.class) unsignedIntegerValue] ?: 1;
	NSNumber *firstBoot = VFLJSONValue(source[@"firstBoot"], NSNumber.class);
	definition.firstBoot = firstBoot != nil ? firstBoot.boolValue : YES;
	// EFI 已移除：无论旧 JSON 里 bootMode 是什么，一律按内核直启。
	definition.bootMode = VFLBootModeKernel;
	definition.efiFirmwareName = VFLJSONValue(source[@"efiFirmware"], NSString.class);

	// 去掉已知键后剩下的原样保留，服务端更新 firstBoot、GUI 保存设置时都不丢。
	NSMutableDictionary<NSString *, id> *additional = [source mutableCopy];
	[additional removeObjectsForKeys:VFLKnownDefinitionKeys()];
	definition.additionalEntries = additional;
	return definition;
}

- (NSDictionary *)dictionaryRepresentation {
	// 先铺未知字段，再用已知字段覆盖，用户手写的内容不会被保存设置时抹掉。
	NSMutableDictionary *dictionary = [self.additionalEntries mutableCopy]
		?: [NSMutableDictionary dictionary];
	[dictionary addEntriesFromDictionary:@{
		@"name": self.name ?: @"linux",
		@"kernel": self.kernelPath ?: @"",
		@"initrd": self.initrdPath ?: @"",
		@"graphicalInitrd": self.graphicalInitrdPath ?: @"",
		@"installerMode": self.installerMode == VFLInstallerModeText ? @"text" : @"graphical",
		@"displayAspect": self.displayAspect ?: @"",
		@"graphicsBackend": self.graphicsBackend ?: @"virtio",
		@"displayMode": self.displayMode ?: @"window",
		@"displayWidth": @(self.displayWidth),
		@"displayHeight": @(self.displayHeight),
		@"disks": self.diskPaths ?: @[],
		@"readOnlyDisks": self.readOnlyDisks ?: @[],
		@"memoryMB": @(self.memoryMB),
		@"cpuCount": @(self.cpuCount),
		@"commandLine": self.commandLine ?: @"",
		@"distro": self.distroIdentifier ?: @"linux",
		@"network": @(self.networkEnabled),
		@"sharedFolderBookmark": self.sharedFolderBookmark.length > 0
			? [self.sharedFolderBookmark base64EncodedStringWithOptions:0] : @"",
		@"sharedFolderName": self.sharedFolderName ?: @"",
		@"sharedFolderPath": self.sharedFolderPath ?: @"",
		@"mac": self.macAddress ?: @"",
		@"displays": @(self.displayCount),
		@"firstBoot": @(self.firstBoot),
		@"bootMode": @"kernel",
	}];
	if (self.efiFirmwareName.length > 0) {
		dictionary[@"efiFirmware"] = self.efiFirmwareName;
	} else {
		// efiFirmware 是已知字段，空值不要残留成旧字符串。
		[dictionary removeObjectForKey:@"efiFirmware"];
	}
	return dictionary;
}

- (NSString *)efiVariableStorePath {
	// 名字不合法时退回默认名，绝不让它拼进 NVRAM 路径。
	NSString *base = VFLIsPathSafeVMName(self.name) ? self.name : @"linux";
	return [VFLEFIDirectory() stringByAppendingPathComponent:
			[base stringByAppendingPathExtension:@"nvram"]];
}

- (NSString *)effectiveCommandLine {
	if (self.commandLine.length > 0) {
		return self.commandLine;
	}
	// PL011（ttyAMA0）与 virtio-console（hvc0）都带上，串口硬件换哪种都能出日志。
	// panic_on_oops：若 host 侧仍偶发把模块 .text 读成 0 导致 Oops，
	// 立即 panic 重启，避免带已损坏内存继续写盘造成文件系统二次损坏。
	return @"console=ttyAMA0,115200 console=hvc0 loglevel=7 panic=1 panic_on_oops=1";
}

@end

@implementation VFLVMStore

- (instancetype)init {
	return [self initWithDirectory:VFLVirtualMachinesDirectory()];
}

- (instancetype)initWithDirectory:(NSString *)directory {
	self = [super init];
	if (self) {
		_directory = [directory copy];
		[NSFileManager.defaultManager createDirectoryAtPath:directory
							   withIntermediateDirectories:YES
												attributes:nil
													 error:NULL];
	}
	return self;
}

- (NSArray<VFLVMDefinition *> *)definitions {
	NSError *error = nil;
	NSArray<NSString *> *names =
		[NSFileManager.defaultManager contentsOfDirectoryAtPath:self.directory error:&error];
	if (names == nil) {
		return @[];
	}
	NSMutableArray<VFLVMDefinition *> *result = [NSMutableArray array];
	for (NSString *name in [names sortedArrayUsingSelector:@selector(localizedStandardCompare:)]) {
		if (![name.pathExtension isEqualToString:@"json"]) {
			continue;
		}
		NSString *path = [self.directory stringByAppendingPathComponent:name];
		NSData *data = [NSData dataWithContentsOfFile:path];
		if (data == nil) {
			continue;
		}
		NSDictionary *dictionary = [NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
		if (dictionary == nil) {
			continue;
		}
		[result addObject:[VFLVMDefinition definitionWithDictionary:dictionary]];
	}
	return result;
}

- (VFLVMDefinition *)definitionNamed:(NSString *)name {
	// 名字会拼进定义文件路径：路径不安全就拒绝；老名字里的冒号/点开头仍可读。
	if (!VFLIsPathSafeVMName(name)) {
		return nil;
	}
	NSString *path = [self.directory stringByAppendingPathComponent:
					  [name stringByAppendingPathExtension:@"json"]];
	NSData *data = [NSData dataWithContentsOfFile:path];
	if (data == nil) {
		return nil;
	}
	NSDictionary *dictionary = [NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
	return dictionary != nil ? [VFLVMDefinition definitionWithDictionary:dictionary] : nil;
}

- (BOOL)saveDefinition:(VFLVMDefinition *)definition error:(NSError **)error {
	// 写盘前校验：新建名字已在 UI 严格校验，这里只挡路径穿越并兼容老名字。
	if (!VFLIsPathSafeVMName(definition.name)) {
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeInvalidVMName,
				@"虚拟机名不能为空、以点开头或包含 / : 与控制字符，且不超过 80 字符");
		}
		return NO;
	}
	NSData *data = [NSJSONSerialization dataWithJSONObject:definition.dictionaryRepresentation
												   options:NSJSONWritingPrettyPrinted
													 error:error];
	if (data == nil) {
		return NO;
	}
	NSString *path = [self.directory stringByAppendingPathComponent:
					  [definition.name stringByAppendingPathExtension:@"json"]];
	return [data writeToFile:path atomically:YES];
}

- (BOOL)deleteDefinitionNamed:(NSString *)name error:(NSError **)error {
	// 删除同样按名字拼路径；历史名字也必须能删掉，否则无法清理。
	if (!VFLIsPathSafeVMName(name)) {
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeInvalidVMName, @"虚拟机名不合法");
		}
		return NO;
	}
	NSString *path = [self.directory stringByAppendingPathComponent:
					  [name stringByAppendingPathExtension:@"json"]];
	return [NSFileManager.defaultManager removeItemAtPath:path error:error];
}

+ (BOOL)createDiskImageAtPath:(NSString *)path
					 sizeInGB:(unsigned long long)sizeInGB
						error:(NSError **)error {
	if ([NSFileManager.defaultManager fileExistsAtPath:path]) {
		return YES;
	}
	unsigned long long size = sizeInGB * 1024ULL * 1024ULL * 1024ULL;
	if (![NSFileManager.defaultManager createFileAtPath:path contents:nil attributes:nil]) {
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeDefinitionNotFound, @"无法创建磁盘镜像");
		}
		return NO;
	}
	NSFileHandle *handle = [NSFileHandle fileHandleForWritingAtPath:path];
	// 稀疏文件：truncate 只改大小，不立刻占满存储。
	[handle truncateFileAtOffset:size];
	[handle closeFile];
	NSDictionary *attributes = [NSFileManager.defaultManager attributesOfItemAtPath:path error:NULL];
	BOOL ok = [attributes[NSFileSize] unsignedLongLongValue] == size;
	if (!ok && error != NULL) {
		*error = VFLError(VFLErrorCodeSaveFailed, @"无法调整磁盘镜像大小");
	}
	return ok;
}

@end
