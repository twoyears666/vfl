// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

/// 终端的一个字符单元。character 为 0 表示空白。
typedef struct {
	uint32_t character;
	uint8_t foreground;
	uint8_t background;
	uint8_t attributes;
} VFLTerminalCell;

/// ANSI 属性位
static const uint8_t VFLTerminalAttributeBold = 1 << 0;
static const uint8_t VFLTerminalAttributeReverse = 1 << 1;

/// VT100/xterm 子集终端仿真器，给串口上的 newt/d-i 文本界面用。
/// 解析器按 ECMA-48 状态机实现：Ground / Escape / CSI / OSC / DCS 各态独立，
/// 延迟换行、滚动区、备用屏、DEC 特殊图形、SGR 都按规范处理。
@interface VFLTerminalEmulator : NSObject

/// 默认 80x25：d-i 在串口上就按这个尺寸排版。
- (instancetype)init;

/// 指定尺寸；串口控制台一般用默认值。
- (instancetype)initWithColumns:(NSInteger)columns rows:(NSInteger)rows;

@property (nonatomic, readonly) NSInteger columns;
@property (nonatomic, readonly) NSInteger rows;
@property (nonatomic, readonly) NSInteger cursorColumn;
@property (nonatomic, readonly) NSInteger cursorRow;
@property (nonatomic, readonly) BOOL cursorVisible;

/// 应用光标键模式（DECCKM，CSI ?1h / ?1l）。
/// 置位时方向键要发 SS3（ESC O A），否则发 CSI（ESC [ A）。
@property (nonatomic, readonly) BOOL applicationCursorKeys;

/// 每次内容变化就 +1，UI 侧靠它判断要不要重画。
@property (nonatomic, readonly) uint64_t generation;

/// 喂原始字节（UTF-8 与控制序列都在里面）。
- (void)feed:(NSData *)data;

/// 清屏并复位解析状态：虚拟机重新启动时用，别让上一次的旧界面留在屏幕上。
- (void)reset;

/// 取一个单元，越界返回全 0。
- (VFLTerminalCell)cellAtColumn:(NSInteger)column row:(NSInteger)row;

@end
