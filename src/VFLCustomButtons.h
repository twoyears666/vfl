// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 自定义虚拟按钮：用户可添加任意按键到控制台按键条。
/// 持久化在 NSUserDefaults（键 VFLUserButtons），每项 @{@"title": NSString, @"usage": NSNumber}。
@interface VFLCustomButtons : NSObject

/// 当前自定义按钮列表（title + HID usage）。
+ (NSArray<NSDictionary<NSString *, id> *> *)buttons;

/// 覆盖保存。
+ (void)setButtons:(NSArray<NSDictionary<NSString *, id> *> *)buttons;

/// 常用按键候选（title + usage），供 UI 选择。
+ (NSArray<NSDictionary<NSString *, id> *> *)presets;

@end

NS_ASSUME_NONNULL_END
