// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLUIKitFactory.h"

@implementation VFLUIKitFactory

+ (UILabel *)valueLabelWithText:(NSString *)text {
	UILabel *label = [[UILabel alloc] init];
	label.text = text;
	label.font = [UIFont preferredFontForTextStyle:UIFontTextStyleSubheadline];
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
	card.layer.cornerRadius = 14.0;

	UILabel *titleLabel = [[UILabel alloc] init];
	titleLabel.text = title;
	titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleHeadline];
	titleLabel.textColor = UIColor.labelColor;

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
		[inner.topAnchor constraintEqualToAnchor:card.topAnchor constant:16.0],
		[inner.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:16.0],
		[inner.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-16.0],
		[inner.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-16.0],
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
