// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLDetailViewController.h"

#import <math.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#import "VFLClient.h"
#import "VFLProtocol.h"
#import "VFLDashedPlaceholderView.h"
#import "VFLFullScreenViewController.h"
#import "VFLUIKitFactory.h"
#import "VFLVMDefinition.h"

@interface VFLDetailViewController () <UIDocumentPickerDelegate>

@property (nonatomic, strong) UIScrollView *scrollView;
@property (nonatomic, strong) UIStackView *stackView;

@property (nonatomic, strong) VFLVMDefinition *definition;
@property (nonatomic, copy) NSString *state;
@property (nonatomic, copy) NSString *statusMessage;
@property (nonatomic, strong) NSTimer *refreshTimer;

@property (nonatomic, strong) UILabel *cpuValueLabel;
@property (nonatomic, strong) UILabel *memoryValueLabel;
@property (nonatomic, strong) UISegmentedControl *displayModeControl;
@property (nonatomic, strong) UILabel *statusLabel;
@property (nonatomic, strong) UIButton *primaryButton;
/// 有命令在途时忽略重复点击（否则连续点「启动」会叠加多个启动请求/多个控制台页面）。
@property (nonatomic, assign) BOOL commandInFlight;

@end

@implementation VFLDetailViewController

- (void)viewDidLoad {
	[super viewDidLoad];
	self.view.backgroundColor = UIColor.systemGroupedBackgroundColor;

	self.scrollView = [[UIScrollView alloc] init];
	self.scrollView.translatesAutoresizingMaskIntoConstraints = NO;
	self.scrollView.alwaysBounceVertical = YES;
	self.scrollView.keyboardDismissMode = UIScrollViewKeyboardDismissModeOnDrag;
	[self.view addSubview:self.scrollView];

	self.stackView = [[UIStackView alloc] init];
	self.stackView.translatesAutoresizingMaskIntoConstraints = NO;
	self.stackView.axis = UILayoutConstraintAxisVertical;
	self.stackView.spacing = 16.0;
	[self.scrollView addSubview:self.stackView];

	[NSLayoutConstraint activateConstraints:@[
		[self.scrollView.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],
		[self.scrollView.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
		[self.scrollView.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
		[self.scrollView.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],

		[self.stackView.topAnchor constraintEqualToAnchor:self.scrollView.contentLayoutGuide.topAnchor
												 constant:16.0],
		[self.stackView.leadingAnchor constraintEqualToAnchor:self.scrollView.frameLayoutGuide.leadingAnchor
													 constant:16.0],
		[self.stackView.trailingAnchor constraintEqualToAnchor:self.scrollView.frameLayoutGuide.trailingAnchor
													  constant:-16.0],
		[self.stackView.bottomAnchor constraintEqualToAnchor:self.scrollView.contentLayoutGuide.bottomAnchor
													constant:-24.0],
	]];

	[self rebuildContent];
}

- (void)viewWillAppear:(BOOL)animated {
	[super viewWillAppear:animated];
	[self refreshState];
	[self startRefreshTimer];
	// 后台回来时定时器不会补跑，手动刷新一次，避免右侧还是旧状态。
	[[NSNotificationCenter defaultCenter] addObserver:self
											 selector:@selector(refreshState)
												 name:UIApplicationDidBecomeActiveNotification
											   object:nil];
}

- (void)viewWillDisappear:(BOOL)animated {
	[super viewWillDisappear:animated];
	[self stopRefreshTimer];
	[[NSNotificationCenter defaultCenter] removeObserver:self
													name:UIApplicationDidBecomeActiveNotification
												  object:nil];
}

/// 定时器只跟当前 vmName 绑定：切换虚拟机时先停旧的后建新的。
- (void)startRefreshTimer {
	if (self.refreshTimer != nil || self.definition == nil) {
		return;
	}
	__weak typeof(self) weakSelf = self;
	self.refreshTimer = [NSTimer scheduledTimerWithTimeInterval:2.0
													   repeats:YES
														 block:^(NSTimer *timer) {
		[weakSelf refreshState];
	}];
}

- (void)stopRefreshTimer {
	[self.refreshTimer invalidate];
	self.refreshTimer = nil;
}

- (void)setVmName:(NSString *)vmName {
	// 分栏切到另一台机器：旧定时器作废，下面按新定义重启。
	[self stopRefreshTimer];
	_vmName = [vmName copy];
	self.definition = vmName.length > 0
		? [[[VFLVMStore alloc] init] definitionNamed:vmName] : nil;
	// clamp 后的内存要立刻落盘，否则下次启动仍会按超限值配置。
	if (self.definition != nil && self.definition.memoryMB > [VFLUIKitFactory maximumGuestMemoryMB]) {
		self.definition.memoryMB = [VFLUIKitFactory maximumGuestMemoryMB];
		[self saveDefinition];
	}
	self.state = @"stopped";
	self.statusMessage = @"";
	self.title = vmName.length > 0 ? vmName : @"虚拟机";
	if (self.isViewLoaded) {
		[self rebuildContent];
		[self refreshState];
		// 已经显示在 window 上才启动定时器；否则交给 viewWillAppear。
		if (self.view.window != nil) {
			[self startRefreshTimer];
		}
	}
}

#pragma mark - 状态

- (BOOL)isMachineActive {
	return [self.state isEqualToString:@"starting"] || [self.state isEqualToString:@"running"];
}

- (void)refreshState {
	NSString *name = self.vmName;
	if (name.length == 0) {
		return;
	}
	dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
		NSError *error = nil;
		VFLClient *client = [VFLClient connectWithError:&error];
		if (client == nil) {
			return;
		}
		NSDictionary *response = [client sendRequestWithCommand:@"list" vm:nil error:&error];
		[client close];
		if (![response[@"ok"] boolValue]) {
			return;
		}
		NSString *state = nil;
		for (NSDictionary *item in response[@"vms"]) {
			if ([item[@"name"] isEqualToString:name]) {
				state = item[@"state"];
				break;
			}
		}
		if (state == nil) {
			return;
		}
		dispatch_async(dispatch_get_main_queue(), ^{
			if (![state isEqualToString:self.state]) {
				self.state = state;
				[self rebuildContent];
			}
		});
	});
}

