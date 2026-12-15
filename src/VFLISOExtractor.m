// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLISOExtractor.h"

#import "VFLISOBootConfig.h"

#import "VFLError.h"

#import <string.h>

static const uint32_t VFLISOSectorSize = 2048;
static const NSUInteger VFLISOChunkSize = 4 * 1024 * 1024;
/// 目录记录、递归深度和候选数量都设上限：损坏或恶意 ISO 里的 size 不能变成一次巨型 readDataOfLength。
static const uint64_t VFLISOMaxDirectorySize = 64ULL * 1024ULL * 1024ULL;
static const NSUInteger VFLISOMaxDepth = 8;
static const NSUInteger VFLISOMaxCandidates = 512;

static NSError *VFLISOError(NSString *message) {
	return VFLError(VFLErrorCodeISOParseFailed, @"%@", message ?: @"镜像解析失败");
}

static uint32_t VFLISOLittleEndian32(const uint8_t *bytes) {
	return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8)
		| ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

#pragma mark - 候选文件

@interface VFLISOCandidate : NSObject
@property (nonatomic, copy) NSString *path;
@property (nonatomic, copy) NSString *fileName;
@property (nonatomic, assign) uint32_t extent;
@property (nonatomic, assign) uint32_t length;
@property (nonatomic, assign) NSInteger score;
/// 目录项在 ISO 文件里的绝对偏移；patchGRUBBootEntry 要用它改 extent/length。
@property (nonatomic, assign) uint64_t recordOffset;
@end

@implementation VFLISOCandidate
@end

static BOOL VFLISOKernelName(NSString *lowercaseName) {
	return [lowercaseName hasPrefix:@"vmlinuz"]
		|| [lowercaseName hasPrefix:@"vmlinux"]
		|| [lowercaseName hasPrefix:@"zimage"]
		|| [lowercaseName hasPrefix:@"kernel"]
		|| [lowercaseName isEqualToString:@"image"]
		|| [lowercaseName hasPrefix:@"image-"];
}

static BOOL VFLISOInitrdName(NSString *lowercaseName) {
	return [lowercaseName hasPrefix:@"initrd"]
		|| [lowercaseName hasPrefix:@"initramfs"]
		|| [lowercaseName hasPrefix:@"uinitrd"];
}

/// 目录布局打分：Ubuntu/Debian 的 casper、live 优先，其次 isolinux / pxeboot / boot。
static NSInteger VFLISOPathScore(NSString *path) {
	NSString *lowercase = path.lowercaseString;
	if ([lowercase containsString:@"/casper/"]) {
		return 50;
	}
	if ([lowercase containsString:@"/live/"]) {
		return 45;
	}
	if ([lowercase containsString:@"/images/pxeboot/"]) {
		return 40;
	}
	if ([lowercase containsString:@"/isolinux/"]) {
		return 35;
	}
	if ([lowercase containsString:@"/boot/"]) {
		return 30;
	}
	if ([lowercase containsString:@"/install"]) {
		return 20;
	}
	return 10;
}

#pragma mark - 扫描

@interface VFLISOScanner : NSObject
@property (nonatomic, strong) NSFileHandle *handle;
@property (nonatomic, strong) NSMutableArray<VFLISOCandidate *> *candidates;
/// EFI 启动文件目录项（BOOTAA64.EFI / GRUBAA64.EFI），供 patchGRUBBootEntry 使用。
@property (nonatomic, strong) NSMutableArray<VFLISOCandidate *> *bootEntries;
/// 启动配置文件（grub.cfg / isolinux.cfg / syslinux.cfg）。按配置解析出的
/// 内核/initrd 路径比按文件名猜可靠：同一镜像里常有文本版和图形版两套 initrd。
@property (nonatomic, strong) NSMutableArray<VFLISOCandidate *> *configFiles;
/// ISO 文件实际大小，所有 extent/size 都先和它比对再读取。
@property (nonatomic, assign) uint64_t fileSize;
/// 达到上限后停止递归与收集，避免继续扫描。
@property (nonatomic, assign) BOOL aborted;
@end

@implementation VFLISOScanner

