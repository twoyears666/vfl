// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLTerminalEmulator.h"

#import <stdlib.h>
#import <string.h>

/// d-i 的串口控制台就是 80x25，客户机不会去改这个尺寸。
static const NSInteger VLTerminalColumnCount = 80;
static const NSInteger VLTerminalRowCount = 25;
/// CSI 参数最多收这么多个，超出的丢弃（够 SGR 与真终端用）。
static const NSInteger VLTerminalMaxParameters = 16;
/// 缺省前景/背景：浅灰 on 黑。
static const uint8_t VLTerminalDefaultForeground = 7;
static const uint8_t VLTerminalDefaultBackground = 0;
/// 解码失败时写一个替换字符，避免整行错位。
static const uint32_t VLTerminalReplacementCharacter = 0xFFFD;

/// DEC 特殊图形字符集（ESC ( 0）的 0x5F–0x7E 段。
/// 安装器的对话框边框、进度条全是这一套，不翻译就只剩 lqqqqqqqu 之类的鬼画符。
static uint32_t VLTerminalDecGraphic(uint32_t character) {
	switch (character) {
		case 0x5F: return 0x00A0; // 不断行空格
		case 0x60: return 0x25C6; // ◆
		case 0x61: return 0x2592; // ▒
		case 0x62: return 0x2409; // ␉
		case 0x63: return 0x240C; // ␌
		case 0x64: return 0x240D; // ␍
		case 0x65: return 0x240A; // ␊
		case 0x66: return 0x00B0; // °
		case 0x67: return 0x00B1; // ±
		case 0x68: return 0x2424; // ␤
		case 0x69: return 0x240B; // ␋
		case 0x6A: return 0x2518; // ┘
		case 0x6B: return 0x2510; // ┐
		case 0x6C: return 0x250C; // ┌
		case 0x6D: return 0x2514; // └
		case 0x6E: return 0x253C; // ┼
		case 0x6F: return 0x23BA; // ⎺
		case 0x70: return 0x23BB; // ⎻
		case 0x71: return 0x2500; // ─
		case 0x72: return 0x23BC; // ⎼
		case 0x73: return 0x23BD; // ⎽
		case 0x74: return 0x251C; // ├
		case 0x75: return 0x2524; // ┤
		case 0x76: return 0x2534; // ┴
		case 0x77: return 0x252C; // ┬
		case 0x78: return 0x2502; // │
		case 0x79: return 0x2264; // ≤
		case 0x7A: return 0x2265; // ≥
		case 0x7B: return 0x03C0; // π
		case 0x7C: return 0x2260; // ≠
		case 0x7D: return 0x00A3; // £
		case 0x7E: return 0x00B7; // ·
		default: return character;
	}
}

typedef NS_ENUM(uint8_t, VLTerminalParserState) {
	VLTerminalParserStateGround = 0,
	VLTerminalParserStateEscape,
	VLTerminalParserStateCharset,
	VLTerminalParserStateCSI,
	VLTerminalParserStateOSC,
	VLTerminalParserStateStringIgnore,
};

/// G0/G1 当前字符集；只有活动集是 DEC 特殊图形时才翻译 0x5F–0x7E。
typedef NS_ENUM(uint8_t, VLTerminalCharset) {
	VLTerminalCharsetASCII = 0,
	VLTerminalCharsetDecSpecialGraphics = 1,
};

/// 完整终端状态：用于 1049 进/出备用屏，以及 ESC 7/8 保存/恢复。
typedef struct {
	NSInteger cursorColumn;
	NSInteger cursorRow;
	uint8_t foreground;
	uint8_t background;
	uint8_t attributes;
	NSInteger scrollTop;
	NSInteger scrollBottom;
	BOOL wrapPending;
	VLTerminalCharset g0;
	VLTerminalCharset g1;
	BOOL shiftedOut;
	BOOL insertMode;
} VLTerminalState;

static VLTerminalState VLTerminalMakeState(NSInteger cursorColumn,
										   NSInteger cursorRow,
										   uint8_t foreground,
										   uint8_t background,
										   uint8_t attributes,
										   NSInteger scrollTop,
										   NSInteger scrollBottom,
										   BOOL wrapPending,
										   VLTerminalCharset g0,
										   VLTerminalCharset g1,
										   BOOL shiftedOut,
										   BOOL insertMode) {
	VLTerminalState state;
	state.cursorColumn = cursorColumn;
	state.cursorRow = cursorRow;
	state.foreground = foreground;
	state.background = background;
	state.attributes = attributes;
	state.scrollTop = scrollTop;
	state.scrollBottom = scrollBottom;
	state.wrapPending = wrapPending;
	state.g0 = g0;
	state.g1 = g1;
	state.shiftedOut = shiftedOut;
	state.insertMode = insertMode;
	return state;
}