- (NSString *)stateText {
	if ([self.state isEqualToString:@"running"]) {
		return @"运行中";
	}
	if ([self.state isEqualToString:@"starting"]) {
		return @"启动中";
	}
	if ([self.state isEqualToString:@"stopping"]) {
		return @"关机中";
	}
	if ([self.state isEqualToString:@"error"]) {
		return @"出错";
	}
	return @"已停止";
}

#pragma mark - 内容

- (void)rebuildContent {
	for (UIView *view in self.stackView.arrangedSubviews) {
		[self.stackView removeArrangedSubview:view];
		[view removeFromSuperview];
	}

	VFLVMDefinition *definition = self.definition;
	if (definition == nil) {
		UILabel *emptyLabel = [[UILabel alloc] init];
		emptyLabel.text = @"在左侧选择一台虚拟机。";
		emptyLabel.textColor = UIColor.secondaryLabelColor;
		emptyLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
		[self.stackView addArrangedSubview:emptyLabel];
		return;
	}

	if ([self isMachineActive]) {
		[self.stackView addArrangedSubview:[self runningEntryCard]];
	} else {
		VFLDashedPlaceholderView *placeholder = [[VFLDashedPlaceholderView alloc] init];
		placeholder.translatesAutoresizingMaskIntoConstraints = NO;
		placeholder.text = @"";  // 启动按钮上方文字多余（参考 UTM 简洁风格）
		// 关机前最后一帧快照（参考 UTM）：作为启动框背景。
		if (self.vmName.length > 0) {
			NSString *thumb = [[[VFLDataDirectory() stringByAppendingPathComponent:@"thumbs"]
				stringByAppendingPathComponent:self.vmName] stringByAppendingString:@".png"];
			UIImage *snapshot = [UIImage imageWithContentsOfFile:thumb];
			if (snapshot != nil) {
				placeholder.snapshotImage = snapshot;
			}
		}
		__weak typeof(self) weakSelf = self;
		placeholder.onTap = ^{
			[weakSelf startTapped];
		};
		[placeholder.heightAnchor constraintEqualToAnchor:placeholder.widthAnchor multiplier:0.75].active = YES;
		[self.stackView addArrangedSubview:placeholder];
	}

	// 基本信息
	[self.stackView addArrangedSubview:[VFLUIKitFactory cardWithTitle:@"基本信息" rows:@[
		[VFLUIKitFactory rowWithTitle:@"名称" control:[VFLUIKitFactory valueLabelWithText:definition.name]],
		[VFLUIKitFactory rowWithTitle:@"状态" control:[VFLUIKitFactory valueLabelWithText:[self stateText]]],
	]]];

	// 系统
	[self.stackView addArrangedSubview:[VFLUIKitFactory cardWithTitle:@"系统" rows:@[
		[VFLUIKitFactory rowWithTitle:@"内核" control:[self textFieldWithPlaceholder:@"vmlinuz 路径"
																			  text:definition.kernelPath
																			action:@selector(kernelPathChanged:)]],
		[VFLUIKitFactory rowWithTitle:@"初始内存盘" control:[self textFieldWithPlaceholder:@"可选"
																					text:definition.initrdPath
																				  action:@selector(initrdPathChanged:)]],
		[VFLUIKitFactory rowWithTitle:@"客户机架构" control:[VFLUIKitFactory valueLabelWithText:@"arm64"]],
		[VFLUIKitFactory rowWithTitle:@"内核参数" control:[self textFieldWithPlaceholder:@"留空用默认串口参数"
																					text:definition.commandLine
																				  action:@selector(commandLineChanged:)]],
	]]];

	// 硬件
	NSUInteger maximumMemoryMB = [VFLUIKitFactory maximumGuestMemoryMB];
	if (definition.memoryMB > maximumMemoryMB) {
		// setVmName 里已经把 clamp 结果落盘，这里只保证 UI 与 slider 不越界。
		definition.memoryMB = maximumMemoryMB;
	}
	self.cpuValueLabel = [VFLUIKitFactory valueLabelWithText:
		[NSString stringWithFormat:@"%lu 核", (unsigned long)definition.cpuCount]];
	UISlider *cpuSlider = [VFLUIKitFactory sliderWithMin:1.0
													max:8.0
												  value:(float)definition.cpuCount
												 target:self
												 action:@selector(cpuSliderChanged:)];

	self.memoryValueLabel = [VFLUIKitFactory valueLabelWithText:
		[NSString stringWithFormat:@"%llu MB", definition.memoryMB]];
	UISlider *memorySlider = [VFLUIKitFactory sliderWithMin:512.0
													   max:(float)maximumMemoryMB
													 value:(float)definition.memoryMB
													target:self
													action:@selector(memorySliderChanged:)];

	UISegmentedControl *displayModeControl = [[UISegmentedControl alloc]
		initWithItems:@[ @"跟随窗口", @"锁死分辨率" ]];
	displayModeControl.selectedSegmentIndex = [definition.displayMode isEqualToString:@"fixed"] ? 1 : 0;
	[displayModeControl addTarget:self action:@selector(displayModeChanged:)
				forControlEvents:UIControlEventValueChanged];
	self.displayModeControl = displayModeControl;

	[self.stackView addArrangedSubview:[VFLUIKitFactory cardWithTitle:@"硬件" rows:@[
		[self blockRowWithTitle:@"CPU 核心数" control:cpuSlider valueLabel:self.cpuValueLabel],
		[self blockRowWithTitle:@"内存" control:memorySlider valueLabel:self.memoryValueLabel],
		[VFLUIKitFactory rowWithTitle:@"显示" control:displayModeControl],
	]]];

	// 存储
	NSMutableArray<UIView *> *storageRows = [NSMutableArray array];
	NSUInteger diskIndex = 0;
	for (NSString *path in definition.diskPaths) {
		BOOL readOnly = [definition.readOnlyDisks containsObject:@(diskIndex)];
		NSString *title = diskIndex == 0 ? @"系统盘" : (readOnly ? @"只读盘" : @"磁盘");
		NSString *value = [NSString stringWithFormat:@"%@ · %@",
						   path.lastPathComponent, [self sizeTextForPath:path]];
		[storageRows addObject:[VFLUIKitFactory rowWithTitle:title
													control:[VFLUIKitFactory valueLabelWithText:value]]];
		diskIndex++;
	}
	UIButton *addDiskButton = [UIButton buttonWithType:UIButtonTypeSystem];
	[addDiskButton setTitle:@"＋ 添加磁盘" forState:UIControlStateNormal];
	addDiskButton.titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
	[addDiskButton addTarget:self action:@selector(addDiskTapped) forControlEvents:UIControlEventTouchUpInside];
	[storageRows addObject:addDiskButton];

	UILabel *diskNote = [[UILabel alloc] init];
	diskNote.text = @"磁盘镜像为稀疏文件；ISO 安装镜像作为只读盘排在其后。";
	diskNote.numberOfLines = 0;
	diskNote.font = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
	diskNote.textColor = UIColor.secondaryLabelColor;
	[storageRows addObject:diskNote];

	[self.stackView addArrangedSubview:[VFLUIKitFactory cardWithTitle:@"存储" rows:storageRows]];

	// 共享文件夹（virtiofs）：用文件选择器选 iPad 上的目录，guest 里 mount -t virtiofs 挂载。
	UIButton *shareButton = [UIButton buttonWithType:UIButtonTypeSystem];
	NSString *shareTitle = definition.sharedFolderName.length > 0
		? definition.sharedFolderName : @"选择文件夹…";
	[shareButton setTitle:shareTitle forState:UIControlStateNormal];
	shareButton.titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
	[shareButton addTarget:self action:@selector(chooseSharedFolderTapped)
			  forControlEvents:UIControlEventTouchUpInside];
	UIButton *clearShareButton = [UIButton buttonWithType:UIButtonTypeSystem];
	[clearShareButton setTitle:@"清除" forState:UIControlStateNormal];
	[clearShareButton addTarget:self action:@selector(clearSharedFolderTapped)
				 forControlEvents:UIControlEventTouchUpInside];
	UILabel *shareNote = [[UILabel alloc] init];
	shareNote.text = @"选中的目录通过 virtiofs 只读共享给客户机（tag: guest）。"
					  @"客户机内执行: mkdir -p /mnt/vfl && mount -t virtiofs guest /mnt/vfl";
	shareNote.numberOfLines = 0;
	shareNote.font = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
	shareNote.textColor = UIColor.secondaryLabelColor;
	[self.stackView addArrangedSubview:[VFLUIKitFactory cardWithTitle:@"共享文件夹" rows:@[
		[VFLUIKitFactory rowWithTitle:@"目录" control:shareButton],
		clearShareButton,
		[self gpuDriverButton],
		shareNote,
	]]];

	// 显示
	UIButton *displayButton = [UIButton buttonWithType:UIButtonTypeSystem];
	[displayButton setTitle:[NSString stringWithFormat:@"%lu 台", (unsigned long)definition.displayCount]
				   forState:UIControlStateNormal];
	displayButton.titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
	displayButton.showsMenuAsPrimaryAction = YES;
	displayButton.menu = [self displayMenu];

	UILabel *displayNote = [[UILabel alloc] init];
	displayNote.text = @"这里配置客户机的显示设备数量（下次启动生效）。"
					   @"画面分辨率由启动时的窗口尺寸决定，可在「显示 DPI」里调 UI 缩放。";
	displayNote.numberOfLines = 0;
	displayNote.font = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
	displayNote.textColor = UIColor.secondaryLabelColor;

	[self.stackView addArrangedSubview:[VFLUIKitFactory cardWithTitle:@"显示" rows:@[
		[VFLUIKitFactory rowWithTitle:@"显示设备" control:displayButton],
		displayNote,
	]]];

	// 网络
	UISwitch *network = [[UISwitch alloc] init];
	network.on = definition.networkEnabled;
	[network addTarget:self action:@selector(networkChanged:) forControlEvents:UIControlEventValueChanged];

	[self.stackView addArrangedSubview:[VFLUIKitFactory cardWithTitle:@"网络" rows:@[
		[VFLUIKitFactory rowWithTitle:@"NAT 网络" control:network],
		[VFLUIKitFactory rowWithTitle:@"MAC 地址" control:[self textFieldWithPlaceholder:@"52:54:00:12:34:56"
																				  text:definition.macAddress
																				action:@selector(macAddressChanged:)]],
	]]];

	// 启停
	BOOL active = [self isMachineActive];
	self.primaryButton = [UIButton buttonWithType:UIButtonTypeSystem];
	self.primaryButton.translatesAutoresizingMaskIntoConstraints = NO;
	[self.primaryButton setTitle:(active ? @"停止虚拟机" : @"启动虚拟机") forState:UIControlStateNormal];
	self.primaryButton.titleLabel.font = [UIFont systemFontOfSize:17.0 weight:UIFontWeightSemibold];
	[self.primaryButton setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
	self.primaryButton.backgroundColor = active ? UIColor.systemRedColor : self.view.tintColor;
	self.primaryButton.layer.cornerRadius = 12.0;
	[self.primaryButton addTarget:self action:@selector(startTapped) forControlEvents:UIControlEventTouchUpInside];
	[self.primaryButton.heightAnchor constraintEqualToConstant:50.0].active = YES;
	[self.stackView addArrangedSubview:self.primaryButton];

	if (active) {
		UIStackView *row = [[UIStackView alloc] init];
		row.axis = UILayoutConstraintAxisHorizontal;
		row.spacing = 12.0;
		row.distribution = UIStackViewDistributionFillEqually;

		UIButton *killButton = [UIButton buttonWithType:UIButtonTypeSystem];
		[killButton setTitle:@"强制关机" forState:UIControlStateNormal];
		[killButton setTitleColor:UIColor.systemRedColor forState:UIControlStateNormal];
		[killButton addTarget:self action:@selector(killTapped) forControlEvents:UIControlEventTouchUpInside];

		UIButton *consoleButton = [UIButton buttonWithType:UIButtonTypeSystem];
		[consoleButton setTitle:@"进入控制台" forState:UIControlStateNormal];
		[consoleButton addTarget:self action:@selector(enterConsoleTapped) forControlEvents:UIControlEventTouchUpInside];

		[row addArrangedSubview:killButton];
		[row addArrangedSubview:consoleButton];
		[self.stackView addArrangedSubview:row];
	}

	self.statusLabel = [[UILabel alloc] init];
	self.statusLabel.numberOfLines = 0;
	self.statusLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
	self.statusLabel.textColor = UIColor.secondaryLabelColor;
	self.statusLabel.text = self.statusMessage.length > 0 ? self.statusMessage : [self stateText];
	self.statusLabel.hidden = self.statusMessage.length == 0;  // 平时隐藏，减少视觉噪音
	[self.stackView addArrangedSubview:self.statusLabel];
}

#pragma mark - 控件构造

- (UIView *)blockRowWithTitle:(NSString *)title control:(UIView *)control valueLabel:(UILabel *)valueLabel {
	UIStackView *header = [[UIStackView alloc] init];
	header.axis = UILayoutConstraintAxisHorizontal;
	header.alignment = UIStackViewAlignmentCenter;
	header.spacing = 8.0;

	UILabel *label = [[UILabel alloc] init];
	label.text = title;
	label.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
	label.textColor = UIColor.labelColor;
	[header addArrangedSubview:label];

	UIView *spacer = [[UIView alloc] init];
	[spacer setContentHuggingPriority:UILayoutPriorityDefaultLow forAxis:UILayoutConstraintAxisHorizontal];
	[header addArrangedSubview:spacer];

	if (valueLabel != nil) {
		[header addArrangedSubview:valueLabel];
	}

	UIStackView *column = [[UIStackView alloc] initWithArrangedSubviews:@[ header, control ]];
	column.axis = UILayoutConstraintAxisVertical;
	column.spacing = 8.0;
	return column;
}

- (UITextField *)textFieldWithPlaceholder:(NSString *)placeholder text:(NSString *)text action:(SEL)action {
	UITextField *field = [[UITextField alloc] init];
	field.placeholder = placeholder;
	field.text = text;
	field.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
	field.textColor = UIColor.secondaryLabelColor;
	field.textAlignment = NSTextAlignmentRight;
	field.borderStyle = UITextBorderStyleNone;
	field.clearButtonMode = UITextFieldViewModeWhileEditing;
	field.returnKeyType = UIReturnKeyDone;
	field.autocorrectionType = UITextAutocorrectionTypeNo;
	field.autocapitalizationType = UITextAutocapitalizationTypeNone;
	[field addTarget:self action:action forControlEvents:UIControlEventEditingChanged];
	return field;
}

- (NSString *)sizeTextForPath:(NSString *)path {
	NSDictionary *attributes = [NSFileManager.defaultManager attributesOfItemAtPath:path error:NULL];
	unsigned long long size = [attributes[NSFileSize] unsignedLongLongValue];
	if (size == 0) {
		return @"不存在";
	}
	double gigabytes = (double)size / (1024.0 * 1024.0 * 1024.0);
	return [NSString stringWithFormat:@"%.0f GB", MAX(1.0, round(gigabytes))];
}

- (UIMenu *)displayMenu {
	__weak typeof(self) weakSelf = self;
	NSMutableArray<UIAction *> *actions = [NSMutableArray array];
	for (NSUInteger count = 1; count <= 4; count++) {
		UIAction *action = [UIAction actionWithTitle:[NSString stringWithFormat:@"%lu 台", (unsigned long)count]
											  image:nil
										 identifier:nil
											handler:^(__kindof UIAction *selected) {
			weakSelf.definition.displayCount = count;
			[weakSelf saveDefinition];
			[weakSelf rebuildContent];
		}];
		action.state = weakSelf.definition.displayCount == count ? UIMenuElementStateOn : UIMenuElementStateOff;
		[actions addObject:action];
	}
	return [UIMenu menuWithTitle:@"显示设备" children:actions];
}

- (UIView *)runningEntryCard {
	UILabel *status = [[UILabel alloc] init];
	status.text = self.statusMessage.length > 0 ? self.statusMessage : [self stateText];
	status.font = [UIFont preferredFontForTextStyle:UIFontTextStyleSubheadline];
	status.textColor = UIColor.secondaryLabelColor;
	status.numberOfLines = 0;
	[status setContentCompressionResistancePriority:UILayoutPriorityDefaultLow
											forAxis:UILayoutConstraintAxisHorizontal];

	UIButton *enterButton = [UIButton buttonWithType:UIButtonTypeSystem];
	[enterButton setTitle:@"进入控制台" forState:UIControlStateNormal];
	enterButton.titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
	[enterButton addTarget:self action:@selector(enterConsoleTapped) forControlEvents:UIControlEventTouchUpInside];
	[enterButton setContentHuggingPriority:UILayoutPriorityRequired
								   forAxis:UILayoutConstraintAxisHorizontal];

	UIStackView *row = [[UIStackView alloc] initWithArrangedSubviews:@[ status, enterButton ]];
	row.axis = UILayoutConstraintAxisHorizontal;
	row.alignment = UIStackViewAlignmentCenter;
	row.spacing = 12.0;

	return [VFLUIKitFactory cardWithTitle:@"虚拟机运行中" rows:@[ row ]];
}

#pragma mark - 设置变更

- (UIButton *)gpuDriverButton {
	UIButton *button = [UIButton buttonWithType:UIButtonTypeSystem];
	[button setTitle:@"安装 GPU 驱动（下次启动生效）" forState:UIControlStateNormal];
	button.titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
	[button addTarget:self action:@selector(installGpuDriverTapped)
		 forControlEvents:UIControlEventTouchUpInside];
	return button;
}

#pragma mark - 共享文件夹（virtiofs）

- (void)chooseSharedFolderTapped {
	// UTTypeFolder 让 picker 只选目录；asCopy:NO 保留原目录（bookmark 指向它）。
	UIDocumentPickerViewController *picker = [[UIDocumentPickerViewController alloc]
		initForOpeningContentTypes:@[ UTTypeFolder ] asCopy:NO];
	picker.delegate = self;
	picker.allowsMultipleSelection = NO;
	picker.modalPresentationStyle = UIModalPresentationFormSheet;
	[self presentViewController:picker animated:YES completion:nil];
}

- (void)clearSharedFolderTapped {
	self.definition.sharedFolderBookmark = nil;
	self.definition.sharedFolderPath = nil;
	self.definition.sharedFolderName = nil;
	[self saveDefinition];
	[self rebuildContent];  // 刷新卡片显示
}

/// 把设置里选的 GL 后端写进共享目录，guest 的 install.sh 会装到 /opt/vfl/etc/gpu.conf。
- (void)writeGPUConfigToSharedFolder {
	if (self.definition.sharedFolderPath.length == 0 &&
		self.definition.sharedFolderBookmark.length == 0) return;
	NSURL *url = self.definition.sharedFolderPath.length > 0
		? [NSURL fileURLWithPath:self.definition.sharedFolderPath isDirectory:YES]
		: [NSURL URLByResolvingBookmarkData:self.definition.sharedFolderBookmark options:0
						   relativeToURL:nil bookmarkDataIsStale:NULL error:NULL];
	NSString *backend = [NSUserDefaults.standardUserDefaults stringForKey:@"VFLGLBackend"] ?: @"angle";
	NSString *conf = [NSString stringWithFormat:@"GL_BACKEND=%@\n", backend];
	NSMutableArray *targets = [NSMutableArray array];
	if (url != nil) [targets addObject:url];
	[targets addObject:[NSURL fileURLWithPath:VFLSharedFolderFallbackPath() isDirectory:YES]];
	for (NSURL *target in targets) {
		NSURL *fileURL = [target URLByAppendingPathComponent:@"vfl-gpu.conf"];
		[conf writeToURL:fileURL atomically:YES encoding:NSUTF8StringEncoding error:NULL];
	}
}

/// 把 deb 自带的 guest 驱动载荷（bin/rpc/share）同步到用户选的共享目录。
/// 用户用文件选择器选的目录可以是任意文件夹（如 ipadbook），里面原本没有
/// bin/install.sh；不同步的话 guest 的 `sh /mnt/vfl/bin/install.sh` 必然失败。
/// 只覆盖同名文件，绝不删除用户的其他文件。
- (BOOL)stageGuestDriverToFolder:(NSURL *)folderURL error:(NSError **)error {
	NSString *source = VFLGuestPayloadDirectory();
	NSFileManager *fm = NSFileManager.defaultManager;
	// 同时写到 daemon 可访问的回退目录（独立 daemon 打不开 AppGroup 目录）
	NSString *fallback = VFLSharedFolderFallbackPath();
	NSArray *targets = folderURL.path ? @[ folderURL.path, fallback ] : @[ fallback ];
	for (NSString *target in targets) {
	for (NSString *sub in @[ @"bin", @"rpc", @"share" ]) {
		NSString *srcDir = [source stringByAppendingPathComponent:sub];
		if (![fm fileExistsAtPath:srcDir]) {
			continue;
		}
		NSString *dstDir = [target stringByAppendingPathComponent:sub];
		if (![fm createDirectoryAtPath:dstDir withIntermediateDirectories:YES
						   attributes:nil error:error]) {
			return NO;
		}
		NSDirectoryEnumerator *enumerator = [fm enumeratorAtPath:srcDir];
		NSString *relative = nil;
		while ((relative = [enumerator nextObject]) != nil) {
			NSString *srcFile = [srcDir stringByAppendingPathComponent:relative];
			NSString *dstFile = [dstDir stringByAppendingPathComponent:relative];
			BOOL isDir = NO;
			if ([fm fileExistsAtPath:srcFile isDirectory:&isDir] && isDir) {
				if (![fm createDirectoryAtPath:dstFile withIntermediateDirectories:YES
								   attributes:nil error:error]) {
					return NO;
				}
				continue;
			}
			if ([fm fileExistsAtPath:dstFile] &&
				![fm removeItemAtPath:dstFile error:error]) {
				return NO;
			}
			if (![fm copyItemAtPath:srcFile toPath:dstFile error:error]) {
				return NO;
			}
		}
	}
	}
	return YES;
}

- (void)installGpuDriverTapped {
	if (self.definition.sharedFolderPath.length == 0 &&
		self.definition.sharedFolderBookmark.length == 0) {
		[VFLUIKitFactory presentAlertOn:self title:@"未选择共享文件夹"
								 detail:@"请先用文件选择器选一个目录，再安装驱动。"];
		return;
	}
	NSURL *folderURL = self.definition.sharedFolderPath.length > 0
		? [NSURL fileURLWithPath:self.definition.sharedFolderPath isDirectory:YES]
		: [NSURL URLByResolvingBookmarkData:self.definition.sharedFolderBookmark
									 options:0 relativeToURL:nil
								 bookmarkDataIsStale:NULL error:NULL];
	if (folderURL == nil) {
		[VFLUIKitFactory presentAlertOn:self title:@"共享目录不可用"
								 detail:@"无法解析已选文件夹，请重新选择。"];
		return;
	}
	NSError *stageError = nil;
	if (![self stageGuestDriverToFolder:folderURL error:&stageError]) {
		[VFLUIKitFactory presentAlertOn:self title:@"驱动文件准备失败"
								 detail:stageError.localizedDescription ?: @"无法写入共享目录"];
		return;
	}
	[self writeGPUConfigToSharedFolder];
	// 兼容两种状态：guest 停在 login → 先自动登录；已登录 → 前面的登录串被 shell 忽略。
	// 整条链都要 root：挂载 virtiofs、写 /etc/systemd/system、systemctl enable。
	// 之前只在 mount 前加 sudo，mkdir 和 install.sh 以 test 身份跑会直接失败。
	NSString *script = @"\ntest\ntest1234\n"
					   @"echo test1234 | sudo -S sh -c '"
					   @"mkdir -p /mnt/vfl; "
					   @"mountpoint -q /mnt/vfl || mount -t virtiofs guest /mnt/vfl; "
					   @"sh /mnt/vfl/bin/install.sh --register'\n";
	NSData *data = [script dataUsingEncoding:NSUTF8StringEncoding];
	NSError *error = nil;
	VFLClient *client = [VFLClient connectWithError:&error];
	if (client == nil) {
		[VFLUIKitFactory presentAlertOn:self title:@"连接守护进程失败"
								 detail:error.localizedDescription ?: @"vfl daemon 未运行"];
		return;
	}
	[client sendRequest:@{
		VFLKeyCmd: VFLCommandInput,
		VFLKeyVM: self.definition.name ?: @"",
		VFLKeyData: [data base64EncodedStringWithOptions:0],
	} error:&error];
	[client close];
	[VFLUIKitFactory presentAlertOn:self title:@"已发送安装命令"
								 detail:@"已注册开机自启服务；下次启动会自动挂载共享目录并安装驱动。"];
}

- (void)documentPicker:(UIDocumentPickerViewController *)controller
	didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
	NSURL *folderURL = urls.firstObject;
	if (folderURL == nil) return;
	NSError *error = nil;
	// bookmark 持久化目录引用（VFL no-sandbox，不需要 security scope）。
	NSData *bookmark = [folderURL bookmarkDataWithOptions:0
						 includingResourceValuesForKeys:nil
										  relativeToURL:nil
												  error:&error];
	if (bookmark.length == 0) {
		[VFLUIKitFactory presentAlertOn:self title:@"选择共享文件夹失败"
								 detail:error.localizedDescription ?: @"无法保存目录引用"];
		return;
	}
	self.definition.sharedFolderBookmark = bookmark;
	self.definition.sharedFolderPath = folderURL.path;
	self.definition.sharedFolderName = folderURL.lastPathComponent ?: folderURL.path;
	[self saveDefinition];
	[self rebuildContent];
}

- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)controller {
	// 用户取消，什么都不做
}

- (void)saveDefinition {
	NSError *error = nil;
	if (![[[VFLVMStore alloc] init] saveDefinition:self.definition error:&error]) {
		[VFLUIKitFactory presentAlertOn:self title:@"保存失败"
								 detail:error.localizedDescription ?: @"定义写不进去"];
	}
}


- (void)kernelPathChanged:(UITextField *)sender {
	self.definition.kernelPath = sender.text;
	[self saveDefinition];
}

- (void)initrdPathChanged:(UITextField *)sender {
	self.definition.initrdPath = sender.text;
	[self saveDefinition];
}

- (void)commandLineChanged:(UITextField *)sender {
	self.definition.commandLine = sender.text;
	[self saveDefinition];
}

- (void)macAddressChanged:(UITextField *)sender {
	self.definition.macAddress = sender.text;
	[self saveDefinition];
}

- (void)networkChanged:(UISwitch *)sender {
	self.definition.networkEnabled = sender.isOn;
	[self saveDefinition];
}

- (void)displayModeChanged:(UISegmentedControl *)sender {
	self.definition.displayMode = sender.selectedSegmentIndex == 0 ? @"window" : @"fixed";
	[self saveDefinition];
}

- (void)cpuSliderChanged:(UISlider *)sender {
	NSUInteger cores = (NSUInteger)MAX(1.0, roundf(sender.value));
	sender.value = (float)cores;
	self.definition.cpuCount = cores;
	self.cpuValueLabel.text = [NSString stringWithFormat:@"%lu 核", (unsigned long)cores];
	[self saveDefinition];
}

