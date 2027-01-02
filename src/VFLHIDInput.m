// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLHIDInput.h"
#import "VFLClient.h"

#import <CoreGraphics/CoreGraphics.h>
#import <objc/message.h>
#import <objc/runtime.h>

/// USB HID usage → macOS 虚拟键码（_VZKeyEvent 用）。
/// 抄自 nfzerox/VirtualMacOniPad（MIT）的 macVirtualKeyCode。
static NSInteger VFLMacVirtualKeyCode(uint16_t usage) {
	static const int16_t alphaAndNumberRow[] = {
		0, 11, 8, 2, 14, 3, 5, 4, 34, 38, 40, 37, 46,
		45, 31, 35, 12, 15, 1, 17, 32, 9, 13, 7, 16, 6,
		18, 19, 20, 21, 23, 22, 26, 28, 25, 29,
	};
	if (usage >= 0x04 && usage <= 0x27) {
		return alphaAndNumberRow[usage - 0x04];
	}
	switch (usage) {
		case 0x28: return 36;  // Return
		case 0x29: return 53;  // Escape
		case 0x2A: return 51;  // Backspace
		case 0x2B: return 48;  // Tab
		case 0x2C: return 49;  // Space
		case 0x2D: return 27;  case 0x2E: return 24;
		case 0x2F: return 33;  case 0x30: return 30;
		case 0x31: return 42;  case 0x33: return 41;
		case 0x34: return 39;  case 0x35: return 50;
		case 0x36: return 43;  case 0x37: return 47;
		case 0x38: return 44;  case 0x39: return 57;
		case 0x3A: return 122; case 0x3B: return 120;
		case 0x3C: return 99;  case 0x3D: return 118;
		case 0x3E: return 96;  case 0x3F: return 97;
		case 0x40: return 98;  case 0x41: return 100;
		case 0x42: return 101; case 0x43: return 109;
		case 0x44: return 103; case 0x45: return 111;
		case 0x4A: return 115; case 0x4B: return 116;
		case 0x4C: return 117; case 0x4D: return 119;
		case 0x4E: return 121; case 0x4F: return 124; // Right
		case 0x50: return 123; case 0x51: return 125; // Down
		case 0x52: return 126;                        // Up
		case 0x53: return 71;  case 0x54: return 75;
		case 0x55: return 67;  case 0x56: return 78;
		case 0x57: return 69;  case 0x58: return 76;
		case 0x59: return 83;  case 0x5A: return 84;
		case 0x5B: return 85;  case 0x5C: return 86;
		case 0x5D: return 87;  case 0x5E: return 88;
		case 0x5F: return 89;  case 0x60: return 91;
		case 0x61: return 92;  case 0x62: return 82;
		case 0x63: return 65;
		case 0xE0: return 59;  case 0xE1: return 56;  // Ctrl / Shift
		case 0xE2: return 58;  case 0xE3: return 55;  // Option / Cmd
		case 0xE4: return 62;  case 0xE5: return 60;
		case 0xE6: return 61;  case 0xE7: return 54;
		default: return -1;
	}
}

static id VFLValueForKey(id object, NSString *key) {
	if (object == nil) {
		return nil;
	}
	@try {
		return [object valueForKey:key];
	} @catch (NSException *exception) {
		return nil;
	}
}

BOOL VFLHIDSupported(void) {
	return NSClassFromString(@"VZUSBKeyboardConfiguration") != Nil
		&& NSClassFromString(@"_VZKeyEvent") != Nil;
}

/// HID 事件二进制协议（App → daemon），小端：
///   byte0 = 1 (key)      : u16 usage, u8 pressed
///   byte0 = 2 (pointer)  : f64 x, f64 y, u8 pressed
///   byte0 = 3 (scroll)   : f64 dx, f64 dy, f64 adx, f64 ady, u32 phase
static NSMutableData *VFLHIDPackKey(uint16_t usage, BOOL pressed) {
	NSMutableData *d = [NSMutableData dataWithCapacity:4];
	uint8_t k = 1; uint16_t u = usage; uint8_t p = pressed ? 1 : 0;
	[d appendBytes:&k length:1];
	[d appendBytes:&u length:2];
	[d appendBytes:&p length:1];
	return d;
}
static NSMutableData *VFLHIDPackPointer(double x, double y, BOOL pressed) {
	NSMutableData *d = [NSMutableData dataWithCapacity:18];
	uint8_t k = 2; uint8_t p = pressed ? 1 : 0;
	[d appendBytes:&k length:1];
	[d appendBytes:&x length:8];
	[d appendBytes:&y length:8];
	[d appendBytes:&p length:1];
	return d;
}
static NSMutableData *VFLHIDPackScroll(double dx, double dy, double adx, double ady, NSUInteger phase) {
	NSMutableData *d = [NSMutableData dataWithCapacity:34];
	uint8_t k = 3; uint32_t ph = (uint32_t)phase;
	[d appendBytes:&k length:1];
	[d appendBytes:&dx length:8];
	[d appendBytes:&dy length:8];
	[d appendBytes:&adx length:8];
	[d appendBytes:&ady length:8];
	[d appendBytes:&ph length:4];
	return d;
}

@implementation VFLHIDInput {
	id _machine;
	id _keyboard;
	id _pointingDevice;
	BOOL _remote;
	NSString *_vmName;
	VFLClient *_remoteClient;
}

