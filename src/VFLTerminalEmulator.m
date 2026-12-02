// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLTerminalEmulator.h"

#import <stdlib.h>
#import <string.h>

static const NSInteger VFLDefaultColumnCount = 80;
static const NSInteger VFLDefaultRowCount = 25;
static const NSInteger VFLMaximumParameterCount = 16;
static const NSInteger VFLTabWidth = 8;
/// 缺省前景/背景：浅灰 on 黑，和 d-i 的默认配色一致。
static const uint8_t VFLDefaultForeground = 7;
static const uint8_t VFLDefaultBackground = 0;
static const uint32_t VFLReplacementCharacter = 0xFFFD;

/// DEC 特殊图形字符集（ESC ( 0）的 0x5F–0x7E 段。
/// 安装器的对话框边框、进度条全是这一套，不翻译就只剩 lqqqqqqqu 之类的鬼画符。
static uint32_t VFLDecGraphic(uint32_t character) {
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

/// ECMA-48 规定的解析状态。每个态只认自己的字节，避免半截序列污染后续内容。
typedef NS_ENUM(uint8_t, VFLParserState) {
	VFLParserStateGround = 0,
	VFLParserStateEscape,
	VFLParserStateEscapeIntermediate,
	VFLParserStateCSIEntry,
	VFLParserStateCSIParameter,
	VFLParserStateCSIIntermediate,
	VFLParserStateCSIIgnore,
	VFLParserStateOSC,
	VFLParserStateStringIgnore,
};

/// DECSC 保存的完整状态。备用屏和主屏各存一份，互不覆盖。
typedef struct {
	NSInteger column;
	NSInteger row;
	uint8_t foreground;
	uint8_t background;
	uint8_t attributes;
	BOOL originMode;
	BOOL wrapPending;
	BOOL insertMode;
	BOOL shiftOut;
	uint8_t g0;
	uint8_t g1;
	NSInteger scrollTop;
	NSInteger scrollBottom;
} VFLSavedState;

@implementation VFLTerminalEmulator {
	NSInteger _columns;
	NSInteger _rows;

	VFLTerminalCell *_mainCells;
	VFLTerminalCell *_altCells;
	/// 当前正在显示的缓冲区，指向 _mainCells 或 _altCells。
	VFLTerminalCell *_cells;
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
	/// 每个屏各自记住自己的滚动区，切屏时不会互相污染。
	NSInteger _mainScrollTop;
	NSInteger _mainScrollBottom;
	NSInteger _altScrollTop;
	NSInteger _altScrollBottom;

	BOOL _originMode;
	BOOL _autoWrap;
	BOOL _insertMode;
	BOOL _applicationCursorKeys;
	/// 写完最后一列后挂起的换行：下一个可打印字符才真正折行。
	/// CR/BS/光标移动等非打印动作必须清掉它，否则安装器整行重绘会多滚一行。
	BOOL _wrapPending;

	uint8_t _g0;
	uint8_t _g1;
	BOOL _shiftOut;

	BOOL *_tabStops;

	VFLSavedState _mainSaved;
	VFLSavedState _altSaved;
	/// CSI s / CSI u 只保存光标位置，与 ESC 7 / ESC 8 分开，避免互相覆盖。
	NSInteger _ansiSavedColumn;
	NSInteger _ansiSavedRow;
	BOOL _hasAnsiSavedPosition;

	VFLParserState _parserState;
	uint8_t _csiPrivate;
	NSInteger _parameters[VFLMaximumParameterCount];
	NSInteger _parameterCount;
	NSInteger _currentParameter;

	uint8_t _utf8Pending[4];
	NSUInteger _utf8PendingCount;
	NSUInteger _utf8ExpectedCount;

	uint32_t _lastCharacter;
}

#pragma mark - 生命周期

- (instancetype)init {
	return [self initWithColumns:VFLDefaultColumnCount rows:VFLDefaultRowCount];
}

- (instancetype)initWithColumns:(NSInteger)columns rows:(NSInteger)rows {
	self = [super init];
	if (self == nil) {
		return nil;
	}
	_columns = MAX((NSInteger)2, columns);
	_rows = MAX((NSInteger)2, rows);
	size_t cellCount = (size_t)(_columns * _rows);
	_mainCells = calloc(cellCount, sizeof(VFLTerminalCell));
	_altCells = calloc(cellCount, sizeof(VFLTerminalCell));
	_tabStops = calloc((size_t)_columns, sizeof(BOOL));
	if (_mainCells == NULL || _altCells == NULL || _tabStops == NULL) {
		free(_mainCells);
		free(_altCells);
		free(_tabStops);
		return nil;
	}
	[self resetState];
	return self;
}

- (void)dealloc {
	free(_mainCells);
	free(_altCells);
	free(_tabStops);
}

- (void)resetState {
	_alternateScreen = NO;
	_cells = _mainCells;
	memset(_mainCells, 0, (size_t)(_columns * _rows) * sizeof(VFLTerminalCell));
	memset(_altCells, 0, (size_t)(_columns * _rows) * sizeof(VFLTerminalCell));
	for (NSInteger column = 0; column < _columns; column++) {
		_tabStops[column] = (column % VFLTabWidth) == 0;
	}

	_cursorColumn = 0;
	_cursorRow = 0;
	_cursorVisible = YES;
	_foreground = VFLDefaultForeground;
	_background = VFLDefaultBackground;
	_attributes = 0;

	_scrollTop = 0;
	_scrollBottom = _rows - 1;
	_mainScrollTop = 0;
	_mainScrollBottom = _rows - 1;
	_altScrollTop = 0;
	_altScrollBottom = _rows - 1;

	_originMode = NO;
	_autoWrap = YES;
	_insertMode = NO;
	_applicationCursorKeys = NO;
	_wrapPending = NO;

	_g0 = 'B';
	_g1 = 'B';
	_shiftOut = NO;

	memset(&_mainSaved, 0, sizeof(_mainSaved));
	memset(&_altSaved, 0, sizeof(_altSaved));
	_mainSaved.foreground = VFLDefaultForeground;
	_altSaved.foreground = VFLDefaultForeground;
	_mainSaved.g0 = 'B';
	_mainSaved.g1 = 'B';
	_altSaved.g0 = 'B';
	_altSaved.g1 = 'B';
	_mainSaved.scrollBottom = _rows - 1;
	_altSaved.scrollBottom = _rows - 1;
	_ansiSavedColumn = 0;
	_ansiSavedRow = 0;
	_hasAnsiSavedPosition = NO;

	_parserState = VFLParserStateGround;
	_csiPrivate = 0;
	_parameterCount = 0;
	_currentParameter = -1;
	_utf8PendingCount = 0;
	_utf8ExpectedCount = 0;
	_lastCharacter = ' ';
	_generation++;
}

- (void)reset {
	@synchronized (self) {
		[self resetState];
	}
}

#pragma mark - 只读属性

- (NSInteger)columns {
	return _columns;
}

- (NSInteger)rows {
	return _rows;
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

- (BOOL)applicationCursorKeys {
	@synchronized (self) {
		return _applicationCursorKeys;
	}
}

- (uint64_t)generation {
	@synchronized (self) {
		return _generation;
	}
}

- (VFLTerminalCell)cellAtColumn:(NSInteger)column row:(NSInteger)row {
	VFLTerminalCell empty;
	memset(&empty, 0, sizeof(empty));
	if (column < 0 || column >= _columns || row < 0 || row >= _rows) {
		return empty;
	}
	@synchronized (self) {
		return _cells[row * _columns + column];
	}
}

#pragma mark - 输入

- (void)feed:(NSData *)data {
	if (data.length == 0) {
		return;
	}
	const uint8_t *bytes = (const uint8_t *)data.bytes;
	@synchronized (self) {
		for (NSUInteger index = 0; index < data.length; index++) {
			[self consumeByte:bytes[index]];
		}
	}
}

- (void)consumeByte:(uint8_t)byte {
	switch (_parserState) {
		case VFLParserStateGround:
			if (byte == 0x1B) {
				_utf8PendingCount = 0;
				_utf8ExpectedCount = 0;
				_parserState = VFLParserStateEscape;
				return;
			}
			if (byte < 0x20) {
				[self executeControl:byte];
				return;
			}
			if (byte == 0x7F) {
				return;
			}
			// 半截 UTF-8 序列里 0x80–0x9F 是续字节，不是 C1 控制符。
			if (_utf8PendingCount > 0) {
				[self consumeUTF8Byte:byte];
				return;
			}
			if (byte >= 0x80 && byte <= 0x9F) {
				[self handleC1Control:byte];
				return;
			}
			[self consumeUTF8Byte:byte];
			return;

		case VFLParserStateEscape:
			[self handleEscapeFinal:byte];
			return;

		case VFLParserStateEscapeIntermediate:
			// ESC ( X / ESC ) X 之类：中间字节后紧跟一个终止字节。
			[self applyCharsetDesignator:byte];
			_parserState = VFLParserStateGround;
			return;

		case VFLParserStateCSIEntry:
		case VFLParserStateCSIParameter:
		case VFLParserStateCSIIntermediate:
			[self handleCSIByte:byte];
			return;

		case VFLParserStateCSIIgnore:
			if (byte >= 0x40 && byte <= 0x7E) {
				_parserState = VFLParserStateGround;
			}
			return;

		case VFLParserStateOSC:
			if (byte == 0x07 || byte == 0x9C) {
				_parserState = VFLParserStateGround;
			} else if (byte == 0x1B) {
				_parserState = VFLParserStateEscape;
			}
			return;

		case VFLParserStateStringIgnore:
			if (byte == 0x9C) {
				_parserState = VFLParserStateGround;
			} else if (byte == 0x1B) {
				_parserState = VFLParserStateEscape;
			}
			return;
	}
}

/// 8-bit C1 控制符：只支持最常用的几个，其余安全忽略。
- (void)handleC1Control:(uint8_t)byte {
	switch (byte) {
		case 0x9B:
			[self beginCSI];
			return;
		case 0x9D:
			_parserState = VFLParserStateOSC;
			return;
		case 0x90: // DCS
		case 0x98: // SOS
		case 0x9E: // PM
		case 0x9F: // APC
			_parserState = VFLParserStateStringIgnore;
			return;
		default:
			return;
	}
}

#pragma mark - 控制字符

- (void)executeControl:(uint8_t)byte {
	_utf8PendingCount = 0;
	_utf8ExpectedCount = 0;

	switch (byte) {
		case 0x08: // BS
			_wrapPending = NO;
			if (_cursorColumn > 0) {
				_cursorColumn--;
				_generation++;
			}
			return;
		case 0x09: { // HT
			_wrapPending = NO;
			NSInteger next = [self nextTabStopAfter:_cursorColumn];
			if (next != _cursorColumn) {
				_cursorColumn = next;
				_generation++;
			}
			return;
		}
		case 0x0A: // LF
		case 0x0B: // VT
		case 0x0C: // FF
			[self lineFeed];
			return;
		case 0x0D: // CR
			// 关键：CR 必须清掉挂起折行，否则"写满一行 + CR 覆盖重绘"会多滚一屏。
			_wrapPending = NO;
			if (_cursorColumn != 0) {
				_cursorColumn = 0;
				_generation++;
			}
			return;
		case 0x0E: // SO
			_shiftOut = YES;
			return;
		case 0x0F: // SI
			_shiftOut = NO;
			return;
		default:
			return;
	}
}

- (NSInteger)nextTabStopAfter:(NSInteger)column {
	for (NSInteger candidate = column + 1; candidate < _columns; candidate++) {
		if (_tabStops[candidate]) {
			return candidate;
		}
	}
	return _columns - 1;
}

- (NSInteger)previousTabStopBefore:(NSInteger)column {
	for (NSInteger candidate = column - 1; candidate >= 0; candidate--) {
		if (_tabStops[candidate]) {
			return candidate;
		}
	}
	return 0;
}

#pragma mark - 转义序列

- (void)beginCSI {
	_parserState = VFLParserStateCSIEntry;
	_csiPrivate = 0;
	_parameterCount = 0;
	_currentParameter = -1;
}

- (void)handleEscapeFinal:(uint8_t)byte {
	_parserState = VFLParserStateGround;

	switch (byte) {
		case '[':
			[self beginCSI];
			return;
		case ']':
			_parserState = VFLParserStateOSC;
			return;
		case 'P': // DCS
		case 'X': // SOS
		case '^': // PM
		case '_': // APC
			_parserState = VFLParserStateStringIgnore;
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
			_csiPrivate = byte; // 借用这个字段暂存字符集设计符
			_parserState = VFLParserStateEscapeIntermediate;
			return;
		case '7':
			[self saveCursorFull];
			return;
		case '8':
			[self restoreCursorFull];
			return;
		case 'M':
			[self reverseIndex];
			return;
		case 'D':
			[self lineFeed];
			return;
		case 'E':
			_wrapPending = NO;
			_cursorColumn = 0;
			[self lineFeed];
			_generation++;
			return;
		case 'c':
			[self resetState];
			return;
		case '=':
			_applicationCursorKeys = YES;
			return;
		case '>':
			_applicationCursorKeys = NO;
			return;
		default:
			return;
	}
}

/// ESC ( X：X 为 '0' 时把 G0 切到 DEC 特殊图形；ESC ) X 则只影响 G1。
- (void)applyCharsetDesignator:(uint8_t)byte {
	uint8_t designator = _csiPrivate;
	_csiPrivate = 0;
	if (designator == '(') {
		_g0 = byte;
	} else if (designator == ')') {
		_g1 = byte;
	}
}

#pragma mark - CSI

- (void)handleCSIByte:(uint8_t)byte {
	if (byte >= '0' && byte <= '9') {
		if (_currentParameter < 0) {
			_currentParameter = 0;
		}
		if (_currentParameter < 100000) {
			_currentParameter = _currentParameter * 10 + (NSInteger)(byte - '0');
		}
		if (_parserState == VFLParserStateCSIEntry) {
			_parserState = VFLParserStateCSIParameter;
		}
		return;
	}
	if (byte == ';' || byte == ':') {
		[self pushParameter];
		if (_parserState == VFLParserStateCSIEntry) {
			_parserState = VFLParserStateCSIParameter;
		}
		return;
	}
	if (byte == '?' || byte == '>' || byte == '=' || byte == '<' || byte == '!') {
		_csiPrivate = byte;
		return;
	}
	if (byte >= 0x20 && byte <= 0x2F) {
		// 中间字节（空格、'$' 等）：记下来不影响参数，继续收。
		_parserState = VFLParserStateCSIIntermediate;
		return;
	}
	if (byte == 0x1B) {
		_parserState = VFLParserStateEscape;
		return;
	}
	if (byte < 0x20) {
		[self executeControl:byte];
		return;
	}
	if (byte >= 0x40 && byte <= 0x7E) {
		[self pushParameter];
		[self dispatchCSI:byte];
		_parserState = VFLParserStateGround;
		_csiPrivate = 0;
		_parameterCount = 0;
		_currentParameter = -1;
		return;
	}
}

- (void)pushParameter {
	if (_parameterCount < VFLMaximumParameterCount) {
		_parameters[_parameterCount++] = _currentParameter;
	}
	_currentParameter = -1;
}

- (NSInteger)parameterAtIndex:(NSInteger)index defaultValue:(NSInteger)fallback {
	if (index < 0 || index >= _parameterCount) {
		return fallback;
	}
	NSInteger value = _parameters[index];
	return value < 0 ? fallback : value;
}

/// 移动/编辑类命令：显式写 0 与省略参数等价，都当 1。
- (NSInteger)countParameterAtIndex:(NSInteger)index {
	NSInteger value = [self parameterAtIndex:index defaultValue:1];
	return value <= 0 ? 1 : value;
}

- (void)dispatchCSI:(uint8_t)final {
	switch (final) {
		case '@': // ICH
			[self insertCharacters:[self countParameterAtIndex:0]];
			return;
		case 'A': { // CUU
			NSInteger count = [self countParameterAtIndex:0];
			NSInteger limit = (_cursorRow >= _scrollTop) ? _scrollTop : 0;
			[self setCursorColumn:_cursorColumn row:MAX(limit, _cursorRow - count)];
			return;
		}
		case 'B': // CUD
		case 'e': { // VPR
			NSInteger count = [self countParameterAtIndex:0];
			NSInteger limit = (_cursorRow <= _scrollBottom) ? _scrollBottom : _rows - 1;
			[self setCursorColumn:_cursorColumn row:MIN(limit, _cursorRow + count)];
			return;
		}
		case 'C': // CUF
		case 'a': { // HPR
			NSInteger count = [self countParameterAtIndex:0];
			[self setCursorColumn:MIN(_columns - 1, _cursorColumn + count) row:_cursorRow];
			return;
		}
		case 'D': { // CUB
			NSInteger count = [self countParameterAtIndex:0];
			[self setCursorColumn:MAX((NSInteger)0, _cursorColumn - count) row:_cursorRow];
			return;
		}
		case 'E': { // CNL
			NSInteger count = [self countParameterAtIndex:0];
			NSInteger limit = (_cursorRow <= _scrollBottom) ? _scrollBottom : _rows - 1;
			[self setCursorColumn:0 row:MIN(limit, _cursorRow + count)];
			return;
		}
		case 'F': { // CPL
			NSInteger count = [self countParameterAtIndex:0];
			NSInteger limit = (_cursorRow >= _scrollTop) ? _scrollTop : 0;
			[self setCursorColumn:0 row:MAX(limit, _cursorRow - count)];
			return;
		}
		case 'G': // CHA
		case '`': // HPA
			[self setCursorColumn:[self countParameterAtIndex:0] - 1 row:_cursorRow];
			return;
		case 'H': // CUP
		case 'f': { // HVP
			NSInteger row = [self countParameterAtIndex:0] - 1;
			NSInteger column = [self countParameterAtIndex:1] - 1;
			if (_originMode) {
				row += _scrollTop;
				row = MIN(row, _scrollBottom);
			}
			[self setCursorColumn:column row:row];
			return;
		}
		case 'I': { // CHT
			NSInteger count = [self countParameterAtIndex:0];
			NSInteger column = _cursorColumn;
			for (NSInteger index = 0; index < count; index++) {
				column = [self nextTabStopAfter:column];
			}
			[self setCursorColumn:column row:_cursorRow];
			return;
		}
		case 'Z': { // CBT
			NSInteger count = [self countParameterAtIndex:0];
			NSInteger column = _cursorColumn;
			for (NSInteger index = 0; index < count; index++) {
				column = [self previousTabStopBefore:column];
			}
			[self setCursorColumn:column row:_cursorRow];
			return;
		}
		case 'J':
			[self eraseDisplay:[self parameterAtIndex:0 defaultValue:0]];
			return;
		case 'K':
			[self eraseLine:[self parameterAtIndex:0 defaultValue:0]];
			return;
		case 'L': // IL
			[self insertLines:[self countParameterAtIndex:0]];
			return;
		case 'M': // DL
			[self deleteLines:[self countParameterAtIndex:0]];
			return;
		case 'P': // DCH
			[self deleteCharacters:[self countParameterAtIndex:0]];
			return;
		case 'S': // SU
			[self scrollUp:[self countParameterAtIndex:0]];
			return;
		case 'T': // SD
			[self scrollDown:[self countParameterAtIndex:0]];
			return;
		case 'X': // ECH
			[self eraseCharacters:[self countParameterAtIndex:0]];
			return;
		case 'b': // REP
			if (_lastCharacter != 0) {
				NSInteger count = [self countParameterAtIndex:0];
				uint32_t character = _lastCharacter;
				for (NSInteger index = 0; index < count; index++) {
					[self writeCharacter:character];
				}
			}
			return;
		case 'c': // DA：没有回写通道，安全忽略
		case 'n': // DSR
			return;
		case 'd': { // VPA
			NSInteger row = [self countParameterAtIndex:0] - 1;
			if (_originMode) {
				row += _scrollTop;
				row = MIN(row, _scrollBottom);
			}
			[self setCursorColumn:_cursorColumn row:row];
			return;
		}
		case 'g': { // TBC
			NSInteger mode = [self parameterAtIndex:0 defaultValue:0];
			if (mode == 0) {
				_tabStops[_cursorColumn] = NO;
			} else if (mode == 3) {
				for (NSInteger column = 0; column < _columns; column++) {
					_tabStops[column] = NO;
				}
			}
			return;
		}
		case 'h':
			[self applyModes:YES];
			return;
		case 'l':
			[self applyModes:NO];
			return;
		case 'm':
			[self applySGR];
			return;
		case 'r': { // DECSTBM
			NSInteger top = [self countParameterAtIndex:0] - 1;
			NSInteger bottom = [self countParameterAtIndex:1] - 1;
			if ([self parameterAtIndex:1 defaultValue:0] == 0) {
				bottom = _rows - 1;
			}
			if (top < 0) {
				top = 0;
			}
			if (bottom >= _rows) {
				bottom = _rows - 1;
			}
			if (top < bottom) {
				_scrollTop = top;
				_scrollBottom = bottom;
			} else {
				_scrollTop = 0;
				_scrollBottom = _rows - 1;
			}
			[self stashScrollRegion];
			// xterm 行为：设置滚动区后光标归位。
			[self setCursorColumn:0 row:_originMode ? _scrollTop : 0];
			_generation++;
			return;
		}
		case 's': // SCOSC：只存位置
			_ansiSavedColumn = _cursorColumn;
			_ansiSavedRow = _cursorRow;
			_hasAnsiSavedPosition = YES;
			return;
		case 'u': // SCORC：只恢复位置
			if (_hasAnsiSavedPosition) {
				[self setCursorColumn:_ansiSavedColumn row:_ansiSavedRow];
			}
			return;
		case 't': // 窗口操作：忽略
			return;
		default:
			return;
	}
}

#pragma mark - 模式

- (void)applyModes:(BOOL)enable {
	if (_csiPrivate == '?') {
		for (NSInteger index = 0; index < _parameterCount; index++) {
			NSInteger mode = [self parameterAtIndex:index defaultValue:0];
			switch (mode) {
				case 1:
					_applicationCursorKeys = enable;
					break;
				case 6:
					_originMode = enable;
					[self setCursorColumn:0 row:enable ? _scrollTop : 0];
					break;
				case 7:
					_autoWrap = enable;
					if (!enable) {
						_wrapPending = NO;
					}
					break;
				case 25:
					_cursorVisible = enable;
					_generation++;
					break;
				case 47:
					[self switchAlternateScreen:enable clear:NO];
					break;
				case 1047:
					[self switchAlternateScreen:enable clear:YES];
					break;
				case 1048:
					if (enable) {
						[self saveCursorFull];
					} else {
						[self restoreCursorFull];
					}
					break;
				case 1049:
					if (enable) {
						[self saveCursorFull];
						[self switchAlternateScreen:YES clear:YES];
					} else {
						[self switchAlternateScreen:NO clear:NO];
						[self restoreCursorFull];
					}
					break;
				default:
					break;
			}
		}
		return;
	}

	for (NSInteger index = 0; index < _parameterCount; index++) {
		NSInteger mode = [self parameterAtIndex:index defaultValue:0];
		if (mode == 4) {
			_insertMode = enable;
		}
		// 20 (LNM) 等其它模式安全忽略。
	}
}

#pragma mark - SGR

- (void)applySGR {
	if (_parameterCount == 0) {
		[self resetAttributes];
		return;
	}
	for (NSInteger index = 0; index < _parameterCount; index++) {
		NSInteger code = [self parameterAtIndex:index defaultValue:0];
		switch (code) {
			case 0:
				[self resetAttributes];
				break;
			case 1:
				_attributes |= VFLTerminalAttributeBold;
				break;
			case 4:
				// 下划线没有单独的渲染位，按普通文字处理。
				break;
			case 7:
				_attributes |= VFLTerminalAttributeReverse;
				break;
			case 22:
				_attributes &= (uint8_t)~VFLTerminalAttributeBold;
				break;
			case 24:
				break;
			case 27:
				_attributes &= (uint8_t)~VFLTerminalAttributeReverse;
				break;
			case 39:
				_foreground = VFLDefaultForeground;
				break;
			case 49:
				_background = VFLDefaultBackground;
				break;
			case 38:
			case 48: {
				// 扩展颜色：吃掉它的参数，避免把 5;196 当成独立 SGR 码。
				if (index + 1 < _parameterCount) {
					NSInteger kind = [self parameterAtIndex:index + 1 defaultValue:0];
					NSInteger consumed = (kind == 5) ? 2 : (kind == 2 ? 4 : 0);
					index += consumed;
				}
				break;
			}
			default:
				if (code >= 30 && code <= 37) {
					_foreground = (uint8_t)(code - 30);
				} else if (code >= 40 && code <= 47) {
					_background = (uint8_t)(code - 40);
				} else if (code >= 90 && code <= 97) {
					_foreground = (uint8_t)(code - 90 + 8);
				} else if (code >= 100 && code <= 107) {
					_background = (uint8_t)(code - 100 + 8);
				}
				break;
		}
	}
}

- (void)resetAttributes {
	_foreground = VFLDefaultForeground;
	_background = VFLDefaultBackground;
	_attributes = 0;
}

#pragma mark - 光标

- (void)setCursorColumn:(NSInteger)column row:(NSInteger)row {
	_wrapPending = NO;
	if (column < 0) {
		column = 0;
	}
	if (column > _columns - 1) {
		column = _columns - 1;
	}
	if (row < 0) {
		row = 0;
	}
	if (row > _rows - 1) {
		row = _rows - 1;
	}
	if (column == _cursorColumn && row == _cursorRow) {
		return;
	}
	_cursorColumn = column;
	_cursorRow = row;
	_generation++;
}

- (VFLSavedState *)savedStateForCurrentScreen {
	return _alternateScreen ? &_altSaved : &_mainSaved;
}

- (void)saveCursorFull {
	VFLSavedState *state = [self savedStateForCurrentScreen];
	state->column = _cursorColumn;
	state->row = _cursorRow;
	state->foreground = _foreground;
	state->background = _background;
	state->attributes = _attributes;
	state->originMode = _originMode;
	state->wrapPending = _wrapPending;
	state->insertMode = _insertMode;
	state->shiftOut = _shiftOut;
	state->g0 = _g0;
	state->g1 = _g1;
	state->scrollTop = _scrollTop;
	state->scrollBottom = _scrollBottom;
}

- (void)restoreCursorFull {
	VFLSavedState *state = [self savedStateForCurrentScreen];
	_foreground = state->foreground;
	_background = state->background;
	_attributes = state->attributes;
	_originMode = state->originMode;
	_insertMode = state->insertMode;
	_shiftOut = state->shiftOut;
	if (state->g0 != 0) {
		_g0 = state->g0;
	}
	if (state->g1 != 0) {
		_g1 = state->g1;
	}
	if (state->scrollBottom > state->scrollTop) {
		_scrollTop = state->scrollTop;
		_scrollBottom = state->scrollBottom;
		[self stashScrollRegion];
	}
	[self setCursorColumn:state->column row:state->row];
	_wrapPending = state->wrapPending;
}

- (void)stashScrollRegion {
	if (_alternateScreen) {
		_altScrollTop = _scrollTop;
		_altScrollBottom = _scrollBottom;
	} else {
		_mainScrollTop = _scrollTop;
		_mainScrollBottom = _scrollBottom;
	}
}

- (void)loadScrollRegion {
	if (_alternateScreen) {
		_scrollTop = _altScrollTop;
		_scrollBottom = _altScrollBottom;
	} else {
		_scrollTop = _mainScrollTop;
		_scrollBottom = _mainScrollBottom;
	}
}

- (void)switchAlternateScreen:(BOOL)alternate clear:(BOOL)clear {
	if (alternate == _alternateScreen) {
		if (alternate && clear) {
			memset(_altCells, 0, (size_t)(_columns * _rows) * sizeof(VFLTerminalCell));
			_generation++;
		}
		return;
	}
	[self stashScrollRegion];
	_alternateScreen = alternate;
	_cells = alternate ? _altCells : _mainCells;
	_wrapPending = NO;
	if (alternate && clear) {
		memset(_altCells, 0, (size_t)(_columns * _rows) * sizeof(VFLTerminalCell));
	}
	[self loadScrollRegion];
	_cursorColumn = 0;
	_cursorRow = 0;
	_generation++;
}

#pragma mark - 写字符

- (uint8_t)activeCharset {
	return _shiftOut ? _g1 : _g0;
}

- (void)writeCharacter:(uint32_t)character {
	if (_wrapPending) {
		_wrapPending = NO;
		_cursorColumn = 0;
		[self lineFeed];
	}
	uint32_t mapped = character;
	if ([self activeCharset] == '0' && character >= 0x5F && character <= 0x7E) {
		mapped = VFLDecGraphic(character);
	}
	if (_insertMode) {
		[self insertCharacters:1];
	}
	VFLTerminalCell *cell = &_cells[_cursorRow * _columns + _cursorColumn];
	cell->character = mapped;
	cell->foreground = _foreground;
	cell->background = _background;
	cell->attributes = _attributes;
	_lastCharacter = mapped;

	if (_cursorColumn < _columns - 1) {
		_cursorColumn++;
	} else if (_autoWrap) {
		// 末列先不折行，等下一个字符；否则安装器画满一行就会多滚动一次。
		_wrapPending = YES;
	}
	_generation++;
}

- (void)lineFeed {
	_wrapPending = NO;
	if (_cursorRow == _scrollBottom) {
		[self scrollUp:1];
		return;
	}
	if (_cursorRow < _rows - 1) {
		_cursorRow++;
		_generation++;
	}
}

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

#pragma mark - 空白单元与滚动

- (VFLTerminalCell)blankCell {
	VFLTerminalCell cell;
	memset(&cell, 0, sizeof(cell));
	cell.foreground = _foreground;
	cell.background = _background;
	return cell;
}

- (void)fillRow:(NSInteger)row {
	if (row < 0 || row >= _rows) {
		return;
	}
	VFLTerminalCell blank = [self blankCell];
	VFLTerminalCell *line = &_cells[row * _columns];
	for (NSInteger column = 0; column < _columns; column++) {
		line[column] = blank;
	}
}

- (void)blankRangeInRow:(NSInteger)row from:(NSInteger)start to:(NSInteger)end {
	if (row < 0 || row >= _rows) {
		return;
	}
	if (start < 0) {
		start = 0;
	}
	if (end > _columns - 1) {
		end = _columns - 1;
	}
	VFLTerminalCell blank = [self blankCell];
	VFLTerminalCell *line = &_cells[row * _columns];
	for (NSInteger column = start; column <= end; column++) {
		line[column] = blank;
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
		memmove(&_cells[_scrollTop * _columns],
				&_cells[(_scrollTop + count) * _columns],
				(size_t)(kept * _columns) * sizeof(VFLTerminalCell));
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
		memmove(&_cells[(_scrollTop + count) * _columns],
				&_cells[_scrollTop * _columns],
				(size_t)(kept * _columns) * sizeof(VFLTerminalCell));
	}
	for (NSInteger row = _scrollTop; row < _scrollTop + count; row++) {
		[self fillRow:row];
	}
	_generation++;
}

#pragma mark - 擦除

- (void)eraseDisplay:(NSInteger)mode {
	_wrapPending = NO;
	switch (mode) {
		case 0:
			[self blankRangeInRow:_cursorRow from:_cursorColumn to:_columns - 1];
			for (NSInteger row = _cursorRow + 1; row < _rows; row++) {
				[self fillRow:row];
			}
			break;
		case 1:
			for (NSInteger row = 0; row < _cursorRow; row++) {
				[self fillRow:row];
			}
			[self blankRangeInRow:_cursorRow from:0 to:_cursorColumn];
			break;
		case 2:
		case 3:
			for (NSInteger row = 0; row < _rows; row++) {
				[self fillRow:row];
			}
			break;
		default:
			return;
	}
	_generation++;
}

- (void)eraseLine:(NSInteger)mode {
	_wrapPending = NO;
	switch (mode) {
		case 0:
			[self blankRangeInRow:_cursorRow from:_cursorColumn to:_columns - 1];
			break;
		case 1:
			[self blankRangeInRow:_cursorRow from:0 to:_cursorColumn];
			break;
		case 2:
			[self blankRangeInRow:_cursorRow from:0 to:_columns - 1];
			break;
		default:
			return;
	}
	_generation++;
}

- (void)eraseCharacters:(NSInteger)count {
	_wrapPending = NO;
	NSInteger end = MIN(_columns - 1, _cursorColumn + count - 1);
	[self blankRangeInRow:_cursorRow from:_cursorColumn to:end];
	_generation++;
}

- (void)insertCharacters:(NSInteger)count {
	_wrapPending = NO;
	if (count <= 0 || _cursorColumn >= _columns) {
		return;
	}
	NSInteger span = _columns - _cursorColumn;
	if (count > span) {
		count = span;
	}
	VFLTerminalCell *line = &_cells[_cursorRow * _columns];
	memmove(&line[_cursorColumn + count], &line[_cursorColumn],
			(size_t)(span - count) * sizeof(VFLTerminalCell));
	VFLTerminalCell blank = [self blankCell];
	for (NSInteger index = 0; index < count; index++) {
		line[_cursorColumn + index] = blank;
	}
	_generation++;
}

- (void)deleteCharacters:(NSInteger)count {
	_wrapPending = NO;
	if (count <= 0 || _cursorColumn >= _columns) {
		return;
	}
	NSInteger span = _columns - _cursorColumn;
	if (count > span) {
		count = span;
	}
	VFLTerminalCell *line = &_cells[_cursorRow * _columns];
	memmove(&line[_cursorColumn], &line[_cursorColumn + count],
			(size_t)(span - count) * sizeof(VFLTerminalCell));
	VFLTerminalCell blank = [self blankCell];
	for (NSInteger index = span - count; index < span; index++) {
		line[_cursorColumn + index] = blank;
	}
	_generation++;
}

- (void)insertLines:(NSInteger)count {
	_wrapPending = NO;
	if (_cursorRow < _scrollTop || _cursorRow > _scrollBottom || count <= 0) {
		return;
	}
	NSInteger height = _scrollBottom - _cursorRow + 1;
	if (count > height) {
		count = height;
	}
	NSInteger kept = height - count;
	if (kept > 0) {
		memmove(&_cells[(_cursorRow + count) * _columns],
				&_cells[_cursorRow * _columns],
				(size_t)(kept * _columns) * sizeof(VFLTerminalCell));
	}
	for (NSInteger row = _cursorRow; row < _cursorRow + count; row++) {
		[self fillRow:row];
	}
	_cursorColumn = 0;
	_generation++;
}

- (void)deleteLines:(NSInteger)count {
	_wrapPending = NO;
	if (_cursorRow < _scrollTop || _cursorRow > _scrollBottom || count <= 0) {
		return;
	}
	NSInteger height = _scrollBottom - _cursorRow + 1;
	if (count > height) {
		count = height;
	}
	NSInteger kept = height - count;
	if (kept > 0) {
		memmove(&_cells[_cursorRow * _columns],
				&_cells[(_cursorRow + count) * _columns],
				(size_t)(kept * _columns) * sizeof(VFLTerminalCell));
	}
	for (NSInteger row = _scrollBottom - count + 1; row <= _scrollBottom; row++) {
		[self fillRow:row];
	}
	_cursorColumn = 0;
	_generation++;
}

#pragma mark - UTF-8

- (void)consumeUTF8Byte:(uint8_t)byte {
	if (_utf8PendingCount == 0) {
		if (byte < 0x80) {
			[self writeCharacter:byte];
			return;
		}
		if (byte >= 0xC2 && byte <= 0xDF) {
			_utf8ExpectedCount = 2;
		} else if (byte >= 0xE0 && byte <= 0xEF) {
			_utf8ExpectedCount = 3;
		} else if (byte >= 0xF0 && byte <= 0xF4) {
			_utf8ExpectedCount = 4;
		} else {
			// 0x80–0xC1、0xF5–0xFF 都不是合法的 UTF-8 首字节。
			[self writeCharacter:VFLReplacementCharacter];
			return;
		}
		_utf8Pending[0] = byte;
		_utf8PendingCount = 1;
		return;
	}

	if ((byte & 0xC0) != 0x80) {
		// 续字节位置来了别的东西：吐一个替换符，再把这个字节按新序列重新处理。
		_utf8PendingCount = 0;
		_utf8ExpectedCount = 0;
		[self writeCharacter:VFLReplacementCharacter];
		[self consumeByte:byte];
		return;
	}

	_utf8Pending[_utf8PendingCount++] = byte;
	if (_utf8PendingCount < _utf8ExpectedCount) {
		return;
	}

	uint32_t character = 0;
	NSUInteger length = _utf8ExpectedCount;
	if (length == 2) {
		character = ((uint32_t)(_utf8Pending[0] & 0x1F) << 6) | (_utf8Pending[1] & 0x3F);
	} else if (length == 3) {
		character = ((uint32_t)(_utf8Pending[0] & 0x0F) << 12)
			| ((uint32_t)(_utf8Pending[1] & 0x3F) << 6) | (_utf8Pending[2] & 0x3F);
	} else {
		character = ((uint32_t)(_utf8Pending[0] & 0x07) << 18)
			| ((uint32_t)(_utf8Pending[1] & 0x3F) << 12)
			| ((uint32_t)(_utf8Pending[2] & 0x3F) << 6) | (_utf8Pending[3] & 0x3F);
	}
	uint8_t second = _utf8Pending[1];
	BOOL valid = YES;
	// RFC 3629：拒绝 overlong、代理区与超出 U+10FFFF 的编码。
	if (length == 2) {
		valid = character >= 0x80;
	} else if (length == 3) {
		valid = (character >= 0x800) && !(character >= 0xD800 && character <= 0xDFFF)
			&& (_utf8Pending[0] != 0xE0 || second >= 0xA0)
			&& (_utf8Pending[0] != 0xED || second <= 0x9F);
	} else {
		valid = (character >= 0x10000) && (character <= 0x10FFFF)
			&& (_utf8Pending[0] != 0xF0 || second >= 0x90)
			&& (_utf8Pending[0] != 0xF4 || second <= 0x8F);
	}
	_utf8PendingCount = 0;
	_utf8ExpectedCount = 0;
	[self writeCharacter:valid ? character : VFLReplacementCharacter];
}

@end