- (void)memorySliderChanged:(UISlider *)sender {
	// 先按 512 对齐，再对最终 MB 值取下限（之前括号错把 /512 的结果取 MAX(512,..)，
	// 导致任何值都算成 512*512=262144 MB）。
	unsigned long long megabytes =
		(unsigned long long)MAX(512.0, roundf(sender.value / 512.0) * 512.0);
	sender.value = (float)megabytes;
	self.definition.memoryMB = megabytes;
	self.memoryValueLabel.text = [NSString stringWithFormat:@"%llu MB", megabytes];
	[self saveDefinition];
}

- (void)addDiskTapped {
	NSUInteger index = self.definition.diskPaths.count;
	NSString *fileName = [NSString stringWithFormat:@"%@-%lu.img", self.definition.name,
													   (unsigned long)index];
	NSString *path = [VFLDisksDirectory() stringByAppendingPathComponent:fileName];
	NSError *error = nil;
	[NSFileManager.defaultManager createDirectoryAtPath:VFLDisksDirectory()
						   withIntermediateDirectories:YES
											attributes:nil
												 error:NULL];
	if (![VFLVMStore createDiskImageAtPath:path sizeInGB:8 error:&error]) {
		[VFLUIKitFactory presentAlertOn:self title:@"添加磁盘失败"
								 detail:error.localizedDescription ?: @"镜像创建失败"];
		return;
	}
	self.definition.diskPaths = [self.definition.diskPaths arrayByAddingObject:path];
	[self saveDefinition];
	[self rebuildContent];
}

