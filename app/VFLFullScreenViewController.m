// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLFullScreenViewController.h"

#import <math.h>
#import <GameController/GameController.h>

#import "VFLClient.h"
#import "VFLControlBar.h"
#import "VFLDisplayView.h"
#import "VFLHostService.h"
#import "VFLFrameImageView.h"
#import "VFLSurfaceView.h"
#import "VFLInputOverlayView.h"
#import "VFLDpiSetupViewController.h"
#import "VFLHIDInput.h"
#import "VFLKeyInputView.h"
#import "VFLTerminalEmulator.h"
#import "VFLTerminalView.h"
#import "VFLVMDefinition.h"
#import "VFLHostStats.h"

@interface VFLFullScreenViewController ()

@property (nonatomic, copy) NSString *vmName;
@property (nonatomic, assign) NSUInteger displayCount;
@property (nonatomic, assign) NSUInteger currentDisplay;

@property (nonatomic, strong) VFLClient *client;
@property (nonatomic, strong) VFLTerminalEmulator *emulator;
@property (nonatomic, strong) VFLTerminalView *terminalView;
@property (nonatomic, strong) VFLKeyInputView *keyInputView;
/// 顶栏性能数据刷新定时器（每 2 秒）。
@property (nonatomic, strong, nullable) NSTimer *statsTimer;
@property (nonatomic, strong) VFLControlBar *controlBar;
@property (nonatomic, strong) UILabel *hudLabel;
@property (nonatomic, strong) UIView *hudContainer;

/// App 内托管时才有画面；daemon 模式下为 nil，界面保持串口控制台。
@property (nonatomic, strong, nullable) VFLDisplayView *displayView;
@property (nonatomic, strong, nullable) VFLFrameImageView *frameView;
/// host 渲染器直显（IOSurface → Metal）；优先于 guest 抓帧。
@property (nonatomic, strong, nullable) VFLSurfaceView *surfaceView;
/// 独立透明输入层（铺满最上层），负责触控板/触屏 → 客户机 HID。
@property (nonatomic, strong, nullable) VFLInputOverlayView *inputOverlay;
@property (nonatomic, assign) BOOL displayActive;
/// 用户主动切到画面时为 YES：此时新 console 输出不会再自动抢回终端。
@property (nonatomic, assign) BOOL displayPinnedByUser;
@property (nonatomic, assign) NSUInteger displayAttempts;

@property (nonatomic, copy) NSString *state;
@property (nonatomic, assign) BOOL connected;
@property (nonatomic, assign) BOOL restoredBars;
/// 每次发起连接递增；页面退出后用来作废在途连接的回调，防止 socket 复活。
@property (nonatomic, assign) NSUInteger connectionGeneration;
/// 控制台事件计数，用来判断终端到底有没有收到数据（只在头几条与每 200 条打一次日志）。
@property (nonatomic, assign) NSUInteger consoleEventCount;
@property (nonatomic, assign) unsigned long long consoleByteCount;

@end

@implementation VFLFullScreenViewController

- (instancetype)initWithVMName:(NSString *)name displayCount:(NSUInteger)displayCount {
	self = [super initWithNibName:nil bundle:nil];
	if (self) {
		_vmName = [name copy];
		_displayCount = MAX(1, displayCount);
		_currentDisplay = 1;
		_state = @"unknown";
	}
	return self;
}