@implementation VFLTerminalEmulator {
	/// 当前屏：指向 _mainCells 或 _altCells。
	VFLTerminalCell *_cells;
	VFLTerminalCell *_mainCells;
	VFLTerminalCell *_altCells;
	BOOL _alternateScreen;

	NSInteger _cursorColumn;
	NSInteger _cursorRow;
	BOOL _cursorVisible;
	uint64_t _generation;

	uint8_t _foreground;
	uint8_t _background;
	uint8_t _attributes;

	NSInteger _scrollTop;
	NSInteger _scrollBottom;

	/// CSI s / CSI u：只保存/恢复光标位置，不碰 SGR。
	NSInteger _csiSavedCursorColumn;
	NSInteger _csiSavedCursorRow;
	/// ESC 7 / ESC 8：位置 + SGR + 属性 + wrap + 字符集 + 插入模式。
	VLTerminalState _escapeSavedState;

	/// 每块屏幕各自保存的滚动边距（47/1047 只切 buffer 时也要隔离）。
	NSInteger _mainScrollTop;
	NSInteger _mainScrollBottom;
	NSInteger _altScrollTop;
	NSInteger _altScrollBottom;
	/// 1049 的完整状态栈；进备用屏保存，退出恢复。
	VLTerminalState _alternateSavedState;
	BOOL _alternateSavedStateValid;

	VLTerminalParserState _parserState;
	uint8_t _csiPrefix;
	NSInteger _csiParameters[VLTerminalMaxParameters];
	NSInteger _csiParameterCount;
	NSInteger _csiCurrentParameter;

	uint8_t _utf8Pending[4];
	NSUInteger _utf8PendingCount;
	NSUInteger _utf8ExpectedCount;

	/// 写完最后一个字符后先挂起换行，等下一个字符真的来了再折行。
	/// 安装器会把 80 列整行写满，立刻折行会多滚一屏、把对话框冲掉。
	BOOL _wrapPending;
	/// G0/G1 字符集设计符；SO 让 G1 成为活动集，SI 切回 G0。
	VLTerminalCharset _g0;
	VLTerminalCharset _g1;
	BOOL _shiftedOut;
	uint8_t _charsetDesignator; // 暂存 '(' / ')' 等设计符，等下一个字节确定 G0/G1。
	/// 插入模式（CSI 4h）。
	BOOL _insertMode;
	uint32_t _lastCharacter;
}

- (instancetype)init {
	self = [super init];
	if (self) {
		_mainCells = calloc((size_t)(VLTerminalColumnCount * VLTerminalRowCount), sizeof(VFLTerminalCell));
		_altCells = calloc((size_t)(VLTerminalColumnCount * VLTerminalRowCount), sizeof(VFLTerminalCell));
		if (_mainCells == NULL || _altCells == NULL) {
			free(_mainCells);
			free(_altCells);
			return nil;
		}
		_cells = _mainCells;
		[self resetState];
	}
	return self;
}

- (void)dealloc {
	free(_mainCells);
	free(_altCells);
}

- (void)resetState {
	_alternateScreen = NO;
	_cells = _mainCells;
	memset(_mainCells, 0, (size_t)(VLTerminalColumnCount * VLTerminalRowCount) * sizeof(VFLTerminalCell));
	memset(_altCells, 0, (size_t)(VLTerminalColumnCount * VLTerminalRowCount) * sizeof(VFLTerminalCell));

	_cursorColumn = 0;
	_cursorRow = 0;
	_cursorVisible = YES;
	_foreground = VLTerminalDefaultForeground;
	_background = VLTerminalDefaultBackground;
	_attributes = 0;
	_scrollTop = 0;
	_scrollBottom = VLTerminalRowCount - 1;
	_mainScrollTop = 0;
	_mainScrollBottom = VLTerminalRowCount - 1;
	_altScrollTop = 0;
	_altScrollBottom = VLTerminalRowCount - 1;
	_csiSavedCursorColumn = 0;
	_csiSavedCursorRow = 0;
	_escapeSavedState = VLTerminalMakeState(0, 0,
										   VLTerminalDefaultForeground,
										   VLTerminalDefaultBackground,
										   0,
										   0,
										   VLTerminalRowCount - 1,
										   NO,
										   VLTerminalCharsetASCII,
										   VLTerminalCharsetASCII,
										   NO,
										   NO);
	_alternateSavedState = _escapeSavedState;
	_alternateSavedStateValid = NO;
	_parserState = VLTerminalParserStateGround;
	_csiPrefix = 0;
	_csiParameterCount = 0;
	_csiCurrentParameter = -1;
	_utf8PendingCount = 0;
	_utf8ExpectedCount = 0;
	_wrapPending = NO;
	_g0 = VLTerminalCharsetASCII;
	_g1 = VLTerminalCharsetASCII;
	_shiftedOut = NO;
	_charsetDesignator = 0;
	_insertMode = NO;
	_lastCharacter = ' ';
	_generation++;
}

#pragma mark - 只读属性

- (void)reset {
	@synchronized (self) {
		[self resetState];
		_generation++;
	}
}

- (NSInteger)columns {
	return VLTerminalColumnCount;
}

- (NSInteger)rows {
	return VLTerminalRowCount;
}

- (NSInteger)cursorColumn {
	@synchronized (self) {
		return _cursorColumn;
	}
}

- (NSInteger)cursorRow {
	@synchronized (self) {
		return _cursorRow;
	}
}

- (BOOL)cursorVisible {
	@synchronized (self) {
		return _cursorVisible;
	}
}

- (uint64_t)generation {
	@synchronized (self) {
		return _generation;
	}
}

- (VFLTerminalCell)cellAtColumn:(NSInteger)column row:(NSInteger)row {
	if (column < 0 || column >= VLTerminalColumnCount || row < 0 || row >= VLTerminalRowCount) {
		VFLTerminalCell empty;
		memset(&empty, 0, sizeof(empty));
		return empty;
	}
	@synchronized (self) {
		return _cells[row * VLTerminalColumnCount + column];
	}
}

