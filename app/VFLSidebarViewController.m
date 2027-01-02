// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLSidebarViewController.h"

#import "VFLCreateMachineViewController.h"
#import "VFLClient.h"
#import "VFLDistroIcon.h"
#import "VFLSettingsViewController.h"
#import "VFLVMDefinition.h"

static NSString *const VFLSidebarCellIdentifier = @"VFLSidebarCellIdentifier";

/// 侧栏单元格：图标 + 名称 + 资源摘要 + 状态胶囊。
@interface VFLSidebarCell : UITableViewCell
@property (nonatomic, strong) UIImageView *iconView;
@property (nonatomic, strong) UILabel *nameLabel;
@property (nonatomic, strong) UILabel *detailLabel;
@property (nonatomic, strong) UILabel *statePill;
@end

@implementation VFLSidebarCell

- (instancetype)initWithStyle:(UITableViewCellStyle)style reuseIdentifier:(NSString *)reuseIdentifier {
	self = [super initWithStyle:style reuseIdentifier:reuseIdentifier];
	if (self) {
		self.selectionStyle = UITableViewCellSelectionStyleDefault;
		_iconView = [[UIImageView alloc] init];
		_iconView.translatesAutoresizingMaskIntoConstraints = NO;
		_iconView.contentMode = UIViewContentModeScaleAspectFit;
		_iconView.backgroundColor = UIColor.tertiarySystemFillColor;
		_iconView.layer.cornerRadius = 10.0;
		_iconView.layer.cornerCurve = kCACornerCurveContinuous;
		_iconView.clipsToBounds = YES;

		_nameLabel = [[UILabel alloc] init];
		_nameLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleHeadline];
		_nameLabel.textColor = UIColor.labelColor;
		_nameLabel.lineBreakMode = NSLineBreakByTruncatingTail;

		_detailLabel = [[UILabel alloc] init];
		_detailLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
		_detailLabel.textColor = UIColor.secondaryLabelColor;
		_detailLabel.lineBreakMode = NSLineBreakByTruncatingTail;

		_statePill = [[UILabel alloc] init];
		_statePill.translatesAutoresizingMaskIntoConstraints = NO;
		_statePill.font = [UIFont systemFontOfSize:11.0 weight:UIFontWeightSemibold];
		_statePill.textAlignment = NSTextAlignmentCenter;
		_statePill.layer.cornerRadius = 10.0;
		_statePill.layer.cornerCurve = kCACornerCurveContinuous;
		_statePill.clipsToBounds = YES;

		UIStackView *textStack = [[UIStackView alloc] initWithArrangedSubviews:@[ _nameLabel, _detailLabel ]];
		textStack.axis = UILayoutConstraintAxisVertical;
		textStack.spacing = 2.0;
		textStack.translatesAutoresizingMaskIntoConstraints = NO;

		UIStackView *row = [[UIStackView alloc] initWithArrangedSubviews:@[ _iconView, textStack, _statePill ]];
		row.axis = UILayoutConstraintAxisHorizontal;
		row.alignment = UIStackViewAlignmentCenter;
		row.spacing = 12.0;
		row.translatesAutoresizingMaskIntoConstraints = NO;
		[self.contentView addSubview:row];

		[NSLayoutConstraint activateConstraints:@[
			[row.leadingAnchor constraintEqualToAnchor:self.contentView.leadingAnchor constant:16.0],
			[row.trailingAnchor constraintEqualToAnchor:self.contentView.trailingAnchor constant:-16.0],
			[row.topAnchor constraintEqualToAnchor:self.contentView.topAnchor constant:10.0],
			[row.bottomAnchor constraintEqualToAnchor:self.contentView.bottomAnchor constant:-10.0],
			[_iconView.widthAnchor constraintEqualToConstant:40.0],
			[_iconView.heightAnchor constraintEqualToConstant:40.0],
			[_statePill.widthAnchor constraintGreaterThanOrEqualToConstant:56.0],
			[_statePill.heightAnchor constraintEqualToConstant:20.0],
		]];
		[textStack setContentHuggingPriority:UILayoutPriorityDefaultLow forAxis:UILayoutConstraintAxisHorizontal];
		[_statePill setContentHuggingPriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
	}
	return self;
}

@end

@interface VFLSidebarViewController ()

@property (nonatomic, strong) NSArray<VFLVMDefinition *> *machines;
@property (nonatomic, copy) NSDictionary<NSString *, NSString *> *states;
/// 侧栏在屏幕上时定期刷新状态；否则只有手动下拉/进出页面才更新。
@property (nonatomic, strong, nullable) NSTimer *refreshTimer;
/// 列表还没 reload 时先记下要选的行，等 reloadMachines 后补选。
@property (nonatomic, assign) NSUInteger pendingSelectionIndex;