#pragma mark - 启停

- (void)startTapped {
	if ([self isMachineActive]) {
		[self sendCommand:@"shutdown" successMessage:@"正在请求关机…" extra:nil completion:nil];
		return;
	}

	// 启动前重新读定义：firstBoot 由服务端在成功启动后置 NO。
	VFLVMDefinition *latest = [[[VFLVMStore alloc] init] definitionNamed:self.vmName] ?: self.definition;
	NSInteger installImageIndex = [self installImageIndexInDefinition:latest];
	if (installImageIndex >= 0 && !latest.firstBoot) {
		[self confirmRemovingInstallImageAtIndex:installImageIndex definition:latest];
		return;
	}
	[self beginStart];
}

- (void)beginStart {
	NSString *name = self.vmName;
	// 启动时按窗口像素尺寸设 scanout（VMOI "WindowSizeAtStartup" 同款）：
	// 窗口点尺寸 × nativeScale 才是 guest 看到的像素，1:1 不糊。
	NSMutableDictionary *extra = [NSMutableDictionary dictionary];
	VFLVMDefinition *def = [[[VFLVMStore alloc] init] definitionNamed:name];
	BOOL followWindow = def != nil && ![def.displayMode isEqualToString:@"fixed"];
	UIWindow *window = self.view.window;
	if (followWindow && window != nil) {
		CGFloat scale = window.screen.nativeScale > 0 ? window.screen.nativeScale : 2.0;
		// 画面从 safeArea.top 开始（顶部是性能栏），传给 guest 的 scanout
		// 必须扣掉顶部安全区，否则 guest 像素比实际显示区域高，画面被缩放不是 1:1。
		CGFloat topInset = window.safeAreaInsets.top;
		CGSize px = CGSizeMake(window.bounds.size.width * scale,
							   (window.bounds.size.height - topInset) * scale);
		if (px.width >= 320 && px.height >= 320) {
			extra[VFLKeyDisplayWidth] = @((NSUInteger)px.width);
			extra[VFLKeyDisplayHeight] = @((NSUInteger)px.height);
		}
	}
	[self sendCommand:@"start" successMessage:@"正在启动…" extra:extra completion:^(BOOL ok) {
		if (ok && name.length > 0) {
			[self presentConsoleForVMNamed:name];
		}
	}];
}

