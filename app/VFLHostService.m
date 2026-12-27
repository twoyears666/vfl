// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLHostService.h"

#import "VFLServer.h"
#import "VFLError.h"
#import "VFLProtocol.h"
#import "VFLClient.h"
#import "VFLDisplayView.h"
#import "VFLHIDInput.h"

@interface VFLHostService ()

@property (nonatomic, strong) VFLServer *server;
@property (nonatomic, assign) BOOL hosting;
@property (nonatomic, copy, nullable) NSString *diagnostic;
/// 虚拟机名 → 提前建好的画面视图（在 start 之前 setFramebuffer:）。
@property (nonatomic, strong) NSMutableDictionary<NSString *, VFLDisplayView *> *displayViews;
@property (nonatomic, strong) NSMutableDictionary<NSString *, VFLHIDInput *> *hidInputs;

@end

@implementation VFLHostService

+ (VFLHostService *)shared {
	static VFLHostService *service = nil;
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		service = [[VFLHostService alloc] init];
	});
	return service;
}

- (void)start {
	if (self.hosting) {
		return;
	}
	VFLServer *server = [[VFLServer alloc] init];
	NSError *error = nil;
	if (![server startWithError:&error]) {
		self.diagnostic = error.localizedDescription ?: @"无法启动内置服务";
		if (error.code == VFLErrorCodeServerAlreadyRunning) {
			// 独立 daemon 先抢到了 socket：它的 VM 没有 App 进程内的
			// VZVirtualMachine，画面视图挂不上会黑屏。让它停机并交出 socket，
			// 由 App 接管并重新拉起原来运行中的 VM（画面恢复）。
			NSArray<NSString *> *running = [self handoffFromDaemon];
			if (running != nil) {
				error = nil;
				if ([server startWithError:&error]) {
					self.server = server;
					self.hosting = YES;
					self.diagnostic = nil;
					self.displayViews = [NSMutableDictionary dictionary];
					self.hidInputs = [NSMutableDictionary dictionary];
					[[NSNotificationCenter defaultCenter] addObserver:self
														 selector:@selector(sessionDidCreateMachine:)
															 name:VFLMachineSessionDidCreateMachineNotification
														   object:nil];
					NSLog(@"[VFL] 已从独立守护进程接管 socket，虚拟机将运行在 App 进程内");
					for (NSString *name in running) {
						VFLClient *c = [VFLClient connectWithError:NULL];
						if (c) {
							[c sendRequest:@{ VFLKeyCmd: VFLCommandStart, VFLKeyVM: name } error:NULL];
							[c close];
						}
					}
					return;
				}
			}
			NSLog(@"[VFL] 接管失败，App 以客户端模式运行：%@", self.diagnostic);
			self.diagnostic = nil;
		} else {
			NSLog(@"[VFL] 内置虚拟机服务启动失败：%@", self.diagnostic);
		}
		return;
	}
	self.server = server;
	self.hosting = YES;
	self.diagnostic = nil;
	self.displayViews = [NSMutableDictionary dictionary];
	self.hidInputs = [NSMutableDictionary dictionary];
	// 画面视图要在 VZVirtualMachine start 之前 setFramebuffer:，否则收不到帧。
	[[NSNotificationCenter defaultCenter] addObserver:self
											 selector:@selector(sessionDidCreateMachine:)
												 name:VFLMachineSessionDidCreateMachineNotification
											   object:nil];
	NSLog(@"[VFL] 内置虚拟机服务已启动，虚拟机将运行在 App 进程内");
}

/// 请求独立 daemon 停机、退出并释放 socket 锁；返回之前运行中的 VM 名。
- (NSArray<NSString *> *)handoffFromDaemon {
	NSError *error = nil;
	VFLClient *client = [VFLClient connectWithError:&error];
	if (client == nil) return nil;
	NSDictionary *list = [client sendRequestWithCommand:VFLCommandList vm:nil error:NULL];
	NSMutableArray *running = [NSMutableArray array];
	for (NSDictionary *item in list[VFLKeyVms]) {
		NSString *name = item[@"name"];
		NSString *state = item[VFLKeyState];
		if (name.length == 0) continue;
		if ([state isEqualToString:VFLStateRunning] || [state isEqualToString:VFLStateStarting]) {
			[running addObject:name];
			[client sendRequest:@{ VFLKeyCmd: VFLCommandKill, VFLKeyVM: name } error:NULL];
		}
	}
	[client sendRequest:@{ VFLKeyCmd: VFLCommandQuit, VFLKeyVM: @"daemon" } error:NULL];
	[client close];
	// 等 daemon 释放 flock（最多 3 秒）
	for (int i = 0; i < 30; ++i) {
		VFLClient *probe = [VFLClient connectWithError:NULL];
		if (probe == nil) break;
		[probe close];
		[NSThread sleepForTimeInterval:0.1];
	}
	return running;
}

- (void)sessionDidCreateMachine:(NSNotification *)notification {
	VFLMachineSession *session = notification.object;
	if (![session isKindOfClass:VFLMachineSession.class]) {
		return;
	}
	NSString *name = session.definition.name;
	if (name.length == 0) {
		return;
	}
	__weak typeof(self) weakSelf = self;
	dispatch_async(dispatch_get_main_queue(), ^{
		VFLHostService *strongSelf = weakSelf;
		if (strongSelf == nil || strongSelf.displayViews[name] != nil) {
			return;
		}
		id machine = session.virtualMachine;
		if (machine == nil) {
			return;
		}
		VFLHIDInput *hid = [[VFLHIDInput alloc] initWithMachine:machine];
		if (hid.available) {
			strongSelf.hidInputs[name] = hid;
			NSLog(@"[VFL] 已提前建 HID 输入（start 之前）");
		}
		VFLDisplayView *display = [[VFLDisplayView alloc] initWithMachine:machine];
		if (display != nil) {
			display.hidInput = hid;
			display.aspectRatio = session.definition.displayAspect;
			display.guestSize = CGSizeMake(session.definition.displayWidth,
										   session.definition.displayHeight);
			strongSelf.displayViews[name] = display;
			NSLog(@"[VFL] 已提前建画面视图（start 之前，比例=%@）",
				  display.aspectRatio.length > 0 ? display.aspectRatio : @"自动");
		}
	});
}

- (id)displayViewForVMNamed:(NSString *)name {
	if (name.length == 0) {
		return nil;
	}
	return self.displayViews[name];
}

- (id)hidInputForVMNamed:(NSString *)name {
	if (name.length == 0) {
		return nil;
	}
	return self.hidInputs[name];
}

- (VFLMachineSession *)sessionNamed:(NSString *)name {
	if (!self.hosting || name.length == 0) {
		return nil;
	}
	return [self.server sessionNamed:name];
}

@end