#pragma mark - 输入

- (void)feed:(NSData *)data {
	if (data.length == 0) {
		return;
	}
	const uint8_t *bytes = (const uint8_t *)data.bytes;
	NSUInteger length = data.length;
	@synchronized (self) {
		for (NSUInteger index = 0; index < length; index++) {
			[self consumeByte:bytes[index]];
		}
	}
}

- (void)consumeByte:(uint8_t)byte {
	switch (_parserState) {
		case VLTerminalParserStateGround:
			if (byte == 0x1B) {
				_wrapPending = NO; // ESC 打断待折行。
				_parserState = VLTerminalParserStateEscape;
				return;
			}
			if (byte < 0x20) {
				[self executeControl:byte];
				return;
			}
			if (byte == 0x7F) {
				_wrapPending = NO;
				return;
			}
			[self consumeUTF8Byte:byte];
			return;

		case VLTerminalParserStateEscape:
			[self handleEscape:byte];
			return;

		case VLTerminalParserStateCharset: {
			// ESC ( X 设 G0，ESC ) X 设 G1；'0' 才是 DEC 特殊图形，'B'/'A' 等回到 ASCII。
			VLTerminalCharset charset = (byte == '0')
				? VLTerminalCharsetDecSpecialGraphics
				: VLTerminalCharsetASCII;
			if (_charsetDesignator == '(') {
				_g0 = charset;
			} else if (_charsetDesignator == ')') {
				// G1 单独记录：ESC ) 0 不得影响当前 G0，更不得误开特殊图形。
				_g1 = charset;
			}
			// 其余设计符（*、+、#、% 等）安全忽略。
			_charsetDesignator = 0;
			_parserState = VLTerminalParserStateGround;
			return;
		}

		case VLTerminalParserStateCSI:
			[self handleCSIByte:byte];
			return;

		case VLTerminalParserStateOSC:
			if (byte == 0x07) {
				_parserState = VLTerminalParserStateGround;
			} else if (byte == 0x1B) {
				_parserState = VLTerminalParserStateEscape;
			}
			return;

		case VLTerminalParserStateStringIgnore:
			if (byte == 0x1B) {
				_parserState = VLTerminalParserStateEscape;
			}
			return;
	}
}

#pragma mark - 控制字符

- (void)executeControl:(uint8_t)byte {
	// 控制字符打断未完成的 UTF-8 序列。
	_utf8PendingCount = 0;
	_utf8ExpectedCount = 0;

	switch (byte) {
		case 0x08: // \b
			_wrapPending = NO;
			if (_cursorColumn > 0) {
				_cursorColumn--;
				_generation++;
			}
			return;
		case 0x09: { // \t
			_wrapPending = NO;
			NSInteger next = ((_cursorColumn / 8) + 1) * 8;
			if (next > VLTerminalColumnCount - 1) {
				next = VLTerminalColumnCount - 1;
			}
			if (next != _cursorColumn) {
				_cursorColumn = next;
				_generation++;
			}
			return;
		}
		case 0x0A: // \n
		case 0x0B: // \v
		case 0x0C: // \f
			[self lineFeed]; // lineFeed 内部清 _wrapPending
			return;
		case 0x0D: // \r
			_wrapPending = NO;
			if (_cursorColumn != 0) {
				_cursorColumn = 0;
				_generation++;
			}
			return;
		case 0x07: // \a
			return;
		case 0x0E: // SO：切到 G1
			_wrapPending = NO;
			if (!_shiftedOut) {
				_shiftedOut = YES;
				_generation++;
			}
			return;
		case 0x0F: // SI：切回 G0
			_wrapPending = NO;
			if (_shiftedOut) {
				_shiftedOut = NO;
				_generation++;
			}
			return;
		default:
			// 其他 C0 控制字符同样打断 pending wrap，避免下一次打印先折行。
			_wrapPending = NO;
			return;
	}
}

- (void)handleEscape:(uint8_t)byte {
	_parserState = VLTerminalParserStateGround;

	switch (byte) {
		case '[':
			_csiPrefix = 0;
			_csiParameterCount = 0;
			_csiCurrentParameter = -1;
			_parserState = VLTerminalParserStateCSI;
			return;
		case ']':
			_parserState = VLTerminalParserStateOSC;
			return;
		case 'P': // DCS
		case 'X': // SOS
		case '^': // PM
		case '_': // APC
			_parserState = VLTerminalParserStateStringIgnore;
			return;
		case '(':
		case ')':
		case '*':
		case '+':
		case '-':
		case '.':
		case '/':
		case '#':
		case '%':
		case ' ':
			// 字符集/键盘映射选择：后面跟一个字节，一起处理。
			_charsetDesignator = byte;
			_parserState = VLTerminalParserStateCharset;
			return;
		case '7':
			[self saveCursorAndAttributes];
			return;
		case '8':
			[self restoreCursorAndAttributes];
			return;
		case 'M':
			[self reverseIndex];
			return;
		case 'D':
			[self lineFeed];
			return;
		case 'E':
			_cursorColumn = 0;
			[self lineFeed];
			_generation++;
			return;
		case 'c':
			[self resetState];
			return;
		case '=':
		case '>':
			// 应用/数字键盘模式，忽略。
			return;
		default:
			// 两字节序列的未识别终止符一律安全跳过。
			return;
	}
}

#pragma mark - CSI

