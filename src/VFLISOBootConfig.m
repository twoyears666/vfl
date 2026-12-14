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

	NSString *kernel = nil;
	NSString *initrd = nil;
	NSString *arguments = @"";

	for (NSString *rawLine in [text componentsSeparatedByCharactersInSet:
							   [NSCharacterSet newlineCharacterSet]]) {
		NSString *line = [rawLine stringByTrimmingCharactersInSet:
						  [NSCharacterSet whitespaceCharacterSet]];
		// 注释行与空行跳过。
		if (line.length == 0 || [line hasPrefix:@"#"]) {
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
		BOOL isKernel = [directive isEqualToString:@"linux"]
			|| [directive isEqualToString:@"linuxefi"]
			|| [directive isEqualToString:@"kernel"];
		BOOL isInitrd = [directive isEqualToString:@"initrd"]
			|| [directive isEqualToString:@"initrdefi"];
		if (isKernel && kernel == nil) {
			kernel = words[1];
			NSMutableArray<NSString *> *rest = [words mutableCopy];
			[rest removeObjectsInRange:NSMakeRange(0, 2)];
			arguments = [rest componentsJoinedByString:@" "];
		} else if (isInitrd && initrd == nil) {
			initrd = words[1];
		}
	}

	if (kernel.length == 0) {
		return nil;
	}

	// 相对路径（isolinux 常见写法）按配置所在目录补齐。
	NSString *prefix = basePrefix.length > 0 ? basePrefix : @"";
	NSString *resolvedKernel = [kernel hasPrefix:@"/"]
		? kernel : [prefix stringByAppendingPathComponent:kernel];
	NSString *resolvedInitrd = nil;
	if (initrd.length > 0) {
		resolvedInitrd = [initrd hasPrefix:@"/"]
			? initrd : [prefix stringByAppendingPathComponent:initrd];
	}

	VFLISOBootConfig *config = [[VFLISOBootConfig alloc] init];
	config->_kernelPath = [resolvedKernel copy];
	config->_initrdPath = [resolvedInitrd copy];
	config->_commandLine = [VFLISOFilterArguments(
		VFLISOStripInstallerSection(arguments)) copy];
	return config;
}

@end
