// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
//
// USB HID 输入：给客户机加键盘/鼠标设备，并把 iPad 键盘按键、画面视图点击
// 转成 VZ 的 HID 事件。参考 nfzerox/VirtualMacOniPad（MIT License）的
// macVirtualKeyCode / sendKey 实现。
//
// 为什么需要：图形安装器（GTK initrd）跑在 tty1 的 framebuffer 上，只吃 HID
// 键盘/鼠标；串口（sendConsoleInput）只对文本安装器有效。

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class VFLMachineSession;

/// HID 输入管理器。一台虚拟机一个，由 App 侧（VFLHostService）创建并持有。
@interface VFLHIDInput : NSObject

/// 这台机器是否支持 HID（运行时有 _keyboards / _pointingDevices）。
@property (nonatomic, readonly) BOOL available;

- (instancetype)initWithMachine:(id)machine NS_DESIGNATED_INITIALIZER;
/// 远程模式：App 以客户端方式连接独立 daemon 时，通过 vfl.sock 转发 HID 事件。
- (instancetype)initWithVMName:(NSString *)vmName NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;

/// 发送一个按键。usage 是 UIKeyboardHIDUsage（USB HID usage）。
- (void)sendKeyUsage:(uint16_t)usage pressed:(BOOL)pressed;

/// 发送一次点击（归一化坐标 0..1），用于图形安装器的按钮选择。
- (void)sendPointerAtX:(double)x y:(double)y;
/// 带按键状态的指针事件（pressed=YES 相当于左键按下）。
- (void)sendPointerAtX:(double)x y:(double)y pressed:(BOOL)pressed;
/// 滚轮/双指滚动（deltaX/deltaY 为像素位移，phase 0=began 4=changed 8=ended）。
- (void)sendScrollDeltaX:(double)dx deltaY:(double)dy phase:(NSUInteger)phase;
/// 带加速值的滚动（raw 作为 scrollingDelta，accel 作为 acceleratedScrollingDelta）。
- (void)sendScrollDeltaX:(double)dx deltaY:(double)dy
			acceleratedX:(double)adx acceleratedY:(double)ady phase:(NSUInteger)phase;

@end

/// 判断这套 VZ 运行时是否支持 USB HID 设备（键盘 + 鼠标）。
BOOL VFLHIDSupported(void);

NS_ASSUME_NONNULL_END