- (void)scanExtent:(uint32_t)extent size:(uint32_t)size prefix:(NSString *)prefix depth:(NSUInteger)depth {
	if (size == 0 || extent == 0 || depth > VFLISOMaxDepth || self.aborted) {
		return;
	}
	// 读取前先按 ISO 实际大小校验 extent*2048+size；越界或超过目录上限就跳过，避免 OOM。
	uint64_t start = (uint64_t)extent * VFLISOSectorSize;
	if (size > VFLISOMaxDirectorySize || start > self.fileSize || size > self.fileSize - start) {
		NSLog(@"[VFL ISO] 目录记录越界或过大（extent=%u size=%u），跳过：%@", extent, size, prefix);
		return;
	}
	@try {
		[self.handle seekToOffset:(unsigned long long)extent * VFLISOSectorSize error:NULL];
	} @catch (NSException *exception) {
		return;
	}
	NSData *data = [self.handle readDataOfLength:size];
	if (data.length == 0) {
		return;
	}
	const uint8_t *bytes = data.bytes;
	NSUInteger offset = 0;
	while (offset + 34 <= data.length) {
		uint8_t recordLength = bytes[offset];
		if (recordLength == 0) {
			// 记录不跨扇区：0 长度表示本扇区剩余部分都是填充。
			offset = (offset / VFLISOSectorSize + 1) * VFLISOSectorSize;
			continue;
		}
		if (offset + recordLength > data.length) {
			break;
		}
		uint8_t flags = bytes[offset + 25];
		uint8_t nameLength = bytes[offset + 32];
		if (33 + nameLength > recordLength) {
			offset += recordLength;
			continue;
		}
		const uint8_t *nameBytes = bytes + offset + 33;
		// 0x00 / 0x01 是 "." 与 ".."。
		if (nameLength == 1 && (nameBytes[0] == 0x00 || nameBytes[0] == 0x01)) {
			offset += recordLength;
			continue;
		}
		NSString *name = [[NSString alloc] initWithBytes:nameBytes
												 length:nameLength
											   encoding:NSASCIIStringEncoding];
		NSRange versionRange = [name rangeOfString:@";"];
		if (versionRange.location != NSNotFound) {
			name = [name substringToIndex:versionRange.location];
		}
		if ([name hasSuffix:@"."] && name.length > 1) {
			name = [name substringToIndex:name.length - 1];
		}
		if (name.length == 0) {
			offset += recordLength;
			continue;
		}

		uint32_t recordExtent = VFLISOLittleEndian32(bytes + offset + 2);
		uint32_t recordSize = VFLISOLittleEndian32(bytes + offset + 10);
		NSString *path = [prefix stringByAppendingPathComponent:name];
		NSString *lowercase = name.lowercaseString;

		// /EFI/BOOT 下的 arm64 启动文件：记录目录项位置，供 patchGRUBBootEntry 改写。
		if (([lowercase isEqualToString:@"bootaa64.efi"] || [lowercase isEqualToString:@"grubaa64.efi"])
			&& [path.lowercaseString containsString:@"/efi/boot/"]
			&& self.bootEntries.count < 16) {
			uint64_t candidateStart = (uint64_t)recordExtent * VFLISOSectorSize;
			if (recordSize > 0 && candidateStart <= self.fileSize
				&& recordSize <= self.fileSize - candidateStart) {
				VFLISOCandidate *entry = [[VFLISOCandidate alloc] init];
				entry.path = path;
				entry.fileName = name;
				entry.extent = recordExtent;
				entry.length = recordSize;
				entry.recordOffset = start + offset;
				[self.bootEntries addObject:entry];
			}
		}

		// 启动配置文件：留到扫描结束后解析出精确的内核/initrd 路径。
		if ([lowercase hasSuffix:@".cfg"] && recordSize > 0 && recordSize <= 1024 * 1024
			&& self.configFiles.count < 32) {
			uint64_t cfgStart = (uint64_t)recordExtent * VFLISOSectorSize;
			if (cfgStart <= self.fileSize && recordSize <= self.fileSize - cfgStart) {
				VFLISOCandidate *config = [[VFLISOCandidate alloc] init];
				config.path = path;
				config.fileName = name;
				config.extent = recordExtent;
				config.length = recordSize;
				[self.configFiles addObject:config];
			}
		}

		if ((flags & 0x02) != 0) {
			[self scanExtent:recordExtent size:recordSize prefix:path depth:depth + 1];
		} else {
			BOOL isKernel = VFLISOKernelName(lowercase);
			BOOL isInitrd = VFLISOInitrdName(lowercase);
			if ((isKernel || isInitrd) && recordSize > 0) {
				if (self.candidates.count >= VFLISOMaxCandidates) {
					// 候选太多就停止整棵目录树的扫描，限制内存与耗时。
					self.aborted = YES;
					NSLog(@"[VFL ISO] 候选文件超过 %lu 个，停止扫描",
						  (unsigned long)VFLISOMaxCandidates);
					break;
				}
				uint64_t candidateStart = (uint64_t)recordExtent * VFLISOSectorSize;
				if (recordExtent == 0 || candidateStart > self.fileSize
					|| recordSize > self.fileSize - candidateStart) {
					NSLog(@"[VFL ISO] 候选文件越界（extent=%u size=%u），跳过：%@",
						  recordExtent, recordSize, path);
					offset += recordLength;
					continue;
				}
				VFLISOCandidate *candidate = [[VFLISOCandidate alloc] init];
				candidate.path = path;
				candidate.fileName = name;
				candidate.extent = recordExtent;
				candidate.length = recordSize;
				candidate.score = VFLISOPathScore(path) + (isKernel ? 5 : 0) + (isInitrd ? 4 : 0);
				[self.candidates addObject:candidate];
			}
		}
		offset += recordLength;
	}
}

