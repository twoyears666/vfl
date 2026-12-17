// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLDpiSetupViewController.h"

#import "VFLClient.h"
#import "VFLProtocol.h"
#import "VFLUIKitFactory.h"
#import "VFLVMDefinition.h"

@interface VFLDpiSetupViewController ()

@property (nonatomic, strong) UISlider *dpiSlider;
@property (nonatomic, strong) UILabel *dpiValueLabel;
/// 模拟登录界面的容器，按 dpi/96 缩放（直观预览按钮大小）。
@property (nonatomic, strong) UIView *loginPreview;
@property (nonatomic, assign) NSUInteger selectedDpi;

@end

@implementation VFLDpiSetupViewController

- (void)viewDidLoad {
	[super viewDidLoad];
	self.title = @"显示 DPI（X11）";
	self.view.backgroundColor = UIColor.systemGroupedBackgroundColor;
	self.selectedDpi = 265;  // iPad Pro 11" 物理 PPI

	UILabel *note = [[UILabel alloc] init];
	note.translatesAutoresizingMaskIntoConstraints = NO;
	note.text = @"只生效于 X11 会话（KDE/GNOME/XFCE 的 X11 会话）。\nWayland 不使用 Xft.dpi。\n调下方滑杆预览按钮大小，完成后选择虚拟机写入配置。";
	note.numberOfLines = 0;
	note.font = [UIFont systemFontOfSize:13];
	note.textColor = UIColor.secondaryLabelColor;

	self.dpiValueLabel = [VFLUIKitFactory valueLabelWithText:@"265 DPI"];
	self.dpiSlider = [[UISlider alloc] init];
	self.dpiSlider.translatesAutoresizingMaskIntoConstraints = NO;
	self.dpiSlider.minimumValue = 96;
	self.dpiSlider.maximumValue = 384;
	self.dpiSlider.value = 265;
	[self.dpiSlider addTarget:self action:@selector(dpiChanged:)
			 forControlEvents:UIControlEventValueChanged];

	UIView *sliderRow = [[UIView alloc] init];
	sliderRow.translatesAutoresizingMaskIntoConstraints = NO;
	[sliderRow addSubview:self.dpiSlider];
	[sliderRow addSubview:self.dpiValueLabel];
	[NSLayoutConstraint activateConstraints:@[
		[self.dpiSlider.leadingAnchor constraintEqualToAnchor:sliderRow.leadingAnchor constant:16],
		[self.dpiSlider.trailingAnchor constraintEqualToAnchor:self.dpiValueLabel.leadingAnchor constant:-12],
		[self.dpiSlider.centerYAnchor constraintEqualToAnchor:sliderRow.centerYAnchor],
		[self.dpiValueLabel.trailingAnchor constraintEqualToAnchor:sliderRow.trailingAnchor constant:-16],
		[self.dpiValueLabel.centerYAnchor constraintEqualToAnchor:sliderRow.centerYAnchor],
		[sliderRow.heightAnchor constraintEqualToConstant:44],
	]];

	// 预览舞台：深色背景，中间放模拟登录卡片（按 DPI 缩放）。
	UIView *stage = [[UIView alloc] init];
	stage.translatesAutoresizingMaskIntoConstraints = NO;
	stage.backgroundColor = UIColor.blackColor;
	stage.layer.cornerRadius = 12;
	stage.clipsToBounds = YES;
	self.loginPreview = [self buildLoginPreview];

	UIButton *applyButton = [UIButton buttonWithType:UIButtonTypeSystem];
	applyButton.translatesAutoresizingMaskIntoConstraints = NO;
	[applyButton setTitle:@"应用到虚拟机…" forState:UIControlStateNormal];
	[applyButton.titleLabel setFont:[UIFont systemFontOfSize:17 weight:UIFontWeightSemibold]];
	[applyButton addTarget:self action:@selector(applyTapped)
			  forControlEvents:UIControlEventTouchUpInside];

	UIStackView *stack = [[UIStackView alloc] initWithArrangedSubviews:@[
		note, sliderRow, stage, applyButton,
	]];
	stack.translatesAutoresizingMaskIntoConstraints = NO;
	stack.axis = UILayoutConstraintAxisVertical;
	stack.spacing = 16;
	[self.view addSubview:stack];

	[NSLayoutConstraint activateConstraints:@[
		[stack.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor constant:16],
		[stack.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor constant:16],
		[stack.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor constant:-16],
		[stage.heightAnchor constraintEqualToConstant:300],
	]];
	// 登录卡片在舞台上居中。
	[stage addSubview:self.loginPreview];
	self.loginPreview.translatesAutoresizingMaskIntoConstraints = NO;
	[NSLayoutConstraint activateConstraints:@[
		[self.loginPreview.centerXAnchor constraintEqualToAnchor:stage.centerXAnchor],
		[self.loginPreview.centerYAnchor constraintEqualToAnchor:stage.centerYAnchor],
	]];
	[self.view layoutIfNeeded];
	[self updatePreviewScale];
}