- (void)handleCSIByte:(uint8_t)byte {
	if (byte >= '0' && byte <= '9') {
		if (_csiCurrentParameter < 0) {
			_csiCurrentParameter = 0;
		}
		if (_csiCurrentParameter < 100000) {
			_csiCurrentParameter = _csiCurrentParameter * 10 + (NSInteger)(byte - '0');
		}
		return;
	}
	if (byte == ';') {
		[self pushCSIParameter];
		return;
	}
	if (byte == '?' || byte == '>' || byte == '=' || byte == '<' || byte == '!') {
		_csiPrefix = byte;
		return;
	}
	if (byte == 0x1B) {
		_parserState = VLTerminalParserStateEscape;
		return;
	}
	if (byte < 0x20) {
		// CSI 中间夹的控制字符照常执行，序列继续。
		[self executeControl:byte];
		return;
	}
	if (byte >= 0x40 && byte <= 0x7E) {
		[self pushCSIParameter];
		[self dispatchCSI:byte];
		_parserState = VLTerminalParserStateGround;
		_csiPrefix = 0;
		_csiParameterCount = 0;
		_csiCurrentParameter = -1;
		return;
	}
	// 参数与终止符之间的中间字节（空格、'$' 等）直接丢掉。
}

- (void)pushCSIParameter {
	if (_csiParameterCount < VLTerminalMaxParameters) {
		_csiParameters[_csiParameterCount++] = _csiCurrentParameter;
	}
	_csiCurrentParameter = -1;
}

- (NSInteger)parameterAtIndex:(NSInteger)index defaultValue:(NSInteger)fallback {
	if (index < 0 || index >= _csiParameterCount) {
		return fallback;
	}
	NSInteger value = _csiParameters[index];
	return value < 0 ? fallback : value;
}

/// 对“0 等价于 1”的 CSI 参数取有效值；CSI 0m / ED / EL 不走这里，保持原语义。
- (NSInteger)countParameterAtIndex:(NSInteger)index {
	NSInteger value = [self parameterAtIndex:index defaultValue:1];
	return value == 0 ? 1 : value;
}

- (void)dispatchCSI:(uint8_t)final {
	NSInteger count = [self countParameterAtIndex:0];

	switch (final) {
		case 'A':
			[self moveCursorColumnBy:0 rowBy:-count];
			return;
		case 'B':
			[self moveCursorColumnBy:0 rowBy:count];
			return;
		case 'C':
			[self moveCursorColumnBy:count rowBy:0];
			return;
		case 'D':
			[self moveCursorColumnBy:-count rowBy:0];
			return;
		case 'H':
		case 'f': {
			NSInteger row = [self parameterAtIndex:0 defaultValue:1] - 1;
			NSInteger column = [self parameterAtIndex:1 defaultValue:1] - 1;
			[self setCursorColumn:column row:row];
			return;
		}
		case 'G':
			[self setCursorColumn:count - 1 row:_cursorRow];
			return;
		case 'd':
			[self setCursorColumn:_cursorColumn row:count - 1];
			return;
		case 'J':
			[self eraseDisplay:[self parameterAtIndex:0 defaultValue:0]];
			return;
		case 'K':
			[self eraseLine:[self parameterAtIndex:0 defaultValue:0]];
			return;
		case 'm':
			[self applySGR];
			return;
		case 'h':
		case 'l':
			[self applyModes:final == 'h'];
			return;
		case 'r': {
			// DECSTBM 只设置滚动边距，不移动光标。
			NSInteger top = [self parameterAtIndex:0 defaultValue:1] - 1;
			NSInteger bottom = [self parameterAtIndex:1 defaultValue:VLTerminalRowCount] - 1;
			if (top < 0) {
				top = 0;
			}
			if (bottom >= VLTerminalRowCount) {
				bottom = VLTerminalRowCount - 1;
			}
			if (top < bottom) {
				_scrollTop = top;
				_scrollBottom = bottom;
			} else {
				_scrollTop = 0;
				_scrollBottom = VLTerminalRowCount - 1;
			}
			[self saveScrollMarginsForCurrentScreen];
			_wrapPending = NO;
			_generation++;
			return;
		}
		case 'S':
			[self scrollUp:count];
			return;
		case 'T':
			[self scrollDown:count];
			return;
		case '@':
			[self insertCharacters:count];
			return;
		case 'P':
			[self deleteCharacters:count];
			return;
		case 'X':
			[self eraseCharacters:count];
			return;
		case 'L':
			[self insertLines:count];
			return;
		case 'M':
			[self deleteLines:count];
			return;
		case 'Z':
			[self setCursorColumn:_cursorColumn - count * 8 row:_cursorRow];
			return;
		case 'b':
			// 重复上一个字符：安装器画横线时用得到。
			for (NSInteger index = 0; index < count; index++) {
				[self writeCharacter:_lastCharacter];
			}
			return;
		case 's':
			[self saveCursorPositionOnly];
			return;
		case 'u':
			[self restoreCursorPositionOnly];
			return;
		default:
			// 'q' 'n' 'c' 't' 'p' 等一律安全忽略。
			return;
	}
}

#pragma mark - 光标与移动