@end

#pragma mark - PVD 读取与扫描初始化（两个公开方法共用）

/// 从当前位置（PVD 扇区已由调用方 seek 到位）读取主卷描述符，取出根目录 extent/size。
/// 不捕获异常：seek/read 异常由各调用方按原有策略处理。
static BOOL VFLISOReadPVD(NSFileHandle *handle, uint32_t *outExtent, uint32_t *outSize, NSError **error) {
	NSData *primary = [handle readDataOfLength:VFLISOSectorSize];
	if (primary.length < 190 || memcmp(primary.bytes + 1, "CD001", 5) != 0) {
		if (error != NULL) {
			*error = VFLISOError(@"不是 ISO9660 镜像（可能用了 UDF 布局）");
		}
		return NO;
	}
	const uint8_t *primaryBytes = primary.bytes;
	*outExtent = VFLISOLittleEndian32(primaryBytes + 156 + 2);
	*outSize = VFLISOLittleEndian32(primaryBytes + 156 + 10);
	return YES;
}

/// 按 ISO 实际大小校验 PVD 根目录记录：extent*2048+size 不越界，且 size 不超过 64MB。
static BOOL VFLISOValidatedRoot(uint32_t extent, uint32_t size, uint64_t fileSize, NSError **error) {
	uint64_t rootStart = (uint64_t)extent * VFLISOSectorSize;
	if (extent == 0 || size == 0 || size > VFLISOMaxDirectorySize
		|| rootStart > fileSize || size > fileSize - rootStart) {
		if (error != NULL) {
			*error = VFLISOError(@"ISO 根目录记录越界或过大");
		}
		return NO;
	}
	return YES;
}

/// 创建并初始化扫描器（含根目录扫描），提取与 patch 两条路径共用。
static VFLISOScanner *VFLISONewScanner(NSFileHandle *handle, uint64_t fileSize,
										uint32_t rootExtent, uint32_t rootSize) {
	VFLISOScanner *scanner = [[VFLISOScanner alloc] init];
	scanner.handle = handle;
	scanner.fileSize = fileSize;
	scanner.candidates = [NSMutableArray array];
	scanner.bootEntries = [NSMutableArray array];
	scanner.configFiles = [NSMutableArray array];
	[scanner scanExtent:rootExtent size:rootSize prefix:@"/" depth:0];
	return scanner;
}


