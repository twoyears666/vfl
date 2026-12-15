// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLISOBootConfig.h"

/// 会抑制内核输出的参数：安装器走串口时必须去掉，否则屏幕上什么都看不到。
static NSSet<NSString *> *VFLISOSilentArguments(void) {
	static NSSet<NSString *> *arguments = nil;
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		arguments = [NSSet setWithArray:@[ @"quiet", @"splash", @"rhgb", @"loglevel=0", @"loglevel=1" ]];
	});
	return arguments;
}

/// Debian/Ubuntu 用 `---` 分隔内核参数与安装器参数；后半段是 init 脚本读的，
/// 内核用不到，所以只取前半段。
static NSString *VFLISOStripInstallerSection(NSString *arguments) {
	NSRange separator = [arguments rangeOfString:@"---"];
	if (separator.location == NSNotFound) {
		return arguments;
	}
	return [arguments substringToIndex:separator.location];
}

static NSString *VFLISOFilterArguments(NSString *arguments) {
	NSSet<NSString *> *silent = VFLISOSilentArguments();
	NSMutableArray<NSString *> *kept = [NSMutableArray array];
	for (NSString *token in [arguments componentsSeparatedByString:@" "]) {
		if (token.length == 0 || [silent containsObject:token]) {
			continue;
		}
		[kept addObject:token];
	}
	return [kept componentsJoinedByString:@" "];
}

/// 把菜单标题里的引号去掉，并判断是不是图形安装器。
static BOOL VFLISOTitleIsGraphical(NSString *title) {
	return [title.lowercaseString containsString:@"graphical"];
}

static BOOL VFLISOInitrdIsGraphical(NSString *initrdPath) {
	return [initrdPath.lowercaseString containsString:@"/gtk/"]
		|| [initrdPath.lowercaseString containsString:@"gtk/initrd"];
}

/// 把相对路径按配置所在目录补齐。
static NSString *VFLISOResolvePath(NSString *path, NSString *prefix) {
	if (path.length == 0) {
		return nil;
	}
	if ([path hasPrefix:@"/"]) {
		return path;
	}
	return [prefix stringByAppendingPathComponent:path];
}

/// 解析器自己填值：头文件里对外只读，这里补一个可写的类扩展。
@interface VFLISOBootEntry ()
@property (nonatomic, copy, readwrite) NSString *title;
@property (nonatomic, copy, readwrite) NSString *kernelPath;
@property (nonatomic, copy, readwrite, nullable) NSString *initrdPath;
@property (nonatomic, copy, readwrite) NSString *commandLine;
@property (nonatomic, assign, readwrite) BOOL graphical;
@end

@implementation VFLISOBootEntry
@end

@implementation VFLISOBootConfig

+ (instancetype)configWithData:(NSData *)data {
	return [self configWithData:data basePrefix:nil];
}

