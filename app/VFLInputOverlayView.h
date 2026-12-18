// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
//
// 独立透明输入层，铺满控制台页面最上层，专门接收触控板 hover / 触屏 / 键盘，
// 转成客户机 HID 事件。照抄 nfzerox/VirtualMacOniPad 的 VZInputView 架构：
// 输入不该依赖 framebuffer 容器视图的响应链——那层只是画画面，
// 可能被 hidden/约束/响应链问题挡住触摸（实测 touchBegan 一次都没触发）。
//
// 坐标系：坐标从本 view 的 bounds 归一化到 0..1，再由调用方按 aspectRatio
// 黑边换算后发给客户机。

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@class VFLHIDInput;
@class VFLDisplayView;

@interface VFLInputOverlayView : UIView <UIPointerInteractionDelegate>

/// 目标 HID 输入（键盘+鼠标），nil 时只接收不转发。
@property (nonatomic, strong, nullable) VFLHIDInput *hidInput;
/// 用于按输入源切换 guest 光标显隐（触屏显示/键盘隐藏）。
@property (nonatomic, weak, nullable) VFLDisplayView *displayView;

/// 显示比例锁 "W:H"，空=自动铺满。用于把触屏坐标按 letterbox 换算。
@property (nonatomic, copy, nullable) NSString *aspectRatio;

/// 是否接受输入（画面视图 active 时为 YES；串口模式下设 NO 让位给终端）。
@property (nonatomic, assign) BOOL inputEnabled;

/// 是否画 VFL 自己的光标（guest 不画指针时打开）。默认 YES。
@property (nonatomic, assign) BOOL showsOwnCursor;

@end

NS_ASSUME_NONNULL_END