/// 在扫描结果里按 ISO 内路径查找文件（大小写不敏感）。
static VFLISOCandidate *VFLISOFindCandidate(NSArray<VFLISOCandidate *> *candidates, NSString *path) {
	NSString *normalized = path.lowercaseString;
	if ([normalized hasPrefix:@"/"]) {
		normalized = [normalized substringFromIndex:1];
	}
	for (VFLISOCandidate *candidate in candidates) {
		NSString *candidatePath = candidate.path.lowercaseString;
		if ([candidatePath hasPrefix:@"/"]) {
			candidatePath = [candidatePath substringFromIndex:1];
		}
		if ([candidatePath isEqualToString:normalized]) {
			return candidate;
		}
	}
	return nil;
}

/// 优先按镜像自带的启动配置解析内核/initrd。同一镜像里常有文本版和图形版
/// 两套 initrd，按文件名猜容易配错；配置里写的是配套关系。
/// 在解析出的条目里找指定类型的第一条。
static VFLISOBootEntry *VFLISOFirstEntry(NSArray<VFLISOBootEntry *> *entries, BOOL graphical) {
	for (VFLISOBootEntry *entry in entries) {
		if (entry.graphical == graphical) {
			return entry;
		}
	}
	return nil;
}

/// 优先按镜像自带的启动配置解析内核/initrd，同时拿到文本与图形两套 initrd。
/// 同一镜像里常有文本版和图形版两套 initrd，按文件名猜容易配错；配置里写的是配套关系。
static BOOL VFLISOConfigCandidates(VFLISOScanner *scanner,
								   VFLISOCandidate **outKernel,
								   VFLISOCandidate **outInitrd,
								   VFLISOCandidate **outGraphicalInitrd,
								   NSString **outCommandLine) {
	for (VFLISOCandidate *config in scanner.configFiles) {
		NSData *data = nil;
		@try {
			[scanner.handle seekToOffset:(unsigned long long)config.extent * VFLISOSectorSize error:NULL];
			data = [scanner.handle readDataOfLength:config.length];
		} @catch (NSException *exception) {
			continue;
		}
		if (data.length == 0) {
			continue;
		}
		NSString *prefix = [config.path stringByDeletingLastPathComponent];
		VFLISOBootConfig *parsed = [VFLISOBootConfig configWithData:data basePrefix:prefix];
		if (parsed == nil) {
			continue;
		}
		VFLISOBootEntry *text = VFLISOFirstEntry(parsed.entries, NO);
		VFLISOBootEntry *graphical = VFLISOFirstEntry(parsed.entries, YES);
		VFLISOBootEntry *primary = text ?: graphical;
		if (primary == nil) {
			continue;
		}
		VFLISOCandidate *kernel = VFLISOFindCandidate(scanner.candidates, primary.kernelPath);
		if (kernel == nil) {
			continue;
		}
		VFLISOCandidate *initrd = (text.initrdPath.length > 0)
			? VFLISOFindCandidate(scanner.candidates, text.initrdPath) : nil;
		VFLISOCandidate *graphicalInitrd = (graphical.initrdPath.length > 0)
			? VFLISOFindCandidate(scanner.candidates, graphical.initrdPath) : nil;
		*outKernel = kernel;
		*outInitrd = initrd;
		*outGraphicalInitrd = graphicalInitrd;
		*outCommandLine = primary.commandLine;
		NSLog(@"[VFL ISO] 按配置 %@ 解析：内核 %@，文本 initrd %@，图形 initrd %@", config.path,
			  kernel.path, initrd.path ?: @"（无）", graphicalInitrd.path ?: @"（无）");
		return YES;
	}
	return NO;
}

#pragma mark -

@implementation VFLISOExtractor