/// 第一块盘是系统盘；安装镜像只可能是挂在后面的只读盘。
- (NSInteger)installImageIndexInDefinition:(VFLVMDefinition *)definition {
	NSArray<NSString *> *paths = definition.diskPaths;
	for (NSUInteger index = 1; index < paths.count; index++) {
		if ([paths[index] hasPrefix:VFLImagesDirectory()]) {
			return (NSInteger)index;
		}
	}
	return -1;
}

- (void)confirmRemovingInstallImageAtIndex:(NSInteger)index
								definition:(VFLVMDefinition *)definition {
	if (index < 0 || (NSUInteger)index >= definition.diskPaths.count) {
		return;
	}
	NSString *path = definition.diskPaths[(NSUInteger)index];
	NSString *message = [NSString stringWithFormat:
		@"这台虚拟机已经完成首次启动。若系统已安装好，安装镜像就不再需要了，要删除它吗？\n\n%@\n\n删除后无法恢复；选择「保留」则每次启动都会再问一次。",
		path.lastPathComponent];
	UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"安装已完成？"
																  message:message
														   preferredStyle:UIAlertControllerStyleAlert];
	__weak typeof(self) weakSelf = self;
	[alert addAction:[UIAlertAction actionWithTitle:@"删除镜像"
											  style:UIAlertActionStyleDestructive
											handler:^(UIAlertAction *action) {
		[weakSelf removeInstallImageAtIndex:index definition:definition];
		[weakSelf beginStart];
	}]];
	[alert addAction:[UIAlertAction actionWithTitle:@"保留"
											  style:UIAlertActionStyleCancel
											handler:^(UIAlertAction *action) {
		[weakSelf beginStart];
	}]];
	[self presentViewController:alert animated:YES completion:nil];
}

