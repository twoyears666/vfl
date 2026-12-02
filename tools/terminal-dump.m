// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
//
// terminal-dump — 把一段原始字节喂给 VFLTerminalEmulator，打印屏幕状态。
//
// 用法：
//   terminal-dump <bytes-file> [COLSxROWS]
//
// 输出格式（严格固定，便于 diff）：
//   SIZE <cols> <rows>
//   CURSOR <row> <col> <0|1>        # 1=cursorVisible
//   ACSM <0|1>                      # applicationCursorKeys
//   TEXT
//   <rows 行，去掉行尾空格>
//   TEXTEND
//   ATTR
//   <rows 行，每格一个标记>
//   ATTREND
//
// 只读程序：除了 stdout 什么都不产出；诊断信息一律走 stderr。

#import <Foundation/Foundation.h>

#import "VFLTerminalEmulator.h"

#import <stdio.h>
#import <stdlib.h>
#import <string.h>

/// 重写中的仿真器会加上这两个接口（可变尺寸、应用光标键模式）。
/// 这里按“可选”声明，用 respondsToSelector: 在运行时探测：对旧头文件能编译，
/// 对新头文件也不用改一行。
@interface VFLTerminalEmulator (VFLTerminalDumpOptional)
- (instancetype)initWithColumns:(NSInteger)columns rows:(NSInteger)rows;
- (BOOL)applicationCursorKeys;
@end

static const NSInteger VFLTerminalDumpDefaultColumns = 80;
static const NSInteger VFLTerminalDumpDefaultRows = 25;
/// 单元格 character 超出 BMP 时输出替换字符：unichar 只有 16 位，塞不进去。
static const unichar VFLTerminalDumpReplacementCharacter = 0xFFFD;

static void VFLTerminalDumpUsage(const char *program) {
	fprintf(stderr, "usage: %s <bytes-file> [COLSxROWS]\n", program);
}

/// 解析 "80x25"（大小写 x 都认）。只接受 1...4096 的正整数。
static BOOL VFLTerminalDumpParseSize(NSString *spec, NSInteger *columns, NSInteger *rows) {
	if (spec.length == 0) {
		return NO;
	}
	NSString *normalized = [spec lowercaseString];
	NSArray<NSString *> *parts = [normalized componentsSeparatedByString:@"x"];
	if (parts.count != 2) {
		return NO;
	}
	NSScanner *scanner = [NSScanner scannerWithString:parts[0]];
	NSInteger parsedColumns = 0;
	if (![scanner scanInteger:&parsedColumns] || !scanner.isAtEnd) {
		return NO;
	}
	scanner = [NSScanner scannerWithString:parts[1]];
	NSInteger parsedRows = 0;
	if (![scanner scanInteger:&parsedRows] || !scanner.isAtEnd) {
		return NO;
	}
	if (parsedColumns < 1 || parsedColumns > 4096 || parsedRows < 1 || parsedRows > 4096) {
		return NO;
	}
	*columns = parsedColumns;
	*rows = parsedRows;
	return YES;
}

/// 一行的可见文本：character==0 当空格；超出 BMP 用 U+FFFD。
/// 行尾只裁 0x20，U+00A0（DEC 图形里的不断行空格）等制图字符必须保留。
static NSString *VFLTerminalDumpTextForRow(VFLTerminalEmulator *emulator,
										   NSInteger row,
										   NSInteger columns) {
	NSMutableString *line = [NSMutableString stringWithCapacity:(NSUInteger)columns];
	for (NSInteger column = 0; column < columns; column++) {
		VFLTerminalCell cell = [emulator cellAtColumn:column row:row];
		if (cell.character == 0) {
			[line appendString:@" "];
			continue;
		}
		if (cell.character > 0xFFFF) {
			[line appendFormat:@"%C", VFLTerminalDumpReplacementCharacter];
			continue;
		}
		// 与 UTF-8 locale 下的 %C 等价，但不依赖 setlocale：直接按 unichar 拼串，
		// 最后统一用 UTF-8 写出去。
		[line appendFormat:@"%C", (unichar)cell.character];
	}
	NSUInteger length = line.length;
	while (length > 0 && [line characterAtIndex:length - 1] == ' ') {
		length--;
	}
	return [line substringToIndex:length];
}