+ (BOOL)extractBootFilesFromISOAtPath:(NSString *)isoPath
						intoDirectory:(NSString *)directory
							   kernel:(NSString *_Nullable *_Nullable)kernelPath
							   initrd:(NSString *_Nullable *_Nullable)initrdPath
					graphicalInitrd:(NSString *_Nullable *_Nullable)graphicalInitrdPath
						  commandLine:(NSString *_Nullable *_Nullable)commandLine
								error:(NSError **)error {
	if (kernelPath != NULL) {
		*kernelPath = nil;
	}
	if (initrdPath != NULL) {
		*initrdPath = nil;
	}
	if (graphicalInitrdPath != NULL) {
		*graphicalInitrdPath = nil;
	}
	if (commandLine != NULL) {
		*commandLine = nil;
	}
	NSFileHandle *handle = [NSFileHandle fileHandleForReadingAtPath:isoPath];
	if (handle == nil) {
		if (error != NULL) {
			*error = VFLISOError(@"打不开安装镜像");
		}
		return NO;
	}
	// 所有 extent/size 校验都以文件真实大小为准，不能相信 ISO 头里的数字。
	uint64_t fileSize = [[NSFileManager.defaultManager attributesOfItemAtPath:isoPath
																   error:NULL][NSFileSize] unsignedLongLongValue];
	if (fileSize < (uint64_t)17 * VFLISOSectorSize) {
		if (error != NULL) {
			*error = VFLISOError(@"镜像太短，不是有效的 ISO");
		}
		return NO;
	}

	@try {
		[handle seekToOffset:16 * VFLISOSectorSize error:NULL];
	} @catch (NSException *exception) {
		if (error != NULL) {
			*error = VFLISOError(@"镜像太短，不是有效的 ISO");
		}
		return NO;
	}
	uint32_t rootExtent = 0;
	uint32_t rootSize = 0;
	if (!VFLISOReadPVD(handle, &rootExtent, &rootSize, error)) {
		return NO;
	}
	// PVD 的 rootSize 同样先校验 extent*2048+size 与 64MB 上限，再交给扫描器读取。
	if (!VFLISOValidatedRoot(rootExtent, rootSize, fileSize, error)) {
		NSLog(@"[VFL ISO] 根目录记录越界或过大（extent=%u size=%u，文件 %llu 字节）",
			  rootExtent, rootSize, (unsigned long long)fileSize);
		return NO;
	}
	VFLISOScanner *scanner = VFLISONewScanner(handle, fileSize, rootExtent, rootSize);

	VFLISOCandidate *bestKernel = nil;
	VFLISOCandidate *bestInitrd = nil;
	VFLISOCandidate *bestGraphicalInitrd = nil;
	NSString *parsedCommandLine = nil;
	// 优先按镜像自带的启动配置解析；解析不出再回退按文件名打分。
	BOOL resolvedFromConfig = VFLISOConfigCandidates(scanner, &bestKernel,
													 &bestInitrd, &bestGraphicalInitrd,
													 &parsedCommandLine);
	if (!resolvedFromConfig) {
		for (VFLISOCandidate *candidate in scanner.candidates) {
			BOOL isInitrd = VFLISOInitrdName(candidate.fileName.lowercaseString);
			if (isInitrd) {
				if (bestInitrd == nil || candidate.score > bestInitrd.score) {
					bestInitrd = candidate;
				}
			} else if (bestKernel == nil || candidate.score > bestKernel.score) {
				bestKernel = candidate;
			}
		}
	}
	if (bestKernel == nil) {
		if (error != NULL) {
			*error = VFLISOError(@"镜像里没找到 vmlinuz / Image 内核");
		}
		return NO;
	}

	NSError *directoryError = nil;
	if (![NSFileManager.defaultManager createDirectoryAtPath:directory
								withIntermediateDirectories:YES
												 attributes:nil
													  error:&directoryError]) {
		if (error != NULL) {
			*error = directoryError;
		}
		return NO;
	}

	NSString *kernelDestination = [directory stringByAppendingPathComponent:bestKernel.fileName];
	if (![self copyCandidate:bestKernel toPath:kernelDestination handle:handle error:error]) {
		return NO;
	}
	if (kernelPath != NULL) {
		*kernelPath = kernelDestination;
	}

	// 两套 initrd 在镜像里同名（INITRD.GZ），落到同一目录会互相覆盖，
	// 图形安装器那份加 -GTK 后缀区分。
	if (bestInitrd != nil) {
		NSString *initrdDestination = [directory stringByAppendingPathComponent:bestInitrd.fileName];
		if (![self copyCandidate:bestInitrd toPath:initrdDestination handle:handle error:error]) {
			return NO;
		}
		if (initrdPath != NULL) {
			*initrdPath = initrdDestination;
		}
	}
	if (bestGraphicalInitrd != nil) {
		NSString *graphicalName = bestGraphicalInitrd.fileName;
		if (bestInitrd != nil && [graphicalName isEqualToString:bestInitrd.fileName]) {
			NSString *extension = graphicalName.pathExtension;
			NSString *stem = graphicalName.stringByDeletingPathExtension;
			graphicalName = [NSString stringWithFormat:@"%@-GTK%@%@", stem,
							 extension.length > 0 ? @"." : @"", extension];
		}
		NSString *graphicalDestination = [directory stringByAppendingPathComponent:graphicalName];
		if (![self copyCandidate:bestGraphicalInitrd toPath:graphicalDestination
						   handle:handle error:error]) {
			return NO;
		}
		if (graphicalInitrdPath != NULL) {
			*graphicalInitrdPath = graphicalDestination;
		}
	}
	return YES;
}