- (void)setCursorColumn:(NSInteger)column row:(NSInteger)row {
	if (column < 0) {
		column = 0;
	}
	if (column > VLTerminalColumnCount - 1) {
		column = VLTerminalColumnCount - 1;
	}
	if (row < 0) {
		row = 0;
	}
	if (row > VLTerminalRowCount - 1) {
		row = VLTerminalRowCount - 1;
	}
	_wrapPending = NO;
	if (column == _cursorColumn && row == _cursorRow) {
		return;
	}
	_cursorColumn = column;
	_cursorRow = row;
	_generation++;
}

- (void)moveCursorColumnBy:(NSInteger)columnDelta rowBy:(NSInteger)rowDelta {
	[self setCursorColumn:_cursorColumn + columnDelta row:_cursorRow + rowDelta];
}

/// CSI s：只存位置。
- (void)saveCursorPositionOnly {
	_csiSavedCursorColumn = _cursorColumn;
	_csiSavedCursorRow = _cursorRow;
}

/// CSI u：只恢复位置，不碰 SGR/属性。
- (void)restoreCursorPositionOnly {
	[self setCursorColumn:_csiSavedCursorColumn row:_csiSavedCursorRow];
}

/// ESC 7：位置 + SGR + 属性 + wrap + 字符集 + 插入模式。
- (void)saveCursorAndAttributes {
	_escapeSavedState = VLTerminalMakeState(_cursorColumn,
										   _cursorRow,
										   _foreground,
										   _background,
										   _attributes,
										   _scrollTop,
										   _scrollBottom,
										   _wrapPending,
										   _g0,
										   _g1,
										   _shiftedOut,
										   _insertMode);
}

/// ESC 8：恢复 ESC 7 保存的完整状态。
- (void)restoreCursorAndAttributes {
	_foreground = _escapeSavedState.foreground;
	_background = _escapeSavedState.background;
	_attributes = _escapeSavedState.attributes;
	_g0 = _escapeSavedState.g0;
	_g1 = _escapeSavedState.g1;
	_shiftedOut = _escapeSavedState.shiftedOut;
	_insertMode = _escapeSavedState.insertMode;
	_scrollTop = _escapeSavedState.scrollTop;
	_scrollBottom = _escapeSavedState.scrollBottom;
	[self saveScrollMarginsForCurrentScreen];
	_wrapPending = _escapeSavedState.wrapPending;
	[self setCursorColumn:_escapeSavedState.cursorColumn row:_escapeSavedState.cursorRow];
	_wrapPending = _escapeSavedState.wrapPending;
	_generation++;
}

#pragma mark - 写字符

- (void)writeCharacter:(uint32_t)character {
	// 上一行写满 80 列时挂起的折行，到这里才真正生效。
	if (_wrapPending) {
		_wrapPending = NO;
		_cursorColumn = 0;
		[self lineFeed];
	}
	VLTerminalCharset active = _shiftedOut ? _g1 : _g0;
	uint32_t mapped = (active == VLTerminalCharsetDecSpecialGraphics
					   && character >= 0x5F && character <= 0x7E)
		? VLTerminalDecGraphic(character)
		: character;
	if (_insertMode) {
		[self insertCharacters:1];
	}
	VFLTerminalCell *cell = &_cells[_cursorRow * VLTerminalColumnCount + _cursorColumn];
	cell->character = mapped;
	cell->foreground = _foreground;
	cell->background = _background;
	cell->attributes = _attributes;
	_lastCharacter = mapped;

	if (_cursorColumn < VLTerminalColumnCount - 1) {
		_cursorColumn++;
	} else {
		// 末列先不折行，等下一个字符；否则安装器画满一行就会多滚动一次。
		_wrapPending = YES;
	}
	_generation++;
}

/// 下移一行；在滚动区底部时整体上滚。
- (void)lineFeed {
	_wrapPending = NO;
	if (_cursorRow == _scrollBottom) {
		[self scrollUp:1];
		return;
	}
	if (_cursorRow < VLTerminalRowCount - 1) {
		_cursorRow++;
		_generation++;
	}
}

/// ESC M：在滚动区顶部时整体下滚一行。
- (void)reverseIndex {
	_wrapPending = NO;
	if (_cursorRow == _scrollTop) {
		[self scrollDown:1];
		return;
	}
	if (_cursorRow > 0) {
		_cursorRow--;
		_generation++;
	}
}

#pragma mark - 滚屏与擦除

/// 写入空白 cell 时的有效前景/背景/属性：反显下交换颜色并清掉 Reverse 位，
/// 保证 SGR 7 下清行仍是高亮底色，而不是变成黑底。
- (void)blankForeground:(uint8_t *)foreground
			 background:(uint8_t *)background
			 attributes:(uint8_t *)attributes {
	uint8_t fg = _foreground;
	uint8_t bg = _background;
	if ((_attributes & VFLTerminalAttributeReverse) != 0) {
		// 反显下空白格的有效底色是前景色：交换后清掉 Reverse，
		// 避免 UI 再反显一次把清行画成黑底。
		uint8_t swap = fg;
		fg = bg;
		bg = swap;
	}
	*foreground = fg;
	*background = bg;
	*attributes = 0; // 空白格不携带任何属性（粗体/反显都不保留）。
}

- (void)setBlankCell:(VFLTerminalCell *)cell {
	cell->character = 0;
	[self blankForeground:&cell->foreground background:&cell->background attributes:&cell->attributes];
}

- (void)fillRow:(NSInteger)row {
	if (row < 0 || row >= VLTerminalRowCount) {
		return;
	}
	VFLTerminalCell *line = &_cells[row * VLTerminalColumnCount];
	for (NSInteger column = 0; column < VLTerminalColumnCount; column++) {
		[self setBlankCell:&line[column]];
	}
}