- (void)removeInstallImageAtIndex:(NSInteger)index definition:(VFLVMDefinition *)definition {
	if (index < 0 || (NSUInteger)index >= definition.diskPaths.count) {
		return;
	}
	NSString *path = definition.diskPaths[(NSUInteger)index];
	NSMutableArray<NSString *> *paths = [definition.diskPaths mutableCopy];
	[paths removeObjectAtIndex:(NSUInteger)index];

	NSMutableArray<NSNumber *> *readOnly = [NSMutableArray array];
	for (NSNumber *number in definition.readOnlyDisks) {
		NSInteger value = number.integerValue;
		if (value == index) {
			continue;
		}
		if (value > index) {
			value -= 1;
		}
		[readOnly addObject:@(value)];
	}
	definition.diskPaths = paths;
	definition.readOnlyDisks = readOnly;
	self.definition = definition;
	[self saveDefinition];

	// 只删导入目录里的镜像，避免误删用户自己放在别处的盘。
	if ([path hasPrefix:VFLImagesDirectory()]) {
		[NSFileManager.defaultManager removeItemAtPath:path error:NULL];
	}
	self.statusMessage = @"已删除安装镜像";
	[self rebuildContent];
}

- (void)killTapped {
	[self sendCommand:@"kill" successMessage:@"已强制关机" extra:nil completion:nil];
}

