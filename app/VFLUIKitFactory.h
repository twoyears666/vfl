// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/// 配置页面共用的表单控件工厂：卡片 / 行 / 值的样式集中一处，避免多个页面各自漂移。
@interface VFLUIKitFactory : NSObject

/// 右侧只读值标签；水平方向压缩阻力调低，长文本不会把左边的标题挤掉。
+ (UILabel *)valueLabelWithText:(NSString *)text;

/// 圆角分组卡片，标题在上、各行依次竖直排列。
+ (UIView *)cardWithTitle:(NSString *)title rows:(NSArray<UIView *> *)rows;

/// 左标题右控件的一行。
+ (UIView *)rowWithTitle:(NSString *)title control:(UIView *)control;

/// 带 SF Symbol 图标的行（图标在左，标题居中，控件在右）。
+ (UIView *)rowWithSymbol:(NSString *)symbol title:(NSString *)title control:(UIView *)control;

/// 状态胶囊标签（圆点 + 文字），用于运行状态等。
+ (UILabel *)pillLabelWithText:(NSString *)text color:(UIColor *)color;

/// 主操作大按钮（填充色，圆角 14，高 50）。
+ (UIButton *)prominentButtonWithTitle:(NSString *)title color:(UIColor *)color;

/// 次级操作按钮（灰色描边）。
+ (UIButton *)secondaryButtonWithTitle:(NSString *)title;

/// 滑块；target / action 由调用方传入，保留各自的事件处理入口。
+ (UISlider *)sliderWithMin:(float)min max:(float)max value:(float)value target:(id)target action:(SEL)action;

/// 宿主内存扣掉系统保留的 1 GB 后，最多可分配给客户机的内存（MB）。
+ (NSUInteger)maximumGuestMemoryMB;

/// 统一的提示弹窗；已有弹窗时不重复弹出。
+ (void)presentAlertOn:(UIViewController *)vc title:(NSString *)title detail:(NSString *)detail;

@end

NS_ASSUME_NONNULL_END