/// 分块拷贝，避免把几百 MB 的 initrd 一次性读进内存。
+ (BOOL)copyCandidate:(VFLISOCandidate *)candidate
			   toPath:(NSString *)path
			   handle:(NSFileHandle *)handle
				error:(NSError **)error {
	[NSFileManager.defaultManager createFileAtPath:path contents:nil attributes:nil];
	NSFileHandle *output = [NSFileHandle fileHandleForWritingAtPath:path];
	if (output == nil) {
		if (error != NULL) {
			*error = VFLISOError([NSString stringWithFormat:@"无法写入 %@", path]);
		}
		return NO;
	}
	uint64_t remaining = candidate.length;
	@try {
		[handle seekToOffset:(unsigned long long)candidate.extent * VFLISOSectorSize error:NULL];
		while (remaining > 0) {
			NSUInteger chunk = (NSUInteger)MIN(remaining, (uint64_t)VFLISOChunkSize);
			NSData *data = [handle readDataOfLength:chunk];
			if (data.length == 0) {
				break;
			}
			[output writeData:data];
			remaining -= data.length;
		}
		[output closeFile];
	} @catch (NSException *exception) {
		[output closeFile];
		if (error != NULL) {
			*error = VFLISOError([NSString stringWithFormat:@"抽取 %@ 失败：%@",
								  candidate.fileName, exception.reason ?: @"读写错误"]);
		}
		return NO;
	}
	if (remaining > 0) {
		if (error != NULL) {
			*error = VFLISOError([NSString stringWithFormat:@"%@ 数据不完整", candidate.fileName]);
		}
		return NO;
	}
	return YES;
}

#pragma mark - 启动项修补

static void VFLISOAppendBigEndian32(NSMutableData *data, uint32_t value) {
	uint8_t bytes[4] = {
		(uint8_t)(value >> 24), (uint8_t)(value >> 16),
		(uint8_t)(value >> 8), (uint8_t)value,
	};
	[data appendBytes:bytes length:4];
}