- (void)enterConsoleTapped {
	if (self.vmName.length > 0) {
		[self presentConsoleForVMNamed:self.vmName];
	}
}

- (void)sendCommand:(NSString *)command
	  successMessage:(NSString *)successMessage
			   extra:(nullable NSDictionary *)extra
		  completion:(void (^)(BOOL ok))completion {
	NSString *name = self.vmName;
	if (name.length == 0) {
		return;
	}
	if (self.commandInFlight) {
		return;
	}
	self.commandInFlight = YES;
	self.primaryButton.enabled = NO;
	self.statusLabel.text = @"正在处理…";
	dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
		NSError *error = nil;
		VFLClient *client = [VFLClient connectWithError:&error];
		if (client == nil) {
			dispatch_async(dispatch_get_main_queue(), ^{
				self.commandInFlight = NO;
				self.primaryButton.enabled = YES;
				[VFLUIKitFactory presentAlertOn:self title:@"连不上守护进程"
										 detail:@"请确认 VFL 已正确安装并重启过设备。"];
				if (completion != nil) {
					completion(NO);
				}
			});
			return;
		}
		NSMutableDictionary *request = [(@{ VFLKeyCmd: command, VFLKeyVM: name }) mutableCopy];
		if (extra.count > 0) {
			[request addEntriesFromDictionary:extra];
		}
		NSDictionary *response = [client sendRequest:request error:&error];
		[client close];
		BOOL ok = [response[@"ok"] boolValue];
		dispatch_async(dispatch_get_main_queue(), ^{
			self.commandInFlight = NO;
			self.primaryButton.enabled = YES;
			if (!ok) {
				NSString *detail = response[@"error"] ?: error.localizedDescription ?: @"命令失败";
				[VFLUIKitFactory presentAlertOn:self title:@"操作失败" detail:detail];
				self.statusLabel.text = detail;
			} else {
				self.statusMessage = successMessage;
				self.statusLabel.text = successMessage;
				[self refreshState];
			}
			if (completion != nil) {
				completion(ok);
			}
		});
	});
}

- (void)presentConsoleForVMNamed:(NSString *)name {
	if ([self.navigationController.topViewController isKindOfClass:VFLFullScreenViewController.class]) {
		return;
	}
	if ([self.presentedViewController isKindOfClass:VFLFullScreenViewController.class]) {
		return;
	}
	VFLFullScreenViewController *controller =
		[[VFLFullScreenViewController alloc] initWithVMName:name
												displayCount:self.definition.displayCount];
	__weak typeof(self) weakSelf = self;
	controller.dismissHandler = ^{
		[weakSelf refreshState];
	};
	if (self.navigationController != nil) {
		[self.navigationController pushViewController:controller animated:YES];
	} else {
		[self presentViewController:controller animated:YES completion:nil];
	}
}

@end
