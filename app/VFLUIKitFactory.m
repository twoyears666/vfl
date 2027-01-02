// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLUIKitFactory.h"

@implementation VFLUIKitFactory

+ (UILabel *)valueLabelWithText:(NSString *)text {
	UILabel *label = [[UILabel alloc] init];
	label.text = text;
	label.font = [UIFont monospacedDigitSystemFontOfSize:15.0 weight:UIFontWeightRegular];
	label.textColor = UIColor.secondaryLabelColor;
	label.textAlignment = NSTextAlignmentRight;
	[label setContentCompressionResistancePriority:UILayoutPriorityDefaultLow
										   forAxis:UILayoutConstraintAxisHorizontal];
	return label;
}

+ (UIView *)cardWithTitle:(NSString *)title rows:(NSArray<UIView *> *)rows {
	UIView *card = [[UIView alloc] init];
	card.translatesAutoresizingMaskIntoConstraints = NO;
	card.backgroundColor = UIColor.secondarySystemGroupedBackgroundColor;
	card.layer.cornerRadius = 16.0;
	card.layer.cornerCurve = kCACornerCurveContinuous;
	card.layer.borderWidth = 1.0 / UIScreen.mainScreen.scale;
	card.layer.borderColor = UIColor.separatorColor.CGColor;

	UILabel *titleLabel = [[UILabel alloc] init];
	titleLabel.text = title.uppercaseString;
	titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
	titleLabel.font = [UIFont systemFontOfSize:12.0 weight:UIFontWeightSemibold];
	titleLabel.textColor = UIColor.secondaryLabelColor;

	UIStackView *inner = [[UIStackView alloc] init];
	inner.translatesAutoresizingMaskIntoConstraints = NO;
	inner.axis = UILayoutConstraintAxisVertical;
	inner.spacing = 12.0;
	[inner addArrangedSubview:titleLabel];
	for (UIView *row in rows) {
		[inner addArrangedSubview:row];
	}
	[card addSubview:inner];

	[NSLayoutConstraint activateConstraints:@[
		[inner.topAnchor constraintEqualToAnchor:card.topAnchor constant:14.0],
		[inner.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:16.0],
		[inner.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-16.0],
		[inner.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-14.0],
	]];
	return card;
}

+ (UIView *)rowWithTitle:(NSString *)title control:(UIView *)control {
	UIStackView *row = [[UIStackView alloc] init];
	row.axis = UILayoutConstraintAxisHorizontal;
	row.alignment = UIStackViewAlignmentCenter;
	row.spacing = 12.0;

	UILabel *label = [[UILabel alloc] init];
	label.text = title;
	label.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
	label.textColor = UIColor.labelColor;
	[label setContentHuggingPriority:UILayoutPriorityDefaultHigh forAxis:UILayoutConstraintAxisHorizontal];

	[control setContentHuggingPriority:UILayoutPriorityDefaultLow forAxis:UILayoutConstraintAxisHorizontal];
	[control setContentCompressionResistancePriority:UILayoutPriorityRequired
											 forAxis:UILayoutConstraintAxisHorizontal];

	[row addArrangedSubview:label];
	[row addArrangedSubview:control];
	return row;
}

+ (UIView *)rowWithSymbol:(NSString *)symbol title:(NSString *)title control:(UIView *)control {
	UIView *base = [self rowWithTitle:title control:control];
	UIStackView *row = (UIStackView *)base;
	UIImage *image = symbol.length > 0 ? [UIImage systemImageNamed:symbol] : nil;
	if (image != nil) {
		UIImageView *icon = [[UIImageView alloc] initWithImage:image];
		icon.tintColor = UIColor.secondaryLabelColor;
		icon.contentMode = UIViewContentModeScaleAspectFit;
		[icon setContentHuggingPriority:UILayoutPriorityRequired
								 forAxis:UILayoutConstraintAxisHorizontal];
		[icon.widthAnchor constraintEqualToConstant:20.0].active = YES;
		[row insertArrangedSubview:icon atIndex:0];
	}
	return row;
}