/// 把 BOOTAA64.EFI 的目录项改指向 GRUBAA64.EFI 的数据区。
/// 目录项里 extent 和长度各存两份（小端 + 大端），四段都要改。
+ (BOOL)patchGRUBBootEntryInISOAtPath:(NSString *)isoPath
							   toPath:(NSString *)destinationPath
								error:(NSError **)error {
	if ([isoPath isEqualToString:destinationPath]) {
		if (error != NULL) {
			*error = VFLISOError(@"修补后的镜像不能覆盖原镜像");
		}
		return NO;
	}
	NSFileManager *manager = NSFileManager.defaultManager;
	uint64_t fileSize = [[manager attributesOfItemAtPath:isoPath error:NULL][NSFileSize] unsignedLongLongValue];
	if (fileSize < (uint64_t)17 * VFLISOSectorSize) {
		if (error != NULL) {
			*error = VFLISOError(@"镜像太短，不是有效的 ISO");
		}
		return NO;
	}
	NSFileHandle *handle = [NSFileHandle fileHandleForReadingAtPath:isoPath];
	if (handle == nil) {
		if (error != NULL) {
			*error = VFLISOError(@"打不开安装镜像");
		}
		return NO;
	}
	uint32_t rootExtent = 0;
	uint32_t rootSize = 0;
	@try {
		[handle seekToOffset:16 * VFLISOSectorSize error:NULL];
		if (!VFLISOReadPVD(handle, &rootExtent, &rootSize, error)) {
			[handle closeFile];
			return NO;
		}
	} @catch (NSException *exception) {
		[handle closeFile];
		if (error != NULL) {
			*error = VFLISOError(@"不是 ISO9660 镜像（可能用了 UDF 布局）");
		}
		return NO;
	}
	if (!VFLISOValidatedRoot(rootExtent, rootSize, fileSize, error)) {
		[handle closeFile];
		return NO;
	}
	VFLISOScanner *scanner = VFLISONewScanner(handle, fileSize, rootExtent, rootSize);
	[handle closeFile];

	VFLISOCandidate *boot = nil;
	VFLISOCandidate *grub = nil;
	for (VFLISOCandidate *entry in scanner.bootEntries) {
		NSString *base = entry.fileName.lowercaseString;
		if ([base hasPrefix:@"bootaa64.efi"]) {
			boot = entry;
		} else if ([base hasPrefix:@"grubaa64.efi"]) {
			grub = entry;
		}
	}
	if (boot == nil || grub == nil) {
		if (error != NULL) {
			*error = VFLISOError(boot == nil
				? @"镜像 /EFI/BOOT 下找不到 BOOTAA64.EFI"
				: @"镜像 /EFI/BOOT 下找不到 GRUBAA64.EFI");
		}
		return NO;
	}
	if (boot.recordOffset + 34 > fileSize || grub.recordOffset + 34 > fileSize) {
		if (error != NULL) {
			*error = VFLISOError(@"启动项目录项越界");
		}
		return NO;
	}

	if ([manager fileExistsAtPath:destinationPath] && ![manager removeItemAtPath:destinationPath error:error]) {
		return NO;
	}
	if (![manager copyItemAtPath:isoPath toPath:destinationPath error:error]) {
		return NO;
	}
	NSFileHandle *output = [NSFileHandle fileHandleForUpdatingAtPath:destinationPath];
	if (output == nil) {
		if (error != NULL) {
			*error = VFLISOError(@"打不开修补后的镜像");
		}
		return NO;
	}
	NSMutableData *fields = [NSMutableData dataWithCapacity:16];
	VFLISOAppendBigEndian32(fields, grub.extent);
	VFLISOAppendBigEndian32(fields, grub.length);
	// 上面先写大端两段，再在前面插小端两段，最终顺序是 LE(extent) BE(extent) LE(len) BE(len)。
	NSMutableData *patch = [NSMutableData dataWithCapacity:16];
	uint8_t le[4] = {
		(uint8_t)grub.extent, (uint8_t)(grub.extent >> 8),
		(uint8_t)(grub.extent >> 16), (uint8_t)(grub.extent >> 24),
	};
	[patch appendBytes:le length:4];
	[patch appendData:[fields subdataWithRange:NSMakeRange(0, 4)]];
	le[0] = (uint8_t)grub.length;
	le[1] = (uint8_t)(grub.length >> 8);
	le[2] = (uint8_t)(grub.length >> 16);
	le[3] = (uint8_t)(grub.length >> 24);
	[patch appendBytes:le length:4];
	[patch appendData:[fields subdataWithRange:NSMakeRange(4, 4)]];
	@try {
		[output seekToOffset:boot.recordOffset + 2 error:NULL];
		[output writeData:patch];
		[output synchronizeFile];
		[output closeFile];
	} @catch (NSException *exception) {
		[output closeFile];
		if (error != NULL) {
			*error = VFLISOError([NSString stringWithFormat:@"写入修补镜像失败：%@",
								  exception.reason ?: @"未知错误"]);
		}
		return NO;
	}
	NSLog(@"[VFL ISO] 已把 %@ 的启动项指向 %@（extent=%u size=%u）",
		  boot.path, grub.path, grub.extent, grub.length);
	return YES;
}

@end