- (void)scrollUp:(NSInteger)count {
	NSInteger height = _scrollBottom - _scrollTop + 1;
	if (height <= 0 || count <= 0) {
		return;
	}
	if (count > height) {
		count = height;
	}
	NSInteger kept = height - count;
	if (kept > 0) {
		memmove(&_cells[_scrollTop * VLTerminalColumnCount],
				&_cells[(_scrollTop + count) * VLTerminalColumnCount],
				(size_t)(kept * VLTerminalColumnCount) * sizeof(VFLTerminalCell));
	}
	for (NSInteger row = _scrollBottom - count + 1; row <= _scrollBottom; row++) {
		[self fillRow:row];
	}
	_generation++;
}

- (void)scrollDown:(NSInteger)count {
	NSInteger height = _scrollBottom - _scrollTop + 1;
	if (height <= 0 || count <= 0) {
		return;
	}
	if (count > height) {
		count = height;
	}
	NSInteger kept = height - count;
	if (kept > 0) {
		memmove(&_cells[(_scrollTop + count) * VLTerminalColumnCount],
				&_cells[_scrollTop * VLTerminalColumnCount],
				(size_t)(kept * VLTerminalColumnCount) * sizeof(VFLTerminalCell));
	}
	for (NSInteger row = _scrollTop; row < _scrollTop + count; row++) {
		[self fillRow:row];
	}
	_generation++;
}

- (void)eraseDisplay:(NSInteger)mode {
	if (mode == 2) {
		for (NSInteger row = 0; row < VLTerminalRowCount; row++) {
			[self fillRow:row];
		}
		_generation++;
		return;
	}
	if (mode == 0) {
		for (NSInteger column = _cursorColumn; column < VLTerminalColumnCount; column++) {
			[self setBlankCell:&_cells[_cursorRow * VLTerminalColumnCount + column]];
		}
		for (NSInteger row = _cursorRow + 1; row < VLTerminalRowCount; row++) {
			[self fillRow:row];
		}
		_generation++;
		return;
	}
	if (mode == 1) {
		for (NSInteger row = 0; row < _cursorRow; row++) {
			[self fillRow:row];
		}
		for (NSInteger column = 0; column <= _cursorColumn && column < VLTerminalColumnCount; column++) {
			[self setBlankCell:&_cells[_cursorRow * VLTerminalColumnCount + column]];
		}
		_generation++;
	}
}

- (void)eraseLine:(NSInteger)mode {
	NSInteger start = 0;
	NSInteger end = VLTerminalColumnCount - 1;
	if (mode == 0) {
		start = _cursorColumn;
	} else if (mode == 1) {
		end = _cursorColumn;
	} else if (mode != 2) {
		return;
	}
	for (NSInteger column = start; column <= end; column++) {
		[self setBlankCell:&_cells[_cursorRow * VLTerminalColumnCount + column]];
	}
	_generation++;
}

/// 把某一行 [start, end) 的格子清成当前有效底色。
- (void)blankCellsInRow:(NSInteger)row from:(NSInteger)start to:(NSInteger)end {
	if (row < 0 || row >= VLTerminalRowCount) {
		return;
	}
	if (start < 0) {
		start = 0;
	}
	if (end > VLTerminalColumnCount) {
		end = VLTerminalColumnCount;
	}
	for (NSInteger column = start; column < end; column++) {
		[self setBlankCell:&_cells[row * VLTerminalColumnCount + column]];
	}
}

/// CSI X：从光标起擦掉 count 个字符，其余格子不动。
- (void)eraseCharacters:(NSInteger)count {
	if (count <= 0) {
		return;
	}
	[self blankCellsInRow:_cursorRow from:_cursorColumn to:_cursorColumn + count];
	_generation++;
}

/// CSI P：删掉光标起 count 个字符，右侧整体左移。
- (void)deleteCharacters:(NSInteger)count {
	NSInteger room = VLTerminalColumnCount - _cursorColumn;
	if (count <= 0 || room <= 0) {
		return;
	}
	if (count > room) {
		count = room;
	}
	VFLTerminalCell *line = &_cells[_cursorRow * VLTerminalColumnCount];
	memmove(&line[_cursorColumn], &line[_cursorColumn + count],
			(size_t)(room - count) * sizeof(VFLTerminalCell));
	[self blankCellsInRow:_cursorRow from:VLTerminalColumnCount - count to:VLTerminalColumnCount];
	_generation++;
}

/// CSI @：在光标处插入 count 个空格，右侧整体右移。插入模式也走这里。
- (void)insertCharacters:(NSInteger)count {
	NSInteger room = VLTerminalColumnCount - _cursorColumn;
	if (count <= 0 || room <= 0) {
		return;
	}
	if (count > room) {
		count = room;
	}
	VFLTerminalCell *line = &_cells[_cursorRow * VLTerminalColumnCount];
	memmove(&line[_cursorColumn + count], &line[_cursorColumn],
			(size_t)(room - count) * sizeof(VFLTerminalCell));
	[self blankCellsInRow:_cursorRow from:_cursorColumn to:_cursorColumn + count];
	_generation++;
}