+ (UILabel *)pillLabelWithText:(NSString *)text color:(UIColor *)color {
	UILabel *label = [[UILabel alloc] init];
	label.text = text;
	label.font = [UIFont systemFontOfSize:12.0 weight:UIFontWeightSemibold];
	label.textColor = color;
	label.textAlignment = NSTextAlignmentCenter;
	label.backgroundColor = [color colorWithAlphaComponent:0.14];
	label.layer.cornerRadius = 11.0;
	label.layer.cornerCurve = kCACornerCurveContinuous;
	label.clipsToBounds = YES;
	[label setContentHuggingPriority:UILayoutPriorityRequired
							  forAxis:UILayoutConstraintAxisHorizontal];
	[label.widthAnchor constraintGreaterThanOrEqualToConstant:64.0].active = YES;
	[label.heightAnchor constraintEqualToConstant:22.0].active = YES;
	return label;
}

+ (UIButton *)prominentButtonWithTitle:(NSString *)title color:(UIColor *)color {
	UIButton *button = [UIButton buttonWithType:UIButtonTypeSystem];
	button.translatesAutoresizingMaskIntoConstraints = NO;
	[button setTitle:title forState:UIControlStateNormal];
	button.titleLabel.font = [UIFont systemFontOfSize:17.0 weight:UIFontWeightSemibold];
	[button setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
	button.backgroundColor = color;
	button.layer.cornerRadius = 14.0;
	button.layer.cornerCurve = kCACornerCurveContinuous;
	[button.heightAnchor constraintEqualToConstant:50.0].active = YES;
	return button;
}

+ (UIButton *)secondaryButtonWithTitle:(NSString *)title {
	UIButton *button = [UIButton buttonWithType:UIButtonTypeSystem];
	button.translatesAutoresizingMaskIntoConstraints = NO;
	[button setTitle:title forState:UIControlStateNormal];
	button.titleLabel.font = [UIFont systemFontOfSize:15.0 weight:UIFontWeightMedium];
	[button setTitleColor:UIColor.labelColor forState:UIControlStateNormal];
	button.backgroundColor = UIColor.tertiarySystemFillColor;
	button.layer.cornerRadius = 12.0;
	button.layer.cornerCurve = kCACornerCurveContinuous;
	[button.heightAnchor constraintEqualToConstant:44.0].active = YES;
	return button;
}

+ (UISlider *)sliderWithMin:(float)min max:(float)max value:(float)value
					 target:(id)target action:(SEL)action {
	UISlider *slider = [[UISlider alloc] init];
	slider.minimumValue = min;
	slider.maximumValue = max;
	slider.value = value;
	[slider addTarget:target action:action forControlEvents:UIControlEventValueChanged];
	return slider;
}

+ (NSUInteger)maximumGuestMemoryMB {
	unsigned long long physical = NSProcessInfo.processInfo.physicalMemory;
	unsigned long long bytes = physical * 3ULL / 4ULL;
	if (physical > 1024ULL * 1024ULL * 1024ULL) {
		bytes = MIN(bytes, physical - 1024ULL * 1024ULL * 1024ULL);
	}
	return (NSUInteger)MAX(512ULL, bytes / (1024ULL * 1024ULL));
}

+ (void)presentAlertOn:(UIViewController *)vc title:(NSString *)title detail:(NSString *)detail {
	if ([vc.presentedViewController isKindOfClass:UIAlertController.class]) {
		return;
	}
	UIAlertController *alert = [UIAlertController alertControllerWithTitle:title
																  message:detail
														   preferredStyle:UIAlertControllerStyleAlert];
	[alert addAction:[UIAlertAction actionWithTitle:@"好" style:UIAlertActionStyleDefault handler:nil]];
	[vc presentViewController:alert animated:YES completion:nil];
}

@end