- (instancetype)initWithMachine:(id)machine {
	self = [super init];
	if (self) {
		_machine = machine;
		NSArray *keyboards = VFLValueForKey(machine, @"_keyboards");
		NSArray *pointers = VFLValueForKey(machine, @"_pointingDevices");
		_keyboard = keyboards.firstObject;
		_pointingDevice = pointers.firstObject;
		_available = _keyboard != nil;
		NSLog(@"[VFL HID] 键盘=%@ 鼠标=%@", _keyboard ? @"有" : @"无",
			  _pointingDevice ? @"有" : @"无");
	}
	return self;
}

- (instancetype)initWithVMName:(NSString *)vmName {
	self = [super init];
	if (self) {
		_remote = YES;
		_vmName = [vmName copy];
		_remoteClient = [VFLClient connectWithError:NULL];
		_available = _remoteClient != nil;
		NSLog(@"[VFL HID] 远程模式 vm=%@ client=%@", vmName, _remoteClient ? @"已连" : @"未连");
	}
	return self;
}

- (void)sendKeyUsage:(uint16_t)usage pressed:(BOOL)pressed {
	if (_remote) {
		[_remoteClient sendHIDEvent:VFLHIDPackKey(usage, pressed) vm:_vmName];
		return;
	}
	if (_keyboard == nil) {
		return;
	}
	NSInteger keyCode = VFLMacVirtualKeyCode(usage);
	if (keyCode < 0) {
		return;
	}
	Class eventClass = NSClassFromString(@"_VZKeyEvent");
	if (eventClass == Nil) {
		return;
	}
	id event = ((id (*)(id, SEL, NSInteger, unsigned short))objc_msgSend)(
		[eventClass alloc], NSSelectorFromString(@"initWithType:keyCode:"),
		pressed ? 0 : 1, (unsigned short)keyCode);
	if (event != nil) {
		((void (*)(id, SEL, id))objc_msgSend)(
			_keyboard, NSSelectorFromString(@"sendKeyEvents:"), @[ event ]);
	}
}

- (void)sendPointerAtX:(double)x y:(double)y {
	[self sendPointerAtX:x y:y pressed:NO];
}

- (void)sendPointerAtX:(double)x y:(double)y pressed:(BOOL)pressed {
	static uint64_t pointerEventCount = 0;
	uint64_t count = __sync_add_and_fetch(&pointerEventCount, 1);
	BOOL logIt = count <= 12 || (count % 200 == 0);
	if (logIt) {
		NSLog(@"[VFL HID] pointer#%llu x=%.3f y=%.3f pressed=%d pointingDev=%@",
			  (unsigned long long)count, x, y, pressed ? 1 : 0,
			  _pointingDevice != nil ? @"有" : @"无");
	}
	if (_remote) {
		[_remoteClient sendHIDEvent:VFLHIDPackPointer(x, y, pressed) vm:_vmName];
		return;
	}
	if (_pointingDevice == nil) {
		return;
	}
	Class eventClass = NSClassFromString(@"_VZScreenCoordinatePointerEvent");
	if (eventClass == Nil) {
		return;
	}
	CGPoint location = CGPointMake((CGFloat)x, (CGFloat)y);
	id event = ((id (*)(id, SEL, CGPoint, NSInteger))objc_msgSend)(
		[eventClass alloc], NSSelectorFromString(@"initWithLocation:pressedButtons:"),
		location, (NSInteger)(pressed ? 1 : 0));
	if (event != nil) {
		((void (*)(id, SEL, id))objc_msgSend)(
			_pointingDevice, NSSelectorFromString(@"sendPointerEvents:"), @[ event ]);
	}
}

- (void)sendScrollDeltaX:(double)dx deltaY:(double)dy phase:(NSUInteger)phase {
	[self sendScrollDeltaX:dx deltaY:dy acceleratedX:dx acceleratedY:dy phase:phase];
}

- (void)sendScrollDeltaX:(double)dx deltaY:(double)dy
			acceleratedX:(double)adx acceleratedY:(double)ady phase:(NSUInteger)phase {
	if (_remote) {
		[_remoteClient sendHIDEvent:VFLHIDPackScroll(dx, dy, adx, ady, phase) vm:_vmName];
		return;
	}
	if (_pointingDevice == nil) {
		return;
	}
	Class cls = NSClassFromString(@"_VZScrollWheelEvent");
	if (cls == Nil) {
		return;
	}
	// VMOI 映射：iPad Y 向下 → guest Y 向上，所以 dy 取负；dx 保持。
	// 初始化器：initWithScrollingDeltaX:scrollingDeltaY:accelerated...:scrollPhase:momentumPhase:
	SEL sel = NSSelectorFromString(@"initWithScrollingDeltaX:scrollingDeltaY:"
		"acceleratedScrollingDeltaX:acceleratedScrollingDeltaY:scrollPhase:momentumPhase:");
	// VMOI 轴映射取反：用户反馈方向反了 → (dy, -dx)。
	id event = ((id (*)(id, SEL, double, double, double, double, NSUInteger, NSUInteger))objc_msgSend)(
		[cls alloc], sel,
		dy, -dx, ady, -adx, (NSUInteger)phase, (NSUInteger)0);
	if (event != nil) {
		((void (*)(id, SEL, id))objc_msgSend)(
			_pointingDevice, NSSelectorFromString(@"sendScrollWheelEvents:"), @[ event ]);
	}
}

@end