/// 一行的属性标记：'.' 普通、'R' 反显、'B' 粗体、'X' 反显+粗体；
/// character==0 的格子输出空格。
static NSString *VFLTerminalDumpAttributesForRow(VFLTerminalEmulator *emulator,
												 NSInteger row,
												 NSInteger columns) {
	NSMutableString *line = [NSMutableString stringWithCapacity:(NSUInteger)columns];
	for (NSInteger column = 0; column < columns; column++) {
		VFLTerminalCell cell = [emulator cellAtColumn:column row:row];
		if (cell.character == 0) {
			[line appendString:@" "];
			continue;
		}
		BOOL bold = (cell.attributes & VFLTerminalAttributeBold) != 0;
		BOOL reverse = (cell.attributes & VFLTerminalAttributeReverse) != 0;
		if (bold && reverse) {
			[line appendString:@"X"];
		} else if (reverse) {
			[line appendString:@"R"];
		} else if (bold) {
			[line appendString:@"B"];
		} else {
			[line appendString:@"."];
		}
	}
	return line;
}

static void VFLTerminalDumpWriteLine(NSString *line) {
	NSData *encoded = [line dataUsingEncoding:NSUTF8StringEncoding];
	if (encoded == nil) {
		return;
	}
	fwrite(encoded.bytes, 1, encoded.length, stdout);
}

int main(int argc, char *argv[]) {
	@autoreleasepool {
		if (argc < 2 || argc > 3) {
			VFLTerminalDumpUsage(argv[0]);
			return 2;
		}

		NSInteger requestedColumns = VFLTerminalDumpDefaultColumns;
		NSInteger requestedRows = VFLTerminalDumpDefaultRows;
		if (argc == 3) {
			NSString *spec = [NSString stringWithUTF8String:argv[2]];
			if (spec == nil || !VFLTerminalDumpParseSize(spec, &requestedColumns, &requestedRows)) {
				fprintf(stderr, "terminal-dump: bad size '%s', expected COLSxROWS (e.g. 80x25)\n", argv[2]);
				return 2;
			}
		}

		NSString *path = [NSString stringWithUTF8String:argv[1]];
		if (path == nil) {
			fprintf(stderr, "terminal-dump: bad path '%s'\n", argv[1]);
			return 2;
		}
		NSData *data = [NSData dataWithContentsOfFile:path];
		if (data == nil) {
			fprintf(stderr, "terminal-dump: cannot read '%s'\n", argv[1]);
			return 1;
		}

		VFLTerminalEmulator *emulator = nil;
		if ([VFLTerminalEmulator instancesRespondToSelector:@selector(initWithColumns:rows:)]) {
			emulator = [[VFLTerminalEmulator alloc] initWithColumns:requestedColumns rows:requestedRows];
		} else {
			// 旧版仿真器固定 80x25，没有可变尺寸接口。
			emulator = [[VFLTerminalEmulator alloc] init];
		}
		if (emulator == nil) {
			fprintf(stderr, "terminal-dump: emulator init failed\n");
			return 1;
		}

		[emulator feed:data];

		NSInteger columns = emulator.columns;
		NSInteger rows = emulator.rows;
		if (columns < 1 || rows < 1) {
			fprintf(stderr, "terminal-dump: emulator reported bad size %ldx%ld\n",
					(long)columns, (long)rows);
			return 1;
		}
		if (columns != requestedColumns || rows != requestedRows) {
			fprintf(stderr,
					"terminal-dump: emulator is %ldx%ld, requested %ldx%ld (no -initWithColumns:rows: yet?)\n",
					(long)columns, (long)rows, (long)requestedColumns, (long)requestedRows);
		}

		BOOL applicationCursorKeys = NO;
		if ([emulator respondsToSelector:@selector(applicationCursorKeys)]) {
			applicationCursorKeys = [emulator applicationCursorKeys];
		}

		VFLTerminalDumpWriteLine([NSString stringWithFormat:@"SIZE %ld %ld\n",
								  (long)columns, (long)rows]);
		VFLTerminalDumpWriteLine([NSString stringWithFormat:@"CURSOR %ld %ld %d\n",
								  (long)emulator.cursorRow,
								  (long)emulator.cursorColumn,
								  emulator.cursorVisible ? 1 : 0]);
		VFLTerminalDumpWriteLine([NSString stringWithFormat:@"ACSM %d\n",
								  applicationCursorKeys ? 1 : 0]);

		VFLTerminalDumpWriteLine(@"TEXT\n");
		for (NSInteger row = 0; row < rows; row++) {
			VFLTerminalDumpWriteLine(VFLTerminalDumpTextForRow(emulator, row, columns));
			VFLTerminalDumpWriteLine(@"\n");
		}
		VFLTerminalDumpWriteLine(@"TEXTEND\n");

		VFLTerminalDumpWriteLine(@"ATTR\n");
		for (NSInteger row = 0; row < rows; row++) {
			VFLTerminalDumpWriteLine(VFLTerminalDumpAttributesForRow(emulator, row, columns));
			VFLTerminalDumpWriteLine(@"\n");
		}
		VFLTerminalDumpWriteLine(@"ATTREND\n");

		return fflush(stdout) == 0 ? 0 : 1;
	}
}