/// CSI L：在滚动区内插入 count 行。
- (void)insertLines:(NSInteger)count {
	if (_cursorRow < _scrollTop || _cursorRow > _scrollBottom) {
		return;
	}
	NSInteger height = _scrollBottom - _cursorRow + 1;
	if (count > height) {
		count = height;
	}
	if (count <= 0) {
		return;
	}
	memmove(&_cells[(_cursorRow + count) * VLTerminalColumnCount],
			&_cells[_cursorRow * VLTerminalColumnCount],
			(size_t)((height - count) * VLTerminalColumnCount) * sizeof(VFLTerminalCell));
	for (NSInteger row = _cursorRow; row < _cursorRow + count; row++) {
		[self fillRow:row];
	}
	_generation++;
}

/// CSI M：在滚动区内删掉 count 行。
- (void)deleteLines:(NSInteger)count {
	if (_cursorRow < _scrollTop || _cursorRow > _scrollBottom) {
		return;
	}
	NSInteger height = _scrollBottom - _cursorRow + 1;
	if (count > height) {
		count = height;
	}
	if (count <= 0) {
		return;
	}
	memmove(&_cells[_cursorRow * VLTerminalColumnCount],
			&_cells[(_cursorRow + count) * VLTerminalColumnCount],
			(size_t)((height - count) * VLTerminalColumnCount) * sizeof(VFLTerminalCell));
	for (NSInteger row = _scrollBottom - count + 1; row <= _scrollBottom; row++) {
		[self fillRow:row];
	}
	_generation++;
}

#pragma mark - SGR 与模式

- (void)applySGR {
	NSInteger count = _csiParameterCount;
	if (count == 0) {
		count = 1;
	}
	for (NSInteger index = 0; index < count; index++) {
		NSInteger code = index < _csiParameterCount ? _csiParameters[index] : -1;
		if (code < 0) {
			code = 0;
		}
		if (code == 0) {
			_foreground = VLTerminalDefaultForeground;
			_background = VLTerminalDefaultBackground;
			_attributes = 0;
		} else if (code == 1) {
			_attributes |= VFLTerminalAttributeBold;
		} else if (code == 7) {
			_attributes |= VFLTerminalAttributeReverse;
		} else if (code == 22) {
			_attributes &= (uint8_t)~VFLTerminalAttributeBold;
		} else if (code == 27) {
			_attributes &= (uint8_t)~VFLTerminalAttributeReverse;
		} else if (code >= 30 && code <= 37) {
			_foreground = (uint8_t)(code - 30);
		} else if (code == 39) {
			_foreground = VLTerminalDefaultForeground;
		} else if (code >= 40 && code <= 47) {
			_background = (uint8_t)(code - 40);
		} else if (code == 49) {
			_background = VLTerminalDefaultBackground;
		} else if (code >= 90 && code <= 97) {
			_foreground = (uint8_t)(code - 90 + 8);
		} else if (code >= 100 && code <= 107) {
			_background = (uint8_t)(code - 100 + 8);
		}
	}
	_generation++;
}

- (void)applyModes:(BOOL)enable {
	if (_csiPrefix != '?') {
		// 非私有模式只认插入模式（CSI 4h/4l），安装器重绘整行时会用到。
		for (NSInteger index = 0; index < _csiParameterCount; index++) {
			if (_csiParameters[index] == 4) {
				_insertMode = enable;
				_wrapPending = NO;
			}
		}
		return;
	}
	for (NSInteger index = 0; index < _csiParameterCount; index++) {
		NSInteger mode = _csiParameters[index];
		if (mode == 25) {
			if (_cursorVisible != enable) {
				_cursorVisible = enable;
				_generation++;
			}
		} else if (mode == 1049) {
			if (enable) {
				[self enterAlternateScreen1049];
			} else {
				[self leaveAlternateScreen1049];
			}
		} else if (mode == 47 || mode == 1047) {
			if (enable) {
				[self enterAlternateScreenBufferOnly];
			} else {
				[self leaveAlternateScreenBufferOnly];
			}
		}
	}
	_wrapPending = NO; // 所有私有模式切换都是非打印动作。
}

- (void)saveScrollMarginsForCurrentScreen {
	if (_alternateScreen) {
		_altScrollTop = _scrollTop;
		_altScrollBottom = _scrollBottom;
	} else {
		_mainScrollTop = _scrollTop;
		_mainScrollBottom = _scrollBottom;
	}
}

- (void)loadScrollMarginsForCurrentScreen {
	if (_alternateScreen) {
		_scrollTop = _altScrollTop;
		_scrollBottom = _altScrollBottom;
	} else {
		_scrollTop = _mainScrollTop;
		_scrollBottom = _mainScrollBottom;
	}
}

- (void)enterAlternateScreen1049 {
	if (_alternateScreen) {
		return;
	}
	// 完整保存主屏状态（含 SGR/属性/wrap/字符集/插入模式与边距）。
	_alternateSavedState = VLTerminalMakeState(_cursorColumn,
											   _cursorRow,
											   _foreground,
											   _background,
											   _attributes,
											   _scrollTop,
											   _scrollBottom,
											   _wrapPending,
											   _g0,
											   _g1,
											   _shiftedOut,
											   _insertMode);
	_alternateSavedStateValid = YES;
	[self saveScrollMarginsForCurrentScreen];
	_alternateScreen = YES;
	_cells = _altCells;
	memset(_altCells, 0, (size_t)(VLTerminalColumnCount * VLTerminalRowCount) * sizeof(VFLTerminalCell));
	// 1049 语义：切换后光标 (0,0)、重置滚动边距、清 wrap。
	_cursorColumn = 0;
	_cursorRow = 0;
	_scrollTop = 0;
	_scrollBottom = VLTerminalRowCount - 1;
	_altScrollTop = 0;
	_altScrollBottom = VLTerminalRowCount - 1;
	_wrapPending = NO;
	_generation++;
}