@end

@implementation VFLSidebarViewController

- (instancetype)init {
	self = [self initWithStyle:UITableViewStyleInsetGrouped];
	if (self) {
		_pendingSelectionIndex = NSNotFound;
	}
	return self;
}

- (void)viewDidLoad {
	[super viewDidLoad];

	self.title = @"虚拟机";
	self.machines = @[];
	self.states = @{};

	self.tableView.rowHeight = 64.0;
	self.tableView.separatorStyle = UITableViewCellSeparatorStyleNone;
	self.tableView.keyboardDismissMode = UIScrollViewKeyboardDismissModeOnDrag;

	UIRefreshControl *refreshControl = [[UIRefreshControl alloc] init];
	[refreshControl addTarget:self
					   action:@selector(reloadMachines)
			 forControlEvents:UIControlEventValueChanged];
	self.refreshControl = refreshControl;

	UIBarButtonItem *addItem =
		[[UIBarButtonItem alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemAdd
													  target:self
													  action:@selector(addTapped)];
	UIBarButtonItem *settingsItem =
		[[UIBarButtonItem alloc] initWithImage:[UIImage systemImageNamed:@"gearshape"]
										 style:UIBarButtonItemStylePlain
										target:self
										action:@selector(settingsTapped)];
	self.navigationItem.rightBarButtonItems = @[ addItem, settingsItem ];
}

- (void)viewWillAppear:(BOOL)animated {
	[super viewWillAppear:animated];
	[self reloadMachines];
	// 从后台回来时立刻刷新一次：定时器在后台不走，回来会看到旧状态。
	[[NSNotificationCenter defaultCenter] addObserver:self
											 selector:@selector(reloadMachines)
												 name:UIApplicationDidBecomeActiveNotification
											   object:nil];
	[self startRefreshTimer];
}

- (void)viewWillDisappear:(BOOL)animated {
	[super viewWillDisappear:animated];
	[[NSNotificationCenter defaultCenter] removeObserver:self
													name:UIApplicationDidBecomeActiveNotification
												  object:nil];
	[self stopRefreshTimer];
}

- (void)startRefreshTimer {
	if (self.refreshTimer != nil) {
		return;
	}
	__weak typeof(self) weakSelf = self;
	self.refreshTimer = [NSTimer scheduledTimerWithTimeInterval:2.0
													   repeats:YES
														 block:^(NSTimer *timer) {
		[weakSelf reloadMachines];
	}];
}

- (void)stopRefreshTimer {
	[self.refreshTimer invalidate];
	self.refreshTimer = nil;
}

- (void)settingsTapped {
	VFLSettingsViewController *settings = [[VFLSettingsViewController alloc] init];
	UINavigationController *navigationController =
		[[UINavigationController alloc] initWithRootViewController:settings];
	navigationController.modalPresentationStyle = UIModalPresentationFormSheet;
	[self presentViewController:navigationController animated:YES completion:nil];
}

- (void)selectMachineAtIndex:(NSUInteger)index {
	[self loadViewIfNeeded];
	if (index >= self.machines.count) {
		// 分栏初始化早于 viewWillAppear 的 reloadMachines：先排队，数据到了再选。
		self.pendingSelectionIndex = index;
		return;
	}
	self.pendingSelectionIndex = NSNotFound;
	[self.tableView selectRowAtIndexPath:[NSIndexPath indexPathForRow:(NSInteger)index inSection:0]
								animated:NO
						  scrollPosition:UITableViewScrollPositionNone];
}

#pragma mark - 数据

- (void)reloadMachines {
	VFLVMStore *store = [[VFLVMStore alloc] init];
	self.machines = [store definitions];
	[self.tableView reloadData];

	// 数据到位后补选排队的初始行（例如分栏首次加载时的第 0 台）。
	if (self.pendingSelectionIndex != NSNotFound && self.machines.count > 0) {
		NSUInteger index = MIN(self.pendingSelectionIndex, self.machines.count - 1);
		self.pendingSelectionIndex = NSNotFound;
		[self.tableView selectRowAtIndexPath:[NSIndexPath indexPathForRow:(NSInteger)index inSection:0]
									animated:NO
							  scrollPosition:UITableViewScrollPositionNone];
	}

	dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
		NSError *error = nil;
		VFLClient *client = [VFLClient connectWithError:&error];
		if (client == nil) {
			dispatch_async(dispatch_get_main_queue(), ^{
				[self.refreshControl endRefreshing];
			});
			return;
		}
		NSDictionary *response = [client sendRequestWithCommand:@"list" vm:nil error:&error];
		[client close];
		if (![response[@"ok"] boolValue]) {
			dispatch_async(dispatch_get_main_queue(), ^{
				[self.refreshControl endRefreshing];
			});
			return;
		}
		NSMutableDictionary<NSString *, NSString *> *states = [NSMutableDictionary dictionary];
		for (NSDictionary *item in response[@"vms"]) {
			if ([item isKindOfClass:NSDictionary.class] && item[@"name"] != nil) {
				states[item[@"name"]] = item[@"state"] ?: @"stopped";
			}
		}
		dispatch_async(dispatch_get_main_queue(), ^{
			self.states = states;
			[self.tableView reloadData];
			[self.refreshControl endRefreshing];
		});
	});
}

