// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <UIKit/UIKit.h>

/// 客户机键盘输入。两条路同时走：
/// 1. 外接硬件键盘：本视图做第一响应者，用 UIKit 的按键事件（UIKey）直接收键；
/// 2. 屏幕底部一排单键（Esc/Tab/方向/回车/退格），没有外接键盘时也能操作安装器。
/// 所有输入都通过 sendHandler 交给串口（文本安装器）；
/// 同时通过 hidHandler 交给客户机 HID 键盘（图形安装器），由控制台页面转发。
@interface VFLKeyInputView : UIView

@property (nonatomic, copy) void (^sendHandler)(NSData *data);

/// HID 按键回调。usage 是 USB HID usage，pressed=YES 按下 / NO 抬起。
@property (nonatomic, copy) void (^hidHandler)(uint16_t usage, BOOL pressed);

/// 抢回第一响应者。切回本页、点完按钮之后都要调一次。
- (void)focus;

/// 唤起系统软键盘（控制条上的键盘按钮用）。
- (void)showSoftKeyboard;

/// 收起系统软键盘。
- (void)hideSoftKeyboard;

/// 软键盘当前是否弹出。
@property (nonatomic, readonly, getter=isSoftKeyboardVisible) BOOL softKeyboardVisible;

/// 应用光标键模式（DECCKM）：YES 时方向键发 SS3（ESC O A/B/C/D），否则发 CSI。
/// 由控制台输出里的 CSI ?1h / ESC = 与 CSI ?1l / ESC > 驱动。
@property (nonatomic, assign) BOOL applicationCursorKeys;

@end
