// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
//
// VFLTerminalEmulator 的回归测试。纯 Foundation，不需要设备也不需要 pyte：
//   clang -fobjc-arc -isysroot "$(xcrun --sdk macosx --show-sdk-path)" \
//         -I src tools/terminal-test.m src/VFLTerminalEmulator.m \
//         -o /tmp/terminal-test -framework Foundation && /tmp/terminal-test
//
// 每个用例对应 newt/d-i 在串口上真正会发的序列，覆盖曾经出过问题的行为：
// 延迟换行、DECSTBM、备用屏、DEC 图形、SGR 反显、UTF-8、CSI 0 参数等。

#import <Foundation/Foundation.h>

#import "VFLTerminalEmulator.h"

static int VFLTestFailureCount = 0;
static int VFLTestCaseCount = 0;

static void VFLTestExpect(BOOL condition, const char *what) {
	VFLTestCaseCount++;
	if (condition) {
		printf("  ok   %s\n", what);
	} else {
		printf("  FAIL %s\n", what);
		VFLTestFailureCount++;
	}
}

static void VFLTestFeed(VFLTerminalEmulator *emulator, const char *text) {
	[emulator feed:[NSData dataWithBytes:text length:strlen(text)]];
}

/// 把整行还原成字符串（去尾部空格），失败时打出来方便定位。
static NSString *VFLTestRowText(VFLTerminalEmulator *emulator, NSInteger row) {
	NSMutableString *line = [NSMutableString string];
	for (NSInteger column = 0; column < emulator.columns; column++) {
		VFLTerminalCell cell = [emulator cellAtColumn:column row:row];
		if (cell.character == 0 || cell.character > 0xFFFF) {
			[line appendString:@" "];
		} else {
			[line appendFormat:@"%C", (unichar)cell.character];
		}
	}
	while ([line hasSuffix:@" "]) {
		[line deleteCharactersInRange:NSMakeRange(line.length - 1, 1)];
	}
	return line;
}

static void VFLTestExpectRow(VFLTerminalEmulator *emulator, NSInteger row,
							 const char *expected, const char *what) {
	NSString *actual = VFLTestRowText(emulator, row);
	BOOL equal = [actual isEqualToString:[NSString stringWithUTF8String:expected]];
	VFLTestExpect(equal, what);
	if (!equal) {
		printf("       期望 [%s]\n       实际 [%s]\n", expected, actual.UTF8String);
	}
}

/// 喂一份真实抓包：Debian installer 的 newt 界面字节流。
static void VFLTestFeedFile(VFLTerminalEmulator *emulator, const char *path) {
	NSData *data = [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:path]];
	if (data == nil) {
		VFLTestExpect(NO, "能读到 tools/fixtures/debian-newt-tui.bin");
		return;
	}
	VFLTestExpect(YES, "能读到 tools/fixtures/debian-newt-tui.bin");
	[emulator feed:data];
}

static VFLTerminalEmulator *VFLTestNew(void) {
	return [[VFLTerminalEmulator alloc] init];
}