- (NSString *)stateForMachine:(VFLVMDefinition *)machine {
	return self.states[machine.name] ?: @"stopped";
}

- (NSString *)stateText:(NSString *)state {
	if ([state isEqualToString:@"running"]) {
		return @"运行中";
	}
	if ([state isEqualToString:@"starting"]) {
		return @"启动中";
	}
	if ([state isEqualToString:@"stopping"]) {
		return @"关机中";
	}
	if ([state isEqualToString:@"error"]) {
		return @"出错";
	}
	return @"已停止";
}

#pragma mark - 新建

- (void)addTapped {
	NSString *suggestedName =
		[NSString stringWithFormat:@"虚拟机 %lu", (unsigned long)self.machines.count + 1];
	VFLCreateMachineViewController *creator =
		[[VFLCreateMachineViewController alloc] initWithSuggestedName:suggestedName];

	__weak typeof(self) weakSelf = self;
	creator.completion = ^(NSString *name) {
		[weakSelf reloadMachines];
		NSUInteger index = [weakSelf.machines indexOfObjectPassingTest:
			^BOOL(VFLVMDefinition *definition, NSUInteger idx, BOOL *stop) {
				return [definition.name isEqualToString:name];
			}];
		if (index == NSNotFound) {
			return;
		}
		[weakSelf selectMachineAtIndex:index];
		[weakSelf.selectionDelegate sidebarViewController:weakSelf didSelectVMNamed:name];
	};

	UINavigationController *navigationController =
		[[UINavigationController alloc] initWithRootViewController:creator];
	navigationController.modalPresentationStyle = UIModalPresentationFormSheet;
	[self presentViewController:navigationController animated:YES completion:nil];
}

#pragma mark - UITableViewDataSource

- (NSInteger)tableView:(UITableView *)tableView numberOfRowsInSection:(NSInteger)section {
	return (NSInteger)self.machines.count;
}

- (UITableViewCell *)tableView:(UITableView *)tableView cellForRowAtIndexPath:(NSIndexPath *)indexPath {
	VFLSidebarCell *cell = [tableView dequeueReusableCellWithIdentifier:VFLSidebarCellIdentifier];
	if (cell == nil) {
		cell = [[VFLSidebarCell alloc] initWithStyle:UITableViewCellStyleDefault
									   reuseIdentifier:VFLSidebarCellIdentifier];
	}

	VFLVMDefinition *machine = self.machines[(NSUInteger)indexPath.row];
	NSString *state = [self stateForMachine:machine];
	cell.nameLabel.text = machine.name;
	cell.detailLabel.text = [NSString stringWithFormat:@"%llu MB 内存 · %lu vCPU",
							 machine.memoryMB, (unsigned long)machine.cpuCount];
	cell.iconView.image = [VFLDistroIcon thumbnailForIdentifier:machine.distroIdentifier size:28.0];

	UIColor *color = [state isEqualToString:@"running"] ? UIColor.systemGreenColor
		: [state isEqualToString:@"starting"] ? UIColor.systemOrangeColor
		: [state isEqualToString:@"error"] ? UIColor.systemRedColor
		: UIColor.secondaryLabelColor;
	cell.statePill.text = [self stateText:state];
	cell.statePill.textColor = color;
	cell.statePill.backgroundColor = [color colorWithAlphaComponent:0.14];
	return cell;
}

#pragma mark - UITableViewDelegate

- (void)tableView:(UITableView *)tableView didSelectRowAtIndexPath:(NSIndexPath *)indexPath {
	VFLVMDefinition *machine = self.machines[(NSUInteger)indexPath.row];
	[self.selectionDelegate sidebarViewController:self didSelectVMNamed:machine.name];
}