- (void)viewDidLoad {
	[super viewDidLoad];

	self.view.backgroundColor = UIColor.blackColor;

	self.emulator = [[VFLTerminalEmulator alloc] init];

	self.terminalView = [[VFLTerminalView alloc] initWithFrame:CGRectZero];
	self.terminalView.translatesAutoresizingMaskIntoConstraints = NO;
	self.terminalView.emulator = self.emulator;
	[self.view addSubview:self.terminalView];

	self.keyInputView = [[VFLKeyInputView alloc] initWithFrame:CGRectZero];
	self.keyInputView.translatesAutoresizingMaskIntoConstraints = NO;
	__weak typeof(self) weakSelf = self;
	self.keyInputView.sendHandler = ^(NSData *data) {
		[weakSelf.client sendConsoleInput:data];
	};
	// 图形安装器（framebuffer）只吃 HID：按键同时转发给客户机的 USB 键盘。
	self.keyInputView.hidHandler = ^(uint16_t usage, BOOL pressed) {
		VFLHIDInput *hid = [[VFLHostService shared] hidInputForVMNamed:weakSelf.vmName];
		[hid sendKeyUsage:usage pressed:pressed];
	};
	[self.view addSubview:self.keyInputView];

	self.controlBar = [[VFLControlBar alloc] initWithKeyboardHandler:^{
		[weakSelf toggleSoftwareKeyboard];
	}];
	[self.view addSubview:self.controlBar];

	// 顶部性能栏：占满顶部 safeArea（台前调度标题栏那块空间），显示宿主机
	// CPU/内存/电池/温度。不拦截触控（userInteractionEnabled=NO）。
	self.hudContainer = [[UIView alloc] init];
	self.hudContainer.translatesAutoresizingMaskIntoConstraints = NO;
	self.hudContainer.backgroundColor = [UIColor colorWithWhite:0.0 alpha:0.72];
	self.hudContainer.layer.cornerRadius = 0.0;
	self.hudContainer.userInteractionEnabled = NO;
	[self.view addSubview:self.hudContainer];

	self.hudLabel = [[UILabel alloc] init];
	self.hudLabel.translatesAutoresizingMaskIntoConstraints = NO;
	self.hudLabel.font = [UIFont monospacedSystemFontOfSize:11.0 weight:UIFontWeightMedium];
	self.hudLabel.textColor = UIColor.whiteColor;
	self.hudLabel.textAlignment = NSTextAlignmentCenter;
	NSUInteger fps = VFLGuestFrameRate();
	self.hudLabel.text = [VFLHostStats statusLineWithGPU:@"virtio-gpu 2D(软渲染)" fps:fps];
	[self.hudContainer addSubview:self.hudLabel];

	self.inputOverlay = [[VFLInputOverlayView alloc] initWithFrame:CGRectZero];
	self.inputOverlay.translatesAutoresizingMaskIntoConstraints = NO;
	self.inputOverlay.inputEnabled = NO;
	[self.view addSubview:self.inputOverlay];

	[NSLayoutConstraint activateConstraints:@[
		[self.terminalView.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor
													constant:0.0],
		[self.terminalView.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
		[self.terminalView.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
		[self.terminalView.bottomAnchor constraintEqualToAnchor:self.keyInputView.topAnchor],

		[self.keyInputView.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
		[self.keyInputView.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
		[self.keyInputView.bottomAnchor constraintEqualToAnchor:self.view.keyboardLayoutGuide.topAnchor],
		// 按键条已移到软键盘 accessory（只在软键盘唤起时出现），这里只留
		// 一个 0 高度的视图当第一响应者（硬件键盘输入）。
		[self.keyInputView.heightAnchor constraintEqualToConstant:0.0],

		[self.hudContainer.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
		[self.hudContainer.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
		[self.hudContainer.topAnchor constraintEqualToAnchor:self.view.topAnchor],
		[self.hudContainer.bottomAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],
		[self.hudLabel.topAnchor constraintEqualToAnchor:self.hudContainer.topAnchor constant:2.0],
		[self.hudLabel.bottomAnchor constraintEqualToAnchor:self.hudContainer.bottomAnchor constant:-2.0],
		[self.hudLabel.leadingAnchor constraintEqualToAnchor:self.hudContainer.leadingAnchor constant:8.0],
		[self.hudLabel.trailingAnchor constraintEqualToAnchor:self.hudContainer.trailingAnchor constant:-8.0],

		// overlay 与画面视图同区域（safeArea.top+36 到 keyInputView.top），
		// 这样触控板/触屏坐标与画面像素一一对应，光标不会偏上 36pt。
		[self.inputOverlay.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],
		[self.inputOverlay.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
		[self.inputOverlay.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
		[self.inputOverlay.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],
	]];

	UITapGestureRecognizer *tap =
		[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(focusKeyboard)];
	[self.terminalView addGestureRecognizer:tap];

	self.controlBar.menu = [self buildControlMenu];
	// 控制条设置（设置页可调，持久化）。
	if ([NSUserDefaults.standardUserDefaults objectForKey:@"VFLControlBarCorner"] != nil) {
		self.controlBar.corner = (VFLControlBarCorner)
			[NSUserDefaults.standardUserDefaults integerForKey:@"VFLControlBarCorner"];
	}
	if ([NSUserDefaults.standardUserDefaults objectForKey:@"VFLControlBarOpacity"] != nil) {
		self.controlBar.barOpacity =
			[NSUserDefaults.standardUserDefaults doubleForKey:@"VFLControlBarOpacity"];
	}
	// 外接键盘连接时隐藏键盘按钮，HUD 收成圆形三点按钮（参考 VMOI）。
	self.controlBar.keyboardButtonVisible = (GCKeyboard.coalescedKeyboard == nil);
	[[NSNotificationCenter defaultCenter] addObserver:self
		selector:@selector(externalKeyboardChanged:)
			name:GCKeyboardDidConnectNotification object:nil];
	[[NSNotificationCenter defaultCenter] addObserver:self
		selector:@selector(externalKeyboardChanged:)
			name:GCKeyboardDidDisconnectNotification object:nil];
	// SpringBoard 崩溃/重启（安全模式）后 App 可能丢第一响应者，回到前台时重新聚焦。
	[[NSNotificationCenter defaultCenter] addObserver:self
		selector:@selector(appDidBecomeActive:)
			name:UIApplicationDidBecomeActiveNotification object:nil];
}

- (void)appDidBecomeActive:(NSNotification *)note {
	dispatch_async(dispatch_get_main_queue(), ^{
		[self.keyInputView focus];
	});
}

- (void)externalKeyboardChanged:(NSNotification *)note {
	dispatch_async(dispatch_get_main_queue(), ^{
		self.controlBar.keyboardButtonVisible = (GCKeyboard.coalescedKeyboard == nil);
	});
}

- (void)viewWillAppear:(BOOL)animated {
	[super viewWillAppear:animated];
	self.restoredBars = NO;
	[self.navigationController setNavigationBarHidden:YES animated:animated];
	UISplitViewController *split = self.splitViewController;
	if (split != nil) {
		split.preferredDisplayMode = UISplitViewControllerDisplayModeSecondaryOnly;
	}
	[self setNeedsStatusBarAppearanceUpdate];
}

- (void)viewDidLayoutSubviews {
	[super viewDidLayoutSubviews];
	static BOOL loggedInsets;
	if (!loggedInsets) {
		loggedInsets = YES;
		NSLog(@"[VFL] 窗口 bounds=%@ safeArea=%@ overlay=%@",
			  NSStringFromCGRect(self.view.bounds),
			  NSStringFromUIEdgeInsets(self.view.safeAreaInsets),
			  NSStringFromCGRect(self.inputOverlay.frame));
	}
}

- (void)viewDidAppear:(BOOL)animated {
	[super viewDidAppear:animated];
	// viewWillAppear 时 view 还没进 window，异步连接回调会误判并放弃首次连接。
	[self connect];
	[self prepareDisplayIfPossible];
	[self scheduleDisplayPreparation];
	[self.keyInputView focus];
	// 顶栏性能数据定时刷新。
	if (self.statsTimer == nil) {
		self.statsTimer = [NSTimer scheduledTimerWithTimeInterval:2.0
			target:self selector:@selector(refreshStats:) userInfo:nil repeats:YES];
	}
	[self refreshStats:nil];
}

- (void)refreshStats:(NSTimer *)timer {
	NSUInteger fps = VFLGuestFrameRate();
	BOOL hostFrames = (self.surfaceView != nil && self.surfaceView.hasReceivedFrame) ||
		(self.frameView != nil && self.frameView.hasReceivedFrame);
	NSString *gpu = hostFrames ? @"host 渲染器(zink→MoltenVK)" : @"virtio-gpu 2D(软渲染)";
	self.hudLabel.text = [VFLHostStats statusLineWithGPU:gpu fps:fps];
}

- (void)viewWillDisappear:(BOOL)animated {
	[super viewWillDisappear:animated];
	[self restoreBarsIfNeeded];
	[self.statsTimer invalidate];
	self.statsTimer = nil;
	// 先让在途 connect 的代次失效，下面的 detach/close 才不会被后台回调重新挂上。
	self.connectionGeneration += 1;
	[self tearDownDisplay];
	[self.client detach];
	[self.client close];
	self.client = nil;
	self.connected = NO;
	if (self.dismissHandler != nil) {
		self.dismissHandler();
	}
}

- (void)restoreBarsIfNeeded {
	if (self.restoredBars) {
		return;
	}
	self.restoredBars = YES;
	[self.navigationController setNavigationBarHidden:NO animated:YES];
	UISplitViewController *split = self.splitViewController;
	if (split != nil) {
		split.preferredDisplayMode = UISplitViewControllerDisplayModeOneBesideSecondary;
	}
}

- (BOOL)prefersStatusBarHidden {
	return YES;
}

- (void)dealloc {
	[self.client detach];
	[self.client close];
}

#pragma mark - 连接

- (void)connect {
	if (self.client != nil) {
		return;
	}
	// 代次 +1：页面退出后，后台连接回调即使回来也不会写回 self。
	self.connectionGeneration += 1;
	NSUInteger generation = self.connectionGeneration;
	NSString *name = self.vmName;
	__weak typeof(self) weakSelf = self;
	dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
		NSError *error = nil;
		VFLClient *client = [VFLClient connectWithError:&error];
		if (client == nil) {
			dispatch_async(dispatch_get_main_queue(), ^{
				typeof(self) strongSelf = weakSelf;
				if (strongSelf == nil || strongSelf.connectionGeneration != generation
					|| strongSelf.view.window == nil) {
					return;
				}
				[strongSelf updateHUD:@"连不上守护进程"];
			});
			return;
		}
		client.eventHandler = ^(NSDictionary *event) {
			[weakSelf handleEvent:event];
		};
		if (![client enterControlModeWithVM:name error:&error]) {
			[client close];
			dispatch_async(dispatch_get_main_queue(), ^{
				typeof(self) strongSelf = weakSelf;
				if (strongSelf == nil || strongSelf.connectionGeneration != generation
					|| strongSelf.view.window == nil) {
					return;
				}
				[strongSelf updateHUD:error.localizedDescription ?: @"进入控制台失败"];
			});
			return;
		}
		dispatch_async(dispatch_get_main_queue(), ^{
			typeof(self) strongSelf = weakSelf;
			// 页面已退出、view 不在 window 上或已经连上别处：这条连接就地断开，不复活 client。
			if (strongSelf == nil || strongSelf.connectionGeneration != generation
				|| strongSelf.view.window == nil || strongSelf.client != nil) {
				[client detach];
				[client close];
				return;
			}
			strongSelf.client = client;
			strongSelf.connected = YES;
			[strongSelf updateHUD:nil];
			[strongSelf.keyInputView focus];
		});
	});
}

- (void)handleEvent:(NSDictionary *)event {
	__weak typeof(self) weakSelf = self;
	dispatch_async(dispatch_get_main_queue(), ^{
		typeof(self) strongSelf = weakSelf;
		// 事件来自后台 socket，页面已经离开 window 就不再回写 UI。
		if (strongSelf == nil || strongSelf.view.window == nil) {
			return;
		}
		NSString *kind = event[@"event"];
		if ([kind isEqualToString:@"console"]) {
			NSString *base64 = event[@"data"];
			NSData *data = [[NSData alloc] initWithBase64EncodedString:base64 ?: @""
															   options:0];
			if (data.length > 0) {
				strongSelf.consoleEventCount += 1;
				strongSelf.consoleByteCount += data.length;
				// 头 5 条和每 200 条打一次，确认串口数据真的进了终端。
				if (strongSelf.consoleEventCount <= 5 || strongSelf.consoleEventCount % 200 == 0) {
					NSLog(@"[VFL] 控制台收到第 %lu 条，%lu 字节，累计 %llu 字节",
						  (unsigned long)strongSelf.consoleEventCount, (unsigned long)data.length,
						  strongSelf.consoleByteCount);
				}
				// 用户没主动钉在画面上时，新的 console 输出自动切回终端。
				if (strongSelf.displayActive && !strongSelf.displayPinnedByUser) {
					[strongSelf setDisplayActive:NO];
				}
				[strongSelf.emulator feed:data];
				// DECCKM 由仿真器解析，比在原始字节里扫 ?1h 可靠（序列可能跨数据块）。
				strongSelf.keyInputView.applicationCursorKeys = strongSelf.emulator.applicationCursorKeys;
				[strongSelf.terminalView setNeedsDisplay];
			}
			return;
		}
		if ([kind isEqualToString:@"state"]) {
			NSString *state = event[@"state"] ?: @"unknown";
			NSString *message = event[@"message"];
			strongSelf.state = state;
			if ([state isEqualToString:@"running"]) {
				// framebuffer 可能晚于页面出现才发布，重新给一轮重试窗口。
				strongSelf.displayAttempts = 0;
				[strongSelf prepareDisplayIfPossible];
				[strongSelf scheduleDisplayPreparation];
			} else if ([state isEqualToString:@"stopped"] || [state isEqualToString:@"error"]) {
				// 保存关机前最后一帧（参考 UTM），详情页启动框显示。
				[weakSelf saveLastFrameSnapshot];
				// 先显示"已关机"覆盖层（避免瞬间黑屏无反馈），1 秒后自动退回详情页。
				dispatch_async(dispatch_get_main_queue(), ^{
					[weakSelf showPoweredOffOverlay:state];
				});
				dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1.5 * NSEC_PER_SEC)),
							   dispatch_get_main_queue(), ^{
					VFLFullScreenViewController *controller = weakSelf;
					if (controller != nil && [controller.state isEqualToString:state]) {
						[controller exitConsole];
					}
				});
			}
			[strongSelf updateHUD:message];
		}
	});
}

#pragma mark - 画面

/// App 内托管时才有 VZVirtualMachine；拿到 framebuffer 只挂载画面，默认仍显示终端。
- (void)prepareDisplayIfPossible {
	if (self.displayView != nil || self.frameView != nil || self.surfaceView != nil) {
		return;
	}
	VFLMachineSession *session = [[VFLHostService shared] sessionNamed:self.vmName];
	id machine = session.virtualMachine;
	if (machine == nil) {
		// 客户端模式：优先显示 host 渲染器发布的 IOSurface（Metal 直显）。
		// 收不到帧时才退回 guest 抓帧（调试兜底）。
		VFLSurfaceView *sv = [[VFLSurfaceView alloc] initWithFrame:CGRectZero];
		sv.translatesAutoresizingMaskIntoConstraints = NO;
		sv.running = YES;
		[self.view insertSubview:sv aboveSubview:self.terminalView];
		[NSLayoutConstraint activateConstraints:@[
			[sv.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],
			[sv.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
			[sv.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
			[sv.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],
		]];
		self.surfaceView = sv;
		self.terminalView.hidden = YES;
		self.inputOverlay.hidInput = [[VFLHostService shared] hidInputForVMNamed:self.vmName];
		self.inputOverlay.inputEnabled = YES;
		if (self.controlBar != nil) [self.view bringSubviewToFront:self.controlBar];
		if (self.hudContainer != nil) [self.view bringSubviewToFront:self.hudContainer];
		if (self.keyInputView != nil) [self.view bringSubviewToFront:self.keyInputView];
		__weak typeof(self) weakSelf = self;
		dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(2.0 * NSEC_PER_SEC)),
					   dispatch_get_main_queue(), ^{
			VFLFullScreenViewController *strongSelf = weakSelf;
			if (strongSelf == nil || strongSelf.surfaceView.hasReceivedFrame) return;
			NSLog(@"[VFL] host 渲染器暂无帧，退回 guest 抓帧（X11 调试兜底）");
			[strongSelf mountGuestFrameFallback];
		});
		NSLog(@"[VFL] 已挂载 host 渲染器直显视图（IOSurface → Metal）");
		return;
	}
	// 优先复用 start 之前就建好的那份（帧更新处理器要在 start 前安装）。
	VFLDisplayView *display = (VFLDisplayView *)[[VFLHostService shared] displayViewForVMNamed:self.vmName];
	if (display != nil) {
		[display removeFromSuperview];
	} else {
		@try {
			display = [[VFLDisplayView alloc] initWithMachine:machine];
		} @catch (NSException *exception) {
			// 私有 _VZFramebufferView 在部分系统上会抛异常，退回串口控制台。
			NSLog(@"[VFL] 创建画面失败，继续用串口：%@", exception);
			return;
		}
	}
	if (!display.available) {
		return;
	}
	display.translatesAutoresizingMaskIntoConstraints = NO;
	[self.view insertSubview:display aboveSubview:self.terminalView];

	[NSLayoutConstraint activateConstraints:@[
		[display.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],
		[display.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
		[display.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
		[display.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],
	]];

	self.displayView = display;
	// virgl 3D 画面经 host 渲染器写入 frame.rgba（跨进程文件通道）：收到帧后覆盖 VZ 2D 画面。
	if (self.frameView == nil) {
		VFLFrameImageView *fv = [[VFLFrameImageView alloc] initWithFrame:CGRectZero];
		fv.translatesAutoresizingMaskIntoConstraints = NO;
		fv.running = YES;
		fv.hidden = YES;
		[self.view insertSubview:fv aboveSubview:display];
		[NSLayoutConstraint activateConstraints:@[
			[fv.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],
			[fv.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
			[fv.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
			[fv.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],
		]];
		self.frameView = fv;
		__weak typeof(self) weakSelf = self;
		fv.onFirstFrame = ^{
			VFLFullScreenViewController *strongSelf = weakSelf;
			if (strongSelf == nil) return;
			strongSelf.frameView.hidden = NO;
			strongSelf.displayView.hidden = YES;
			if (strongSelf.controlBar != nil) [strongSelf.view bringSubviewToFront:strongSelf.controlBar];
			if (strongSelf.hudContainer != nil) [strongSelf.view bringSubviewToFront:strongSelf.hudContainer];
			if (strongSelf.keyInputView != nil) [strongSelf.view bringSubviewToFront:strongSelf.keyInputView];
			NSLog(@"[VFL] host 渲染帧到达，已切到文件帧显示");
		};
		NSLog(@"[VFL] 已挂载 host 渲染器帧层（等待首帧）");
	}
	// 独立输入层绑定这份 HID + 比例；显示比例跟画面视图一致。
	self.inputOverlay.hidInput = [[VFLHostService shared] hidInputForVMNamed:self.vmName];
	self.inputOverlay.aspectRatio = display.aspectRatio;
	self.displayCount = MAX(self.displayCount, display.displayCount);
	NSLog(@"[VFL] 画面视图已挂载，framebuffer 数：%lu", (unsigned long)display.displayCount);
	// 默认钉住画面：系统装好后用户主要看画面（SDDM/桌面），
	// 串口日志不该把视图抢回终端（否则看起来像黑屏）。图形安装器更是必须钉住。
	self.displayPinnedByUser = YES;
	[self setDisplayActive:YES];
	[self rebuildControlMenu];
}

- (void)mountGuestFrameFallback {
	if (self.frameView != nil) return;
	// host 直显视图保留在最上层：先隐藏，等它真的收到帧再接管显示。
	__weak typeof(self) weakSelf = self;
	if (self.surfaceView != nil) {
		self.surfaceView.hidden = YES;
		self.surfaceView.onFirstFrame = ^{
			VFLFullScreenViewController *strongSelf = weakSelf;
			if (strongSelf == nil) return;
			strongSelf.surfaceView.hidden = NO;
			strongSelf.frameView.running = NO;
			[strongSelf.frameView removeFromSuperview];
			strongSelf.frameView = nil;
			NSLog(@"[VFL] host 渲染帧到达，已切到 Metal 直显");
		};
	}
		VFLFrameImageView *fv = [[VFLFrameImageView alloc] initWithFrame:CGRectZero];
		fv.translatesAutoresizingMaskIntoConstraints = NO;
		fv.running = YES;
		[self.view insertSubview:fv aboveSubview:self.terminalView];
		[NSLayoutConstraint activateConstraints:@[
			[fv.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],
			[fv.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],
			[fv.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],
			[fv.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],
		]];
		self.frameView = fv;
		self.terminalView.hidden = YES;
		self.inputOverlay.hidInput = [[VFLHostService shared] hidInputForVMNamed:self.vmName];
		self.inputOverlay.inputEnabled = YES;
		if (self.controlBar != nil) [self.view bringSubviewToFront:self.controlBar];
		if (self.hudContainer != nil) [self.view bringSubviewToFront:self.hudContainer];
		if (self.keyInputView != nil) [self.view bringSubviewToFront:self.keyInputView];
		NSLog(@"[VFL] 已挂载 vsock 桌面帧视图（framebuffer 数：%lu）", (unsigned long)self.displayCount);
}


/// 客户机可能还在启动，framebuffer 晚一点才发布；延长到约 30 秒的重试窗口。
- (void)scheduleDisplayPreparation {
	if (self.displayView != nil || self.displayAttempts >= 30) {
		return;
	}
	self.displayAttempts += 1;
	__weak typeof(self) weakSelf = self;
	dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1.0 * NSEC_PER_SEC)),
				   dispatch_get_main_queue(), ^{
		[weakSelf prepareDisplayIfPossible];
		[weakSelf scheduleDisplayPreparation];
	});
}

- (void)setDisplayActive:(BOOL)active {
	if (self.displayView == nil) {
		return;
	}
	// 直接写 ivar：这里就是 setter 本身，走 self. 会递归。
	_displayActive = active;
	BOOL surfaceShown = (self.surfaceView != nil && self.surfaceView.hasReceivedFrame) ||
		(self.frameView != nil && self.frameView.hasReceivedFrame);
	self.displayView.hidden = !active || surfaceShown;
	self.terminalView.hidden = active;
	self.inputOverlay.inputEnabled = active;
	// 控件层（返回/菜单/HUD）保持在输入层之上，否则会被透明输入层吃掉点击。
	if (self.controlBar != nil) [self.view bringSubviewToFront:self.controlBar];
	if (self.hudContainer != nil) [self.view bringSubviewToFront:self.hudContainer];
	// keyInputView 必须在 overlay 之上，否则全屏 overlay 吃掉键盘按钮的触摸和按键事件。
	if (self.keyInputView != nil) {
		[self.view bringSubviewToFront:self.keyInputView];
		// overlay 铺满后可能让 keyInputView 失去第一响应者，重新聚焦保证键盘输入。
		if (active) [self.keyInputView focus];
	}
	NSLog(@"[VFL] 视图切换：%@（用户固定=%@） overlay=%@", active ? @"画面" : @"串口终端",
		  self.displayPinnedByUser ? @"是" : @"否", active ? @"开" : @"关");
	[self rebuildControlMenu];
}

- (void)tearDownDisplay {
	[self.displayView cancelAllTouches];
	[self.displayView removeFromSuperview];
	[self.frameView removeFromSuperview];
	self.frameView.running = NO;
	self.frameView = nil;
	self.surfaceView.running = NO;
	[self.surfaceView removeFromSuperview];
	self.surfaceView = nil;
	// setter 在 displayView 为 nil 时会提前返回，先直接改 ivar 再清视图，状态才不会残留 YES。
	_displayActive = NO;
	self.displayPinnedByUser = NO;
	self.displayView = nil;
	self.displayAttempts = 0;
	self.terminalView.hidden = NO;
}

- (void)focusKeyboard {
	[self.keyInputView focus];
}

- (void)toggleSoftwareKeyboard {
	if (self.keyInputView.isSoftKeyboardVisible) {
		[self.keyInputView hideSoftKeyboard];
	} else {
		[self.keyInputView showSoftKeyboard];
	}
}

#pragma mark - HUD

/// 保存关机前最后一帧到 thumbs/<vmname>.png（详情页启动框显示）。
- (void)saveLastFrameSnapshot {
	UIImage *snapshot = [self.displayView snapshotImage];
	if (snapshot == nil) {
		return;
	}
	NSString *directory = [VFLDataDirectory() stringByAppendingPathComponent:@"thumbs"];
	[[NSFileManager defaultManager] createDirectoryAtPath:directory
							 withIntermediateDirectories:YES attributes:nil error:nil];
	NSString *path = [directory stringByAppendingPathComponent:
		[self.vmName stringByAppendingString:@".png"]];
	NSData *data = UIImagePNGRepresentation(snapshot);
	[data writeToFile:path atomically:YES];
	NSLog(@"[VFL] 已保存关机前最后一帧：%@", path);
}

/// 关机/出错后在画面上显示覆盖标签（避免黑屏无反馈）。
- (void)showPoweredOffOverlay:(NSString *)state {
	NSString *text = [state isEqualToString:@"error"] ? @"虚拟机出错" : @"虚拟机已关机";
	if ([self.view viewWithTag:9988] != nil) return;
	UILabel *label = [[UILabel alloc] init];
	label.tag = 9988;
	label.translatesAutoresizingMaskIntoConstraints = NO;
	label.text = text;
	label.textColor = UIColor.whiteColor;
	label.font = [UIFont systemFontOfSize:24 weight:UIFontWeightMedium];
	label.textAlignment = NSTextAlignmentCenter;
	label.backgroundColor = [UIColor colorWithWhite:0 alpha:0.6];
	label.layer.cornerRadius = 12;
	label.clipsToBounds = YES;
	[self.view insertSubview:label aboveSubview:self.inputOverlay];
	[NSLayoutConstraint activateConstraints:@[
		[label.centerXAnchor constraintEqualToAnchor:self.view.centerXAnchor],
		[label.centerYAnchor constraintEqualToAnchor:self.view.centerYAnchor],
		[label.widthAnchor constraintEqualToConstant:240],
		[label.heightAnchor constraintEqualToConstant:60],
	]];
}

- (void)updateHUD:(NSString *)message {
	NSString *stateText = @"未知";
	if ([self.state isEqualToString:@"running"]) {
		stateText = @"运行中";
	} else if ([self.state isEqualToString:@"starting"]) {
		stateText = @"启动中";
	} else if ([self.state isEqualToString:@"stopping"]) {
		stateText = @"关机中";
	} else if ([self.state isEqualToString:@"stopped"]) {
		stateText = @"已停止";
	} else if ([self.state isEqualToString:@"error"]) {
		stateText = @"出错";
	}
	NSString *text = [NSString stringWithFormat:@"%@ · %@ · 显示 %lu/%lu",
					  self.vmName,
					  self.connected ? stateText : @"未连接",
					  (unsigned long)self.currentDisplay,
					  (unsigned long)self.displayCount];
	if (message.length > 0) {
		text = [text stringByAppendingFormat:@"\n%@", message];
	}
	// 顶栏只显示宿主机性能数据（简洁），VM 状态不塞进来。
	(void)text;
}

#pragma mark - 控制条

- (void)rebuildControlMenu {
	self.controlBar.menu = [self buildControlMenu];
}

- (UIMenu *)buildControlMenu {
	__weak typeof(self) weakSelf = self;

	UIAction *back = [UIAction actionWithTitle:@"回到虚拟机详情"
										image:[UIImage systemImageNamed:@"chevron.left"]
								   identifier:nil
									  handler:^(__kindof UIAction *action) {
		[weakSelf exitConsole];
	}];

	NSMutableArray<UIAction *> *displayActions = [NSMutableArray array];
	for (NSUInteger index = 0; index < self.displayCount; index++) {
		NSUInteger display = index + 1;
		UIAction *action = [UIAction actionWithTitle:[NSString stringWithFormat:@"显示 %lu", (unsigned long)display]
											  image:nil
										 identifier:nil
											handler:^(__kindof UIAction *selected) {
			weakSelf.currentDisplay = display;
			weakSelf.displayView.displayIndex = display - 1;
			weakSelf.displayPinnedByUser = YES;
			[weakSelf setDisplayActive:YES];
			[weakSelf updateHUD:nil];
			[weakSelf rebuildControlMenu];
		}];
		action.state = self.currentDisplay == display ? UIMenuElementStateOn : UIMenuElementStateOff;
		[displayActions addObject:action];
	}

	NSMutableArray<UIMenu *> *heavyMenus = [NSMutableArray array];
	[heavyMenus addObject:[UIMenu menuWithTitle:@"切换显示设备" children:displayActions]];

	UIAction *addDisplay = nil;
	if (self.displayCount < 4) {
		addDisplay = [UIAction actionWithTitle:@"添加显示设备"
										image:[UIImage systemImageNamed:@"plus"]
								   identifier:nil
									  handler:^(__kindof UIAction *action) {
			[weakSelf addDisplayDevice];
		}];
	}

	UIAction *ctrlC = [UIAction actionWithTitle:@"发送 Ctrl-C"
										 image:nil
									identifier:nil
									   handler:^(__kindof UIAction *action) {
		[weakSelf.client sendConsoleInput:[NSData dataWithBytes:(const uint8_t[]){ 0x03 } length:1]];
	}];

	UIAction *keyboard = [UIAction actionWithTitle:@"软件键盘"
											image:[UIImage systemImageNamed:@"keyboard"]
									   identifier:nil
										  handler:^(__kindof UIAction *action) {
		[weakSelf toggleSoftwareKeyboard];
	}];

	UIAction *dpi = [UIAction actionWithTitle:@"显示 DPI (X11)"
									   image:[UIImage systemImageNamed:@"textformat.size"]
								  identifier:nil
									 handler:^(__kindof UIAction *action) {
		VFLDpiSetupViewController *setup = [[VFLDpiSetupViewController alloc] init];
		UINavigationController *nav = [[UINavigationController alloc] initWithRootViewController:setup];
		// iPad 上 present 默认 formSheet（不全屏）：显式全屏。
		nav.modalPresentationStyle = UIModalPresentationFullScreen;
		[weakSelf presentViewController:nav animated:YES completion:nil];
	}];

	NSMutableArray<UIAction *> *cornerActions = [NSMutableArray array];
	NSArray<NSString *> *cornerTitles = @[ @"左上", @"右上", @"左下", @"右下" ];
	for (NSUInteger index = 0; index < cornerTitles.count; index++) {
		VFLControlBarCorner corner = (VFLControlBarCorner)index;
		UIAction *action = [UIAction actionWithTitle:cornerTitles[index]
											  image:nil
										 identifier:nil
											handler:^(__kindof UIAction *selected) {
			weakSelf.controlBar.corner = corner;
			[NSUserDefaults.standardUserDefaults setInteger:corner forKey:@"VFLControlBarCorner"];
			[weakSelf rebuildControlMenu];
		}];
		action.state = weakSelf.controlBar.corner == corner ? UIMenuElementStateOn : UIMenuElementStateOff;
		[cornerActions addObject:action];
	}

	NSArray<NSNumber *> *opacities = @[ @1.0, @0.7, @0.4 ];
	NSMutableArray<UIAction *> *opacityActions = [NSMutableArray array];
	for (NSNumber *value in opacities) {
		UIAction *action = [UIAction actionWithTitle:
			[NSString stringWithFormat:@"%.0f%%", value.doubleValue * 100.0]
											  image:nil
										 identifier:nil
											handler:^(__kindof UIAction *selected) {
			weakSelf.controlBar.barOpacity = value.doubleValue;
			[NSUserDefaults.standardUserDefaults setDouble:value.doubleValue forKey:@"VFLControlBarOpacity"];
			[weakSelf rebuildControlMenu];
		}];
		action.state = fabs(weakSelf.controlBar.barOpacity - value.doubleValue) < 0.01
			? UIMenuElementStateOn : UIMenuElementStateOff;
		[opacityActions addObject:action];
	}

	UIAction *shutdown = [UIAction actionWithTitle:@"关机"
											image:[UIImage systemImageNamed:@"power"]
									   identifier:nil
										  handler:^(__kindof UIAction *action) {
		[weakSelf sendCommand:@"shutdown"];
	}];
	shutdown.attributes = UIMenuElementAttributesDestructive;

	UIAction *kill = [UIAction actionWithTitle:@"强制关机"
										image:[UIImage systemImageNamed:@"bolt.slash"]
								   identifier:nil
									  handler:^(__kindof UIAction *action) {
		[weakSelf confirmKill];
	}];
	kill.attributes = UIMenuElementAttributesDestructive;

	NSMutableArray<UIMenuElement *> *children = [NSMutableArray array];
	[children addObject:back];
	// 按用户要求移除"切换串口/画面"菜单项：画面默认钉住，串口输出不再抢视图。
	UIAction *esc = [UIAction actionWithTitle:@"发送 Esc"
										image:[UIImage systemImageNamed:@"escape"]
								   identifier:nil
									  handler:^(__kindof UIAction *action) {
		[weakSelf.client sendConsoleInput:[NSData dataWithBytes:(const uint8_t[]){ 0x1b } length:1]];
		// HID Esc（图形界面也需要）
		VFLHIDInput *hid = [[VFLHostService shared] hidInputForVMNamed:weakSelf.vmName];
		[hid sendKeyUsage:0x29 pressed:YES];
		[hid sendKeyUsage:0x29 pressed:NO];
	}];
	[children addObject:esc];
	[children addObject:ctrlC];
	[children addObject:keyboard];
	[children addObject:dpi];
	[children addObjectsFromArray:heavyMenus];
	if (addDisplay != nil) {
		[children addObject:addDisplay];
	}
	[children addObject:[UIMenu menuWithTitle:@"控制条位置" children:cornerActions]];
	[children addObject:[UIMenu menuWithTitle:@"控制条透明度" children:opacityActions]];
	[children addObject:shutdown];
	[children addObject:kill];
	return [UIMenu menuWithTitle:@"" children:children];
}

- (void)addDisplayDevice {
	VFLVMStore *store = [[VFLVMStore alloc] init];
	VFLVMDefinition *definition = [store definitionNamed:self.vmName];
	if (definition == nil) {
		return;
	}
	NSUInteger next = definition.displayCount + 1;
	if (next > 4) {
		return;
	}
	definition.displayCount = next;
	NSError *error = nil;
	if (![store saveDefinition:definition error:&error]) {
		[self updateHUD:error.localizedDescription ?: @"保存显示设备失败"];
		return;
	}
	self.displayCount = next;
	self.currentDisplay = next;
	[self updateHUD:@"已添加显示设备，重启虚拟机后生效"];
	[self rebuildControlMenu];
}

- (void)sendCommand:(NSString *)command {
	NSString *name = self.vmName;
	dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
		NSError *error = nil;
		VFLClient *client = [VFLClient connectWithError:&error];
		if (client == nil) {
			return;
		}
		[client sendRequestWithCommand:command vm:name error:&error];
		[client close];
	});
}

- (void)confirmKill {
	UIAlertController *alert =
		[UIAlertController alertControllerWithTitle:@"强制关机"
											message:@"客户机不会有任何收尾，未保存的数据会丢。"
									 preferredStyle:UIAlertControllerStyleAlert];
	__weak typeof(self) weakSelf = self;
	[alert addAction:[UIAlertAction actionWithTitle:@"强制关机"
											  style:UIAlertActionStyleDestructive
											handler:^(UIAlertAction *action) {
		[weakSelf sendCommand:@"kill"];
	}]];
	[alert addAction:[UIAlertAction actionWithTitle:@"取消"
											  style:UIAlertActionStyleCancel
											handler:nil]];
	[self presentViewController:alert animated:YES completion:nil];
}

- (void)exitConsole {
	[self restoreBarsIfNeeded];
	[self.client detach];
	[self.client close];
	self.client = nil;
	if (self.navigationController != nil) {
		[self.navigationController popViewControllerAnimated:YES];
	} else {
		[self dismissViewControllerAnimated:YES completion:nil];
	}
}

@end