int main(void) {
	@autoreleasepool {
		VFLTerminalEmulator *emulator = nil;
		char full[81];
		memset(full, 'X', sizeof(full) - 1);
		full[sizeof(full) - 1] = '\0';

		printf("基本写入\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "HELLO");
		VFLTestExpectRow(emulator, 0, "HELLO", "写入文本");
		VFLTestExpect(emulator.cursorColumn == 5 && emulator.cursorRow == 0, "光标跟随");
		VFLTestExpect(emulator.columns == 80 && emulator.rows == 25, "默认 80x25");

		printf("延迟换行\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, full);
		VFLTestExpect(emulator.cursorColumn == 79 && emulator.cursorRow == 0, "写满末列后停在第 79 列");
		VFLTestFeed(emulator, "\r");
		VFLTestFeed(emulator, "Y");
		VFLTestExpect(emulator.cursorRow == 0, "CR 之后写字符不能多滚一行");
		VFLTestExpect([emulator cellAtColumn:0 row:0].character == 'Y', "Y 覆盖首列");

		emulator = VFLTestNew();
		VFLTestFeed(emulator, full);
		VFLTestFeed(emulator, "Z");
		VFLTestExpect(emulator.cursorRow == 1 && emulator.cursorColumn == 1, "末列后直接写字符应折行");
		VFLTestExpect([emulator cellAtColumn:0 row:1].character == 'Z', "Z 落在第二行");

		printf("光标定位与移动\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b[10;20H");
		VFLTestExpect(emulator.cursorRow == 9 && emulator.cursorColumn == 19, "CUP 定位");
		VFLTestFeed(emulator, "\x1b[3A");
		VFLTestExpect(emulator.cursorRow == 6, "CUU 上移");
		VFLTestFeed(emulator, "\x1b[2B");
		VFLTestExpect(emulator.cursorRow == 8, "CUD 下移");
		VFLTestFeed(emulator, "\x1b[5C");
		VFLTestExpect(emulator.cursorColumn == 24, "CUF 右移");
		VFLTestFeed(emulator, "\x1b[4D");
		VFLTestExpect(emulator.cursorColumn == 20, "CUB 左移");
		VFLTestFeed(emulator, "\x1b[0A");
		VFLTestExpect(emulator.cursorRow == 7, "CSI 0A 按 1 处理");
		VFLTestFeed(emulator, "\x1b[5G");
		VFLTestExpect(emulator.cursorColumn == 4, "CHA 绝对列");
		VFLTestFeed(emulator, "\x1b[3d");
		VFLTestExpect(emulator.cursorRow == 2, "VPA 绝对行");

		printf("擦除\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "ABCDE\x1b[3G\x1b[K");
		VFLTestExpectRow(emulator, 0, "AB", "EL 0 擦到行尾");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "ABCDE\x1b[3G\x1b[1K");
		VFLTestExpectRow(emulator, 0, "   DE", "EL 1 擦到行首（含光标位）");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "ABCDE\x1b[2J");
		VFLTestExpectRow(emulator, 0, "", "ED 2 清屏");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "ABCDE\x1b[1;1H\x1b[2X");
		VFLTestExpectRow(emulator, 0, "  CDE", "ECH 擦字符");

		printf("插入与删除\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "ABCDE\x1b[1;2H\x1b[2@");
		VFLTestExpectRow(emulator, 0, "A  BCDE", "ICH 插入空字符");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "ABCDE\x1b[1;2H\x1b[2P");
		VFLTestExpectRow(emulator, 0, "ADE", "DCH 删除字符");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "A\r\nB\r\nC\x1b[1;1H\x1b[L");
		VFLTestExpectRow(emulator, 0, "", "IL 插入空行");
		VFLTestExpectRow(emulator, 1, "A", "IL 把原内容下移");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "A\r\nB\r\nC\x1b[1;1H\x1b[M");
		VFLTestExpectRow(emulator, 0, "B", "DL 删除首行");

		printf("滚动区\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b[5;10H\x1b[2;4r");
		VFLTestExpect(emulator.cursorRow == 0 && emulator.cursorColumn == 0, "DECSTBM 归位光标");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "A\r\nB\r\nC\r\nD\r\nE\x1b[2;4r\x1b[4;1H\n");
		VFLTestExpectRow(emulator, 0, "A", "滚动区外第一行不受影响");
		VFLTestExpectRow(emulator, 1, "C", "滚动区内整体上滚");
		VFLTestExpectRow(emulator, 4, "E", "滚动区外末行不受影响");

		printf("SGR\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b[7mAB\x1b[27mC");
		VFLTestExpect(([emulator cellAtColumn:0 row:0].attributes & VFLTerminalAttributeReverse) != 0, "SGR 7 反显");
		VFLTestExpect(([emulator cellAtColumn:2 row:0].attributes & VFLTerminalAttributeReverse) == 0, "SGR 27 关反显");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b[1mB\x1b[0mN");
		VFLTestExpect(([emulator cellAtColumn:0 row:0].attributes & VFLTerminalAttributeBold) != 0, "SGR 1 粗体");
		VFLTestExpect(([emulator cellAtColumn:1 row:0].attributes & VFLTerminalAttributeBold) == 0, "SGR 0 复位");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b[31;44mX");
		VFLTestExpect([emulator cellAtColumn:0 row:0].foreground == 1, "SGR 31 前景红");
		VFLTestExpect([emulator cellAtColumn:0 row:0].background == 4, "SGR 44 背景蓝");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b[31;44mX\x1b[39;49mY");
		VFLTestExpect([emulator cellAtColumn:1 row:0].foreground == 7, "SGR 39 恢复默认前景");
		VFLTestExpect([emulator cellAtColumn:1 row:0].background == 0, "SGR 49 恢复默认背景");

		printf("DEC 特殊图形\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b(0lqqk\x1b(B");
		VFLTestExpect([emulator cellAtColumn:0 row:0].character == 0x250C, "l 画左上角");
		VFLTestExpect([emulator cellAtColumn:1 row:0].character == 0x2500, "q 画横线");
		VFLTestExpect([emulator cellAtColumn:3 row:0].character == 0x2510, "k 画右上角");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b(0x\x1b(Bx");
		VFLTestExpect([emulator cellAtColumn:0 row:0].character == 0x2502, "G0 下 x 画竖线");
		VFLTestExpect([emulator cellAtColumn:1 row:0].character == 'x', "ESC(B 回到 ASCII");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b)0q");
		VFLTestExpect([emulator cellAtColumn:0 row:0].character == 'q', "ESC)0 只改 G1，不影响 G0");

		printf("备用屏\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "MAIN\x1b[?1049h");
		VFLTestExpectRow(emulator, 0, "", "1049h 进入清空的备用屏");
		VFLTestFeed(emulator, "ALT\x1b[?1049l");
		VFLTestExpectRow(emulator, 0, "MAIN", "1049l 恢复主屏内容");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "M\x1b[?1047h\x1b[?1047l");
		VFLTestExpectRow(emulator, 0, "M", "1047 往返不破坏主屏");

		printf("模式\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b[?1h");
		VFLTestExpect(emulator.applicationCursorKeys, "CSI ?1h 打开应用光标键");
		VFLTestFeed(emulator, "\x1b[?1l");
		VFLTestExpect(!emulator.applicationCursorKeys, "CSI ?1l 关闭应用光标键");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\x1b[?25l");
		VFLTestExpect(!emulator.cursorVisible, "CSI ?25l 隐藏光标");
		VFLTestFeed(emulator, "\x1b[?25h");
		VFLTestExpect(emulator.cursorVisible, "CSI ?25h 显示光标");

		printf("制表符与重复\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\tX");
		VFLTestExpect(emulator.cursorColumn == 9, "TAB 前进到第 8 列后写 X");
		VFLTestExpect([emulator cellAtColumn:8 row:0].character == 'X', "X 落在第 8 列");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "a\x1b[4b");
		VFLTestExpectRow(emulator, 0, "aaaaa", "REP 重复上一个字符");

		printf("UTF-8\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\xE4\xB8\xAD\xE6\x96\x87");
		VFLTestExpect([emulator cellAtColumn:0 row:0].character == 0x4E2D, "中文“中”");
		VFLTestExpect([emulator cellAtColumn:1 row:0].character == 0x6587, "中文“文”");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\xC3\xA9");
		VFLTestExpect([emulator cellAtColumn:0 row:0].character == 0xE9, "两字节 é");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\xE0\x80\x80");
		VFLTestExpect([emulator cellAtColumn:0 row:0].character == 0xFFFD, "overlong 编码替换为 U+FFFD");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "\xED\xA0\x80");
		VFLTestExpect([emulator cellAtColumn:0 row:0].character == 0xFFFD, "代理区编码替换为 U+FFFD");

		printf("控制字符\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "AB\x08\x08" "C");
		VFLTestExpectRow(emulator, 0, "CB", "BS 回退后覆盖");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "A\r\nB");
		VFLTestExpectRow(emulator, 0, "A", "LF 换行");
		VFLTestExpectRow(emulator, 1, "B", "LF 后第二行");

		printf("真实 Debian installer newt 抓包\n");
		emulator = VFLTestNew();
		VFLTestFeedFile(emulator, "tools/fixtures/debian-newt-tui.bin");
		NSString *languageRow = VFLTestRowText(emulator, 5);
		VFLTestExpect([languageRow rangeOfString:@"Select a language"].location != NSNotFound,
					  "第 6 行画出 Select a language 标题");
		NSString *choiceRow = VFLTestRowText(emulator, 14);
		VFLTestExpect([choiceRow rangeOfString:@"English"].location != NSNotFound,
					  "第 15 行画出 English 选项");
		BOOL hasReverse = NO;
		for (NSInteger column = 0; column < emulator.columns; column++) {
			VFLTerminalCell cell = [emulator cellAtColumn:column row:14];
			if ((cell.attributes & VFLTerminalAttributeReverse) != 0) {
				hasReverse = YES;
				break;
			}
		}
		VFLTestExpect(hasReverse, "选中项带反显属性（SGR 7）");
		VFLTestExpect([emulator cellAtColumn:2 row:5].character == 0x250C,
					  "SO + G1 画出左上角框线");
		VFLTestExpect(emulator.cursorRow == 14 && emulator.cursorColumn == 34,
					  "CSI 15;35H 把光标放在选项右侧");

		printf("真实 Partition disks 抓包\n");
		emulator = VFLTestNew();
		VFLTestFeedFile(emulator, "tools/fixtures/debian-partition-tui.bin");
		BOOL foundTitle = NO, foundMethod = NO, foundGuided = NO, foundManual = NO;
		for (NSInteger row = 0; row < emulator.rows; row++) {
			NSString *line = VFLTestRowText(emulator, row);
			if ([line rangeOfString:@"Partition disks"].location != NSNotFound) foundTitle = YES;
			if ([line rangeOfString:@"Partitioning method:"].location != NSNotFound) foundMethod = YES;
			if ([line rangeOfString:@"Guided - use entire disk"].location != NSNotFound) foundGuided = YES;
			if ([line rangeOfString:@"Manual"].location != NSNotFound) foundManual = YES;
		}
		VFLTestExpect(foundTitle, "分区页标题可见");
		VFLTestExpect(foundMethod, "Partitioning method: 提示可见");
		VFLTestExpect(foundGuided, "Guided 选项可见");
		VFLTestExpect(foundManual, "Manual 选项可见");

		printf("reset\n");
		emulator = VFLTestNew();
		VFLTestFeed(emulator, "TEXT\x1b[?1049hALT");
		[emulator reset];
		VFLTestExpectRow(emulator, 0, "", "reset 清空屏幕");
		VFLTestExpect(emulator.cursorRow == 0 && emulator.cursorColumn == 0, "reset 归位光标");
		VFLTestExpect(!emulator.applicationCursorKeys, "reset 复位模式");

		printf("\n");
		if (VFLTestFailureCount == 0) {
			printf("ALL PASS (%d checks)\n", VFLTestCaseCount);
			return 0;
		}
		printf("FAILED %d/%d\n", VFLTestFailureCount, VFLTestCaseCount);
		return 1;
	}
}