#pragma mark - 左滑删除

- (UISwipeActionsConfiguration *)tableView:(UITableView *)tableView
	trailingSwipeActionsConfigurationForRowAtIndexPath:(NSIndexPath *)indexPath {
	UIContextualAction *deleteAction =
		[UIContextualAction contextualActionWithStyle:UIContextualActionStyleDestructive
												title:@"删除"
											  handler:^(UIContextualAction *action,
														UIView *sourceView,
														void (^completionHandler)(BOOL)) {
		completionHandler(YES);
		dispatch_async(dispatch_get_main_queue(), ^{
			[self confirmDeleteAtIndex:(NSUInteger)indexPath.row];
		});
	}];
	deleteAction.image = [UIImage systemImageNamed:@"trash"];
	return [UISwipeActionsConfiguration configurationWithActions:@[ deleteAction ]];
}

- (void)confirmDeleteAtIndex:(NSUInteger)index {
	if (index >= self.machines.count) {
		return;
	}
	VFLVMDefinition *machine = self.machines[index];
	if (![[self stateForMachine:machine] isEqualToString:@"stopped"]) {
		UIAlertController *alert =
			[UIAlertController alertControllerWithTitle:@"虚拟机还在运行"
												message:[NSString stringWithFormat:@"「%@」先关机再删除。", machine.name]
										 preferredStyle:UIAlertControllerStyleAlert];
		[alert addAction:[UIAlertAction actionWithTitle:@"好" style:UIAlertActionStyleDefault handler:nil]];
		[self presentViewController:alert animated:YES completion:nil];
		return;
	}

	UIAlertController *alert =
		[UIAlertController alertControllerWithTitle:@"删除虚拟机"
											message:[NSString stringWithFormat:
													 @"「%@」以及它自己创建的磁盘镜像都会被永久删除，无法恢复。",
													 machine.name]
									 preferredStyle:UIAlertControllerStyleAlert];
	__weak typeof(self) weakSelf = self;
	[alert addAction:[UIAlertAction actionWithTitle:@"删除"
											  style:UIAlertActionStyleDestructive
											handler:^(UIAlertAction *action) {
		[weakSelf deleteMachineAtIndex:index];
	}]];
	[alert addAction:[UIAlertAction actionWithTitle:@"取消"
											  style:UIAlertActionStyleCancel
											handler:nil]];
	[self presentViewController:alert animated:YES completion:nil];
}

- (void)deleteMachineAtIndex:(NSUInteger)index {
	if (index >= self.machines.count) {
		return;
	}
	VFLVMDefinition *machine = self.machines[index];
	BOOL wasSelected = self.tableView.indexPathForSelectedRow != nil &&
		self.tableView.indexPathForSelectedRow.row == (NSInteger)index;

	VFLVMStore *store = [[VFLVMStore alloc] init];
	NSError *error = nil;
	if (![store deleteDefinitionNamed:machine.name error:&error]) {
		UIAlertController *alert =
			[UIAlertController alertControllerWithTitle:@"删除失败"
												message:error.localizedDescription ?: @"定义文件删不掉。"
										 preferredStyle:UIAlertControllerStyleAlert];
		[alert addAction:[UIAlertAction actionWithTitle:@"好" style:UIAlertActionStyleDefault handler:nil]];
		[self presentViewController:alert animated:YES completion:nil];
		return;
	}
	for (NSString *path in machine.diskPaths) {
		// 只删自己目录里的镜像，用户指定的外部路径不动。
		if ([path hasPrefix:VFLDisksDirectory()]) {
			[NSFileManager.defaultManager removeItemAtPath:path error:NULL];
		}
	}

	self.machines = [store definitions];
	[self.tableView deleteRowsAtIndexPaths:@[ [NSIndexPath indexPathForRow:(NSInteger)index inSection:0] ]
						  withRowAnimation:UITableViewRowAnimationAutomatic];

	if (self.machines.count == 0) {
		[self.selectionDelegate sidebarViewController:self didSelectVMNamed:nil];
		return;
	}
	if (!wasSelected) {
		return;
	}
	NSUInteger target = MIN(index, self.machines.count - 1);
	[self.tableView selectRowAtIndexPath:[NSIndexPath indexPathForRow:(NSInteger)target inSection:0]
								animated:NO
						  scrollPosition:UITableViewScrollPositionNone];
	[self.selectionDelegate sidebarViewController:self
								 didSelectVMNamed:self.machines[target].name];
}

@end