+ (instancetype)configWithData:(NSData *)data basePrefix:(NSString *)basePrefix {
	if (data.length == 0) {
		return nil;
	}
	NSString *text = [[NSString alloc] initWithData:data encoding:NSISOLatin1StringEncoding];
	if (text.length == 0) {
		return nil;
	}

	NSString *prefix = basePrefix.length > 0 ? basePrefix : @"";
	NSMutableArray<VFLISOBootEntry *> *entries = [NSMutableArray array];

	// 当前正在收集的菜单项。
	NSString *currentTitle = nil;
	NSString *currentKernel = nil;
	NSString *currentInitrd = nil;
	NSString *currentArguments = @"";
	BOOL inMenuEntry = NO;

	// 先把每个 menuentry 块切开：`menuentry '标题' {` 到匹配的 `}`。
	// 不支持嵌套，但 Debian/Ubuntu 的 grub.cfg 里 menuentry 都是平的。
	void (^finishEntry)(void) = ^{
		if (currentKernel.length == 0) {
			return;
		}
		VFLISOBootEntry *entry = [[VFLISOBootEntry alloc] init];
		entry.title = currentTitle ?: @"Install";
		entry.kernelPath = VFLISOResolvePath(currentKernel, prefix);
		entry.initrdPath = VFLISOResolvePath(currentInitrd, prefix);
		entry.commandLine = VFLISOFilterArguments(
			VFLISOStripInstallerSection(currentArguments));
		entry.graphical = VFLISOTitleIsGraphical(currentTitle ?: @"")
			|| VFLISOInitrdIsGraphical(currentInitrd ?: @"");
		[entries addObject:entry];
	};

	for (NSString *rawLine in [text componentsSeparatedByCharactersInSet:
							   [NSCharacterSet newlineCharacterSet]]) {
		NSString *line = [rawLine stringByTrimmingCharactersInSet:
						  [NSCharacterSet whitespaceCharacterSet]];
		if (line.length == 0 || [line hasPrefix:@"#"]) {
			continue;
		}

		// menuentry '标题' { ... }
		if ([line hasPrefix:@"menuentry "]) {
			// 上一个块没收尾（有的配置省略结尾 }）先结算。
			if (inMenuEntry) {
				finishEntry();
			}
			NSRange open = [line rangeOfString:@"'"];
			NSRange openDouble = [line rangeOfString:@"\""];
			NSRange quote = open.location != NSNotFound ? open : openDouble;
			if (quote.location != NSNotFound) {
				NSString *rest = [line substringFromIndex:quote.location + 1];
				NSRange close = [rest rangeOfString:[rest hasPrefix:@"'"] ? @"'" : @"\""];
				currentTitle = close.location != NSNotFound
					? [rest substringToIndex:close.location] : rest;
			} else {
				currentTitle = @"Install";
			}
			currentKernel = nil;
			currentInitrd = nil;
			currentArguments = @"";
			inMenuEntry = YES;
			continue;
		}
		if ([line isEqualToString:@"}"]) {
			if (inMenuEntry) {
				finishEntry();
			}
			inMenuEntry = NO;
			currentTitle = nil;
			currentKernel = nil;
			currentInitrd = nil;
			continue;
		}
		if (!inMenuEntry) {
			continue;
		}

		NSArray<NSString *> *tokens = [line componentsSeparatedByString:@" "];
		NSMutableArray<NSString *> *words = [NSMutableArray array];
		for (NSString *token in tokens) {
			if (token.length > 0) {
				[words addObject:token];
			}
		}
		if (words.count < 2) {
			continue;
		}
		NSString *directive = words[0].lowercaseString;
		if ([directive isEqualToString:@"linux"]
			|| [directive isEqualToString:@"linuxefi"]
			|| [directive isEqualToString:@"kernel"]) {
			if (currentKernel == nil) {
				currentKernel = words[1];
				NSMutableArray<NSString *> *rest = [words mutableCopy];
				[rest removeObjectsInRange:NSMakeRange(0, 2)];
				currentArguments = [rest componentsJoinedByString:@" "];
			}
		} else if ([directive isEqualToString:@"initrd"]
				   || [directive isEqualToString:@"initrdefi"]) {
			if (currentInitrd == nil) {
				currentInitrd = words[1];
			}
		}
	}
	// 文件结尾没有 } 的情况。
	if (inMenuEntry) {
		finishEntry();
	}

	// 有些镜像（isolinux.cfg）用 label + kernel + append 而不是 menuentry。
	if (entries.count == 0) {
		NSString *kernel = nil;
		NSString *initrd = nil;
		NSString *arguments = @"";
		for (NSString *rawLine in [text componentsSeparatedByCharactersInSet:
								   [NSCharacterSet newlineCharacterSet]]) {
			NSString *line = [rawLine stringByTrimmingCharactersInSet:
							  [NSCharacterSet whitespaceCharacterSet]];
			if (line.length == 0 || [line hasPrefix:@"#"]) {
				continue;
			}
			NSArray<NSString *> *words = [line componentsSeparatedByString:@" "];
			if (words.count < 2) {
				continue;
			}
			NSString *directive = words[0].lowercaseString;
			if ([directive isEqualToString:@"kernel"] && kernel == nil) {
				kernel = words[1];
			} else if ([directive isEqualToString:@"initrd"] && initrd == nil) {
				initrd = words[1];
			} else if ([directive isEqualToString:@"append"]) {
				NSArray<NSString *> *rest = [words subarrayWithRange:NSMakeRange(1, words.count - 1)];
				arguments = [rest componentsJoinedByString:@" "];
			}
		}
		if (kernel.length > 0) {
			VFLISOBootEntry *entry = [[VFLISOBootEntry alloc] init];
			entry.title = @"Install";
			entry.kernelPath = VFLISOResolvePath(kernel, prefix);
			entry.initrdPath = VFLISOResolvePath(initrd, prefix);
			entry.commandLine = VFLISOFilterArguments(
				VFLISOStripInstallerSection(arguments));
			entry.graphical = VFLISOInitrdIsGraphical(initrd ?: @"");
			[entries addObject:entry];
		}
	}

	if (entries.count == 0) {
		return nil;
	}

	VFLISOBootConfig *config = [[VFLISOBootConfig alloc] init];
	config->_entries = [entries copy];
	config->_primary = entries.firstObject;
	return config;
}

- (VFLISOBootEntry *)entryForGraphical:(BOOL)graphical {
	VFLISOBootEntry *fallback = nil;
	for (VFLISOBootEntry *entry in self.entries) {
		if (entry.graphical == graphical) {
			return entry;
		}
		if (fallback == nil) {
			fallback = entry;
		}
	}
	return fallback ?: self.entries.firstObject;
}

@end
