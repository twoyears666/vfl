// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/// X11 DPI 设置：slider 直观调数值，中间模拟登录界面按 DPI 实时缩放预览。
/// 完成后选虚拟机，通过串口把 Xft.dpi 配置写进该 guest（一次性，永久生效，可再改）。
/// 只生效于 X11 会话（Wayland 不支持 Xft.dpi）。
@interface VFLDpiSetupViewController : UIViewController

@end

NS_ASSUME_NONNULL_END