/// 模拟 SDDM 登录界面：卡片 + 用户名/密码框 + 登录按钮。按钮无实际效果。
- (UIView *)buildLoginPreview {
	UIView *card = [[UIView alloc] initWithFrame:CGRectMake(0, 0, 320, 200)];
	card.backgroundColor = [UIColor colorWithWhite:0.12 alpha:1.0];
	card.layer.cornerRadius = 8;

	UILabel *title = [[UILabel alloc] init];
	title.translatesAutoresizingMaskIntoConstraints = NO;
	title.text = @"debian";
	title.textColor = UIColor.whiteColor;
	title.font = [UIFont systemFontOfSize:16 weight:UIFontWeightMedium];
	title.textAlignment = NSTextAlignmentCenter;

	UITextField *user = [[UITextField alloc] init];
	user.translatesAutoresizingMaskIntoConstraints = NO;
	user.placeholder = @"用户名";
	user.borderStyle = UITextBorderStyleRoundedRect;
	user.backgroundColor = UIColor.whiteColor;
	user.enabled = NO;  // 纯预览，不可交互

	UITextField *pass = [[UITextField alloc] init];
	pass.translatesAutoresizingMaskIntoConstraints = NO;
	pass.placeholder = @"密码";
	pass.borderStyle = UITextBorderStyleRoundedRect;
	pass.backgroundColor = UIColor.whiteColor;
	pass.secureTextEntry = YES;
	pass.enabled = NO;

	UIButton *login = [UIButton buttonWithType:UIButtonTypeSystem];
	login.translatesAutoresizingMaskIntoConstraints = NO;
	[login setTitle:@"登录" forState:UIControlStateNormal];
	[login setBackgroundColor:[UIColor colorWithRed:0.2 green:0.5 blue:0.9 alpha:1.0]];
	[login setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
	login.layer.cornerRadius = 6;
	login.userInteractionEnabled = NO;  // 按钮无效果

	[card addSubview:title];
	[card addSubview:user];
	[card addSubview:pass];
	[card addSubview:login];
	[NSLayoutConstraint activateConstraints:@[
		[title.topAnchor constraintEqualToAnchor:card.topAnchor constant:14],
		[title.centerXAnchor constraintEqualToAnchor:card.centerXAnchor],
		[user.topAnchor constraintEqualToAnchor:title.bottomAnchor constant:12],
		[user.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:20],
		[user.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-20],
		[user.heightAnchor constraintEqualToConstant:32],
		[pass.topAnchor constraintEqualToAnchor:user.bottomAnchor constant:8],
		[pass.leadingAnchor constraintEqualToAnchor:user.leadingAnchor],
		[pass.trailingAnchor constraintEqualToAnchor:user.trailingAnchor],
		[pass.heightAnchor constraintEqualToConstant:32],
		[login.topAnchor constraintEqualToAnchor:pass.bottomAnchor constant:12],
		[login.leadingAnchor constraintEqualToAnchor:user.leadingAnchor],
		[login.trailingAnchor constraintEqualToAnchor:user.trailingAnchor],
		[login.heightAnchor constraintEqualToConstant:34],
	]];
	return card;
}

- (void)updatePreviewScale {
	// dpi/96：96 DPI 时 1x，265 DPI 时 2.76x——直观看到按钮变大。
	CGFloat scale = (CGFloat)self.selectedDpi / 96.0;
	// 限制最大缩放，避免溢出舞台。
	scale = MIN(scale, 2.2);
	self.loginPreview.transform = CGAffineTransformMakeScale(scale, scale);
	self.dpiValueLabel.text = [NSString stringWithFormat:@"%lu DPI", (unsigned long)self.selectedDpi];
}

- (void)dpiChanged:(UISlider *)sender {
	self.selectedDpi = (NSUInteger)lroundf(sender.value);
	[self updatePreviewScale];
}

#pragma mark - 应用

- (void)applyTapped {
	NSArray<VFLVMDefinition *> *vms = [[[VFLVMStore alloc] init] definitions];
	if (vms.count == 0) {
		[self showAlert:@"没有虚拟机" detail:@"请先创建一台虚拟机。"];
		return;
	}
	UIAlertController *sheet = [UIAlertController alertControllerWithTitle:@"选择虚拟机"
		message:[NSString stringWithFormat:@"把 Xft.dpi=%lu 写入该虚拟机的 X11 配置。\n请确保该虚拟机正在运行、且串口已登录到 root shell。",
				 (unsigned long)self.selectedDpi]
		preferredStyle:UIAlertControllerStyleActionSheet];
	for (VFLVMDefinition *def in vms) {
		[sheet addAction:[UIAlertAction actionWithTitle:def.name style:UIAlertActionStyleDefault
			handler:^(UIAlertAction *action) { [self applyDpiToVM:def]; }]];
	}
	[sheet addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	sheet.popoverPresentationController.sourceView = self.view;
	sheet.popoverPresentationController.sourceRect = self.view.bounds;
	[self presentViewController:sheet animated:YES completion:nil];
}

- (void)applyDpiToVM:(VFLVMDefinition *)def {
	// 往 guest 串口注入命令：写 Xresources（所有 X11 桌面通用），重启 X session 生效。
	NSString *cmd = [NSString stringWithFormat:
		@"mkdir -p /etc/X11/Xresources && echo 'Xft.dpi: %lu' > /etc/X11/Xresources/99-vfl-dpi && echo VFL_DPI_OK\n",
		(unsigned long)self.selectedDpi];
	NSData *data = [cmd dataUsingEncoding:NSUTF8StringEncoding];
	NSError *error = nil;
	VFLClient *client = [VFLClient connectWithError:&error];
	if (client == nil) {
		[self showAlert:@"连不上守护进程" detail:error.localizedDescription ?: @""];
		return;
	}
	NSDictionary *request = @{
		VFLKeyCmd: VFLCommandInput,
		VFLKeyVM: def.name,
		VFLKeyData: [data base64EncodedStringWithOptions:0],
	};
	NSDictionary *response = [client sendRequest:request error:&error];
	[client close];
	if (![response[VFLKeyOk] boolValue]) {
		[self showAlert:@"写入失败" detail:response[VFLKeyError] ?: error.localizedDescription ?: @""];
		return;
	}
	[self showAlert:@"已注入" detail:[NSString stringWithFormat:
		@"已向「%@」串口写入 Xft.dpi=%lu。\n请在 guest 里看到 VFL_DPI_OK 后重新登录 X11 会话生效。",
		def.name, (unsigned long)self.selectedDpi]];
}

- (void)showAlert:(NSString *)title detail:(NSString *)detail {
	UIAlertController *alert = [UIAlertController alertControllerWithTitle:title
		message:detail preferredStyle:UIAlertControllerStyleAlert];
	[alert addAction:[UIAlertAction actionWithTitle:@"好" style:UIAlertActionStyleDefault handler:nil]];
	[self presentViewController:alert animated:YES completion:nil];
}

@end
