// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/// 客户机画面：把 Virtualization 的 framebuffer 层挂到普通 UIView 上，
/// 并把触摸转成 VZ 的多点触控事件。framework 缺失时 available 为 NO。
@class VFLHIDInput;

@interface VFLDisplayView : UIView

- (instancetype)initWithMachine:(id)machine NS_DESIGNATED_INITIALIZER;
- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;
- (instancetype)initWithCoder:(NSCoder *)coder NS_UNAVAILABLE;

@property (nonatomic, readonly) BOOL available;
@property (nonatomic, readonly) NSUInteger displayCount;
/// 0 起的显示设备序号；切换时重建 framebuffer 视图。
@property (nonatomic, assign) NSUInteger displayIndex;
/// 可选：设了之后触屏点击会转成客户机鼠标指针事件（图形安装器需要）。
@property (nonatomic, strong, nullable) VFLHIDInput *hidInput;

/// 显示比例锁。nil（默认）= 自动，画面铺满容器；非 nil 时按该宽高比居中显示
/// （letterbox/pillarbox），格式如 "4:3" / "16:9" / "16:10"。guest 改分辨率时
/// 保持此比例不变。解析失败则退回自动。
@property (nonatomic, copy, nullable) NSString *aspectRatio;
/// guest 显示像素尺寸（光标位置换算用）；由 HostService 从 VM definition 传入。
@property (nonatomic, assign) CGSize guestSize;

/// 触屏操作时隐藏 guest 光标（触屏不需要鼠标指针），触控板时恢复。
void VFLCursorSetHiddenForTouch(BOOL hidden);
/// 最近一次 guest 光标归一化位置（0..1），供触控板点击使用。
CGPoint VFLCursorCurrentNormalized(void);
/// guest 显示像素尺寸（letterbox 比例用）。
CGSize VFLGuestDisplaySize(void);
/// VZ framebuffer 报告的刷新率（fps），0 表示未知。
NSUInteger VFLGuestFrameRate(void);

/// 把当前画面渲染成 UIImage（关机前最后一帧快照用）。
- (nullable UIImage *)snapshotImage;

- (void)cancelAllTouches;

@end

NS_ASSUME_NONNULL_END
