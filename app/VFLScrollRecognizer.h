// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
//
// 触控板滚动识别器：照抄 nfzerox/VirtualMacOniPad（MIT）的做法——
// 子类化 UIPanGestureRecognizer，覆写 iPadOS 私有方法
// _scrollingChangedWithEvent:，从 UIScrollEvent 读原始/加速 delta，
// 转成 VZ 的 _VZScrollWheelEvent 发给客户机。
//
// 普通 UIPanGestureRecognizer 收不到触控板双指滚动（实测 pan# 日志为 0），
// 只有这个私有滚动事件路径能拿到触控板滚动。

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@class VFLHIDInput;

@interface VFLScrollRecognizer : UIPanGestureRecognizer
/// 收到滚动事件时转发给这个 HID 输入（weak）。
@property (nonatomic, weak, nullable) VFLHIDInput *hidInput;
@end

NS_ASSUME_NONNULL_END
