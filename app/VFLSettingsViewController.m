// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLSettingsViewController.h"

#import "VFLVMDefinition.h"
#import "VFLVirtualization.h"
#import "VFLDpiSetupViewController.h"
#import "VFLCustomButtonsViewController.h"
#import "VFLRendererManager.h"
#import "VFLRendererImportViewController.h"

@interface VFLSettingsViewController ()

@property (nonatomic, assign) BOOL virtualizationAvailable;
@property (nonatomic, copy) NSString *virtualizationDiagnostic;

@end

@implementation VFLSettingsViewController

- (void)viewDidLoad {
	[super viewDidLoad];

	self.title = @"设置";
	self.tableView.rowHeight = 48.0;

	self.virtualizationDiagnostic = @"";
	NSString *diagnostic = nil;
	self.virtualizationAvailable = VFLVirtualizationPrepare(&diagnostic);
	self.virtualizationDiagnostic = diagnostic ?: @"";

	self.navigationItem.rightBarButtonItem =
		[[UIBarButtonItem alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemDone
													  target:self
													  action:@selector(closeTapped)];
}

- (void)closeTapped {
	[self dismissViewControllerAnimated:YES completion:nil];
}

#pragma mark - 数据

- (NSString *)versionString {
	NSDictionary *info = NSBundle.mainBundle.infoDictionary;
	NSString *shortVersion = info[@"CFBundleShortVersionString"] ?: @"0.0.0";
	NSString *build = info[@"CFBundleVersion"];
	return build.length > 0
		? [NSString stringWithFormat:@"%@ (%@)", shortVersion, build] : shortVersion;
}

- (NSArray<NSArray<NSArray<NSString *> *> *> *)rows {
	unsigned long long physicalMB =
		NSProcessInfo.processInfo.physicalMemory / (1024ULL * 1024ULL);
	NSString *memory = [NSString stringWithFormat:@"%llu MB", physicalMB];
	NSString *cores = [NSString stringWithFormat:@"%lu 核",
					   (unsigned long)NSProcessInfo.processInfo.processorCount];

	NSString *virtualization = self.virtualizationAvailable ? @"可用" : @"不可用";
	if (!self.virtualizationAvailable && self.virtualizationDiagnostic.length > 0) {
		virtualization = [NSString stringWithFormat:@"不可用 · %@", self.virtualizationDiagnostic];
	}

	return @[
		@[
			@[ @"版本", [self versionString] ],
			@[ @"许可证", @"Apache-2.0" ],
			@[ @"仓库", @"github.com/twoyears666/vfl" ],
		],
		@[
			@[ @"Virtualization.framework", virtualization ],
			@[ @"物理内存", memory ],
			@[ @"逻辑 CPU", cores ],
		],
		@[
			@[ @"数据目录", VFLDataDirectory() ],
			@[ @"套接字", VFLSocketPath() ],
		],
		@[
			@[ @"显示 DPI (X11)", @"调整并写入虚拟机" ],
		],
		@[
			@[ @"控制条位置", [self controlBarCornerName] ],
			@[ @"控制条透明度", [self controlBarOpacityName] ],
			@[ @"自定义虚拟按钮", @"添加/删除按键" ],
		],
		@[
			@[ @"GL 后端", [self glBackendName] ],
			@[ @"Vulkan 后端", @"MoltenVK (Metal)" ],
			@[ @"渲染器", [self rendererName] ],
			@[ @"导入渲染器", @"选择 dylib 并声明 API 管线" ],
		],
	];
}

- (NSString *)titleForSection:(NSInteger)section {
	switch (section) {
		case 0: return @"关于";
		case 1: return @"运行环境";
		case 2: return @"路径";
		case 3: return @"显示";
		case 4: return @"控制条";
		case 5: return @"GPU 加速";
		default: return @"";
	}
}

- (NSString *)controlBarCornerName {
	NSArray<NSString *> *names = @[ @"左上", @"右上", @"左下", @"右下" ];
	NSInteger corner = [NSUserDefaults.standardUserDefaults integerForKey:@"VFLControlBarCorner"];
	if (corner < 0 || corner >= (NSInteger)names.count) corner = 1;
	return names[(NSUInteger)corner];
}

- (NSString *)controlBarOpacityName {
	if ([NSUserDefaults.standardUserDefaults objectForKey:@"VFLControlBarOpacity"] == nil) {
		return @"100%";
	}
	double value = [NSUserDefaults.standardUserDefaults doubleForKey:@"VFLControlBarOpacity"];
	return [NSString stringWithFormat:@"%.0f%%", value * 100.0];
}

- (NSString *)glBackendName {
	NSString *value = [NSUserDefaults.standardUserDefaults stringForKey:@"VFLGLBackend"];
	if ([value isEqualToString:@"zink"]) return @"Mesa Zink (桌面 GL)";
	if ([value isEqualToString:@"mobilegl"]) return @"MobileGL";
	return @"ANGLE (GLES)";
}

- (NSString *)rendererName {
	NSString *active = [VFLRendererManager sharedManager].activeRendererName;
	if (active.length > 0) return active;
	NSUInteger count = [VFLRendererManager sharedManager].renderers.count;
	return count > 0 ? [NSString stringWithFormat:@"内置 ANGLE（已导入 %lu 个）", (unsigned long)count]
					 : @"内置 ANGLE";
}

- (void)chooseRenderer {
	VFLRendererManager *manager = [VFLRendererManager sharedManager];
	NSMutableArray<NSString *> *names = [NSMutableArray arrayWithObject:@"内置 ANGLE"];
	NSMutableArray<NSString *> *values = [NSMutableArray arrayWithObject:@""];
	for (NSDictionary<NSString *, NSString *> *r in manager.renderers) {
		NSString *name = r[@"name"] ?: r[@"path"].lastPathComponent;
		[names addObject:[NSString stringWithFormat:@"%@（%@ → %@ → Metal）", name,
			r[@"source_api"] ?: @"?", r[@"converter"] ?: @"?"]];
		[values addObject:name];
	}
	UIAlertController *sheet = [UIAlertController alertControllerWithTitle:@"渲染器"
		message:@"导入的渲染器 dylib 在 host（iPad）上执行，不随 VFL 分发。"
		preferredStyle:UIAlertControllerStyleActionSheet];
	for (NSUInteger i = 0; i < names.count; i++) {
		[sheet addAction:[UIAlertAction actionWithTitle:names[i] style:UIAlertActionStyleDefault
			handler:^(UIAlertAction *action) {
				[VFLRendererManager sharedManager].activeRendererName = values[i];
				[self.tableView reloadData];
			}]];
	}
	[sheet addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	sheet.popoverPresentationController.sourceView = self.view;
	sheet.popoverPresentationController.sourceRect = self.view.bounds;
	[self presentViewController:sheet animated:YES completion:nil];
}

- (void)chooseGLBackend {
	NSArray<NSString *> *values = @[ @"angle", @"zink", @"mobilegl" ];
	NSArray<NSString *> *names = @[ @"ANGLE (GLES)", @"Mesa Zink (桌面 GL)", @"MobileGL" ];
	UIAlertController *sheet = [UIAlertController alertControllerWithTitle:@"GL 后端"
		message:@"ANGLE 只支持 GLES；桌面 GL 游戏需要 Mesa Zink 或 MobileGL（都要走 Vulkan → MoltenVK）。"
		preferredStyle:UIAlertControllerStyleActionSheet];
	for (NSUInteger i = 0; i < values.count; i++) {
		[sheet addAction:[UIAlertAction actionWithTitle:names[i] style:UIAlertActionStyleDefault
			handler:^(UIAlertAction *action) {
				[NSUserDefaults.standardUserDefaults setObject:values[i] forKey:@"VFLGLBackend"];
				[self.tableView reloadData];
			}]];
	}
	[sheet addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	sheet.popoverPresentationController.sourceView = self.view;
	sheet.popoverPresentationController.sourceRect = self.view.bounds;
	[self presentViewController:sheet animated:YES completion:nil];
}

- (void)chooseControlBarCorner {
	NSArray<NSString *> *names = @[ @"左上", @"右上", @"左下", @"右下" ];
	UIAlertController *sheet = [UIAlertController alertControllerWithTitle:@"控制条位置"
		message:nil preferredStyle:UIAlertControllerStyleActionSheet];
	for (NSUInteger i = 0; i < names.count; i++) {
		[sheet addAction:[UIAlertAction actionWithTitle:names[i] style:UIAlertActionStyleDefault
			handler:^(UIAlertAction *action) {
				[NSUserDefaults.standardUserDefaults setInteger:(NSInteger)i forKey:@"VFLControlBarCorner"];
				[self.tableView reloadData];
			}]];
	}
	[sheet addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	sheet.popoverPresentationController.sourceView = self.view;
	sheet.popoverPresentationController.sourceRect = self.view.bounds;
	[self presentViewController:sheet animated:YES completion:nil];
}

- (void)chooseControlBarOpacity {
	NSArray<NSNumber *> *values = @[ @1.0, @0.7, @0.4 ];
	UIAlertController *sheet = [UIAlertController alertControllerWithTitle:@"控制条透明度"
		message:nil preferredStyle:UIAlertControllerStyleActionSheet];
	for (NSNumber *value in values) {
		[sheet addAction:[UIAlertAction actionWithTitle:
			[NSString stringWithFormat:@"%.0f%%", value.doubleValue * 100.0]
			style:UIAlertActionStyleDefault handler:^(UIAlertAction *action) {
				[NSUserDefaults.standardUserDefaults setDouble:value.doubleValue forKey:@"VFLControlBarOpacity"];
				[self.tableView reloadData];
			}]];
	}
	[sheet addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	sheet.popoverPresentationController.sourceView = self.view;
	sheet.popoverPresentationController.sourceRect = self.view.bounds;
	[self presentViewController:sheet animated:YES completion:nil];
}

#pragma mark - UITableViewDataSource

- (NSInteger)numberOfSectionsInTableView:(UITableView *)tableView {
	return 6;
}

- (NSString *)tableView:(UITableView *)tableView titleForHeaderInSection:(NSInteger)section {
	return [self titleForSection:section];
}

- (NSInteger)tableView:(UITableView *)tableView numberOfRowsInSection:(NSInteger)section {
	return (NSInteger)[self rows][(NSUInteger)section].count;
}

- (UITableViewCell *)tableView:(UITableView *)tableView cellForRowAtIndexPath:(NSIndexPath *)indexPath {
	UITableViewCell *cell = [tableView dequeueReusableCellWithIdentifier:@"VFLSettingsCell"];
	if (cell == nil) {
		cell = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleValue1
									  reuseIdentifier:@"VFLSettingsCell"];
		cell.selectionStyle = UITableViewCellSelectionStyleNone;
		cell.detailTextLabel.adjustsFontSizeToFitWidth = YES;
		cell.detailTextLabel.minimumScaleFactor = 0.7;
		cell.detailTextLabel.textColor = UIColor.secondaryLabelColor;
	}

	NSArray<NSString *> *row = [self rows][(NSUInteger)indexPath.section][(NSUInteger)indexPath.row];
	cell.textLabel.text = row[0];
	cell.detailTextLabel.text = row[1];
	if ([row[0] isEqualToString:@"仓库"] || [row[0] isEqualToString:@"显示 DPI (X11)"]
		|| [row[0] isEqualToString:@"控制条位置"] || [row[0] isEqualToString:@"控制条透明度"]
		|| [row[0] isEqualToString:@"自定义虚拟按钮"]
		|| [row[0] isEqualToString:@"GL 后端"] || [row[0] isEqualToString:@"渲染器"]
		|| [row[0] isEqualToString:@"导入渲染器"]) {
		cell.selectionStyle = UITableViewCellSelectionStyleDefault;
		cell.accessoryType = UITableViewCellAccessoryDisclosureIndicator;
	} else {
		cell.accessoryType = UITableViewCellAccessoryNone;
	}
	return cell;
}

#pragma mark - UITableViewDelegate

- (void)tableView:(UITableView *)tableView didSelectRowAtIndexPath:(NSIndexPath *)indexPath {
	[tableView deselectRowAtIndexPath:indexPath animated:YES];
	NSArray<NSString *> *row = [self rows][(NSUInteger)indexPath.section][(NSUInteger)indexPath.row];
	if ([row[0] isEqualToString:@"仓库"]) {
		[UIApplication.sharedApplication openURL:[NSURL URLWithString:@"https://github.com/twoyears666/vfl"]
										options:@{}
							  completionHandler:nil];
		return;
	}
	if ([row[0] isEqualToString:@"显示 DPI (X11)"]) {
		VFLDpiSetupViewController *dpi = [[VFLDpiSetupViewController alloc] init];
		[self.navigationController pushViewController:dpi animated:YES];
		return;
	}
	if ([row[0] isEqualToString:@"控制条位置"]) {
		[self chooseControlBarCorner];
		return;
	}
	if ([row[0] isEqualToString:@"控制条透明度"]) {
		[self chooseControlBarOpacity];
		return;
	}
	if ([row[0] isEqualToString:@"自定义虚拟按钮"]) {
		VFLCustomButtonsViewController *controller = [[VFLCustomButtonsViewController alloc] init];
		[self.navigationController pushViewController:controller animated:YES];
		return;
	}
	if ([row[0] isEqualToString:@"GL 后端"]) {
		[self chooseGLBackend];
		return;
	}
	if ([row[0] isEqualToString:@"渲染器"]) {
		[self chooseRenderer];
		return;
	}
	if ([row[0] isEqualToString:@"导入渲染器"]) {
		VFLRendererImportViewController *controller = [[VFLRendererImportViewController alloc] init];
		[self.navigationController pushViewController:controller animated:YES];
		return;
	}
	// 长按/点按路径直接复制，方便在 iSH 或终端里用。
	UIPasteboard.generalPasteboard.string = row[1];
}

@end