- (void)leaveAlternateScreen1049 {
	if (!_alternateScreen) {
		return;
	}
	[self saveScrollMarginsForCurrentScreen];
	_alternateScreen = NO;
	_cells = _mainCells;
	if (_alternateSavedStateValid) {
		_foreground = _alternateSavedState.foreground;
		_background = _alternateSavedState.background;
		_attributes = _alternateSavedState.attributes;
		_scrollTop = _alternateSavedState.scrollTop;
		_scrollBottom = _alternateSavedState.scrollBottom;
		_g0 = _alternateSavedState.g0;
		_g1 = _alternateSavedState.g1;
		_shiftedOut = _alternateSavedState.shiftedOut;
		_insertMode = _alternateSavedState.insertMode;
		_wrapPending = _alternateSavedState.wrapPending;
		[self setCursorColumn:_alternateSavedState.cursorColumn row:_alternateSavedState.cursorRow];
		_wrapPending = _alternateSavedState.wrapPending;
		_mainScrollTop = _scrollTop;
		_mainScrollBottom = _scrollBottom;
		_alternateSavedStateValid = NO;
	} else {
		[self loadScrollMarginsForCurrentScreen];
		_wrapPending = NO;
	}
	_generation++;
}

/// 47/1047：只切 buffer，不恢复光标；但每块屏的滚动边距互相隔离。
- (void)enterAlternateScreenBufferOnly {
	if (_alternateScreen) {
		return;
	}
	[self saveScrollMarginsForCurrentScreen];
	_alternateScreen = YES;
	_cells = _altCells;
	[self loadScrollMarginsForCurrentScreen];
	_wrapPending = NO;
	_generation++;
}

- (void)leaveAlternateScreenBufferOnly {
	if (!_alternateScreen) {
		return;
	}
	[self saveScrollMarginsForCurrentScreen];
	_alternateScreen = NO;
	_cells = _mainCells;
	[self loadScrollMarginsForCurrentScreen];
	_wrapPending = NO;
	_generation++;
}

#pragma mark - UTF-8

- (void)consumeUTF8Byte:(uint8_t)byte {
	if (byte < 0x80) {
		if (_utf8PendingCount > 0) {
			_utf8PendingCount = 0;
			_utf8ExpectedCount = 0;
			[self writeCharacter:VLTerminalReplacementCharacter];
		}
		[self writeCharacter:byte];
		return;
	}

	if (_utf8PendingCount == 0) {
		NSUInteger expected = 0;
		if (byte >= 0xC2 && byte <= 0xDF) {
			expected = 1;
		} else if (byte >= 0xE0 && byte <= 0xEF) {
			expected = 2;
		} else if (byte >= 0xF0 && byte <= 0xF4) {
			expected = 3;
		} else {
			// 孤立续字节或非法起始字节，丢掉。
			return;
		}
		_utf8Pending[0] = byte;
		_utf8PendingCount = 1;
		_utf8ExpectedCount = expected;
		return;
	}

	if ((byte & 0xC0) != 0x80) {
		_utf8PendingCount = 0;
		_utf8ExpectedCount = 0;
		[self writeCharacter:VLTerminalReplacementCharacter];
		[self consumeUTF8Byte:byte];
		return;
	}

	// RFC3629：限制第二字节，挡掉 overlong / surrogate / > U+10FFFF。
	NSUInteger secondIndex = 1;
	if (_utf8PendingCount == secondIndex) {
		uint8_t lead = _utf8Pending[0];
		BOOL validSecond = YES;
		if (lead == 0xE0) {
			validSecond = (byte >= 0xA0 && byte <= 0xBF);
		} else if (lead == 0xED) {
			validSecond = (byte >= 0x80 && byte <= 0x9F);
		} else if (lead == 0xF0) {
			validSecond = (byte >= 0x90 && byte <= 0xBF);
		} else if (lead == 0xF4) {
			validSecond = (byte >= 0x80 && byte <= 0x8F);
		}
		if (!validSecond) {
			_utf8PendingCount = 0;
			_utf8ExpectedCount = 0;
			[self writeCharacter:VLTerminalReplacementCharacter];
			[self consumeUTF8Byte:byte];
			return;
		}
	}

	_utf8Pending[_utf8PendingCount++] = byte;
	if (_utf8PendingCount < _utf8ExpectedCount + 1) {
		return;
	}

	uint32_t codepoint = 0;
	switch (_utf8ExpectedCount) {
		case 1:
			codepoint = (uint32_t)(_utf8Pending[0] & 0x1F);
			break;
		case 2:
			codepoint = (uint32_t)(_utf8Pending[0] & 0x0F);
			break;
		default:
			codepoint = (uint32_t)(_utf8Pending[0] & 0x07);
			break;
	}
	for (NSUInteger index = 1; index < _utf8PendingCount; index++) {
		codepoint = (codepoint << 6) | (uint32_t)(_utf8Pending[index] & 0x3F);
	}
	_utf8PendingCount = 0;
	_utf8ExpectedCount = 0;
	[self writeCharacter:codepoint];
}

@end
