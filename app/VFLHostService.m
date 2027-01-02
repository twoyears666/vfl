// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLHostService.h"

#import "VFLServer.h"
#import "VFLError.h"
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
	if (self.hidInputs == nil) self.hidInputs = [NSMutableDictionary dictionary];
	if (self.hosting) {
		return;
	}
	VFLServer *server = [[VFLServer alloc] init];
	NSError *error = nil;
	if (![server startWithError:&error]) {
		self.diagnostic = error.localizedDescription ?: @"无法启动内置服务";
		if (error.code == VFLErrorCodeServerAlreadyRunning) {
			// 已有独立 daemon 持有 socket：App 退化为纯客户端（显示串口终端），
			// 绝不再起第二个 VZ 实例（否则两台虚拟机抢同一块磁盘会报 storage device invalid），
			// 也不强杀 daemon 的 VM 重启（快速 stop/start 会让 guest 卡在早期启动）。
			NSLog(@"[VFL] 已有独立 VFL 守护进程，App 以客户端模式运行：%@", self.diagnostic);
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
	VFLHIDInput *hid = self.hidInputs[name];
	if (hid == nil && !self.hosting) {
		// 客户端模式：VMM 在独立 daemon 进程里，本地拿不到 VZVirtualMachine，
		// 改用 vfl.sock 把 HID 事件转发给 daemon。
		hid = [[VFLHIDInput alloc] initWithVMName:name];
		self.hidInputs[name] = hid;
	}
	return hid;
}

- (VFLMachineSession *)sessionNamed:(NSString *)name {
	if (!self.hosting || name.length == 0) {
		return nil;
	}
	return [self.server sessionNamed:name];
}

@end
