// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
#import <objc/message.h>
#import <dlfcn.h>

#import "VFLScrollRecognizer.h"
#import "VFLHIDInput.h"

@interface VFLScrollRecognizer ()
@property (nonatomic, assign) CGVector pendingDelta;
@end

@implementation VFLScrollRecognizer

- (instancetype)init {
	self = [super init];
	if (self) {
		// 诊断：打印 UIPanGestureRecognizer 里所有含 scroll 的方法 selector。
		NSMutableArray *names = [NSMutableArray array];
		for (Class cls = [VFLScrollRecognizer class]; cls != Nil; cls = class_getSuperclass(cls)) {
			unsigned int count = 0;
			Method *methods = class_copyMethodList(cls, &count);
			for (unsigned int i = 0; i < count; i++) {
				NSString *n = NSStringFromSelector(method_getName(methods[i]));
				if ([n.lowercaseString containsString:@"scroll"]) [names addObject:n];
			}
			free(methods);
		}
		NSLog(@"[VFL scroll] 可用 scroll 方法: %@", names);
	}
	return self;
}

/// iPadOS 私有方法：触控板/鼠标滚动事件。UIScrollEvent 提供 delta。
- (void)_scrollingChangedWithEvent:(id)event {
	CGVector raw = CGVectorMake(0, 0);
	CGVector accel = CGVectorMake(0, 0);
	NSUInteger category = 0;
	if ([event respondsToSelector:NSSelectorFromString(@"nonAcceleratedDelta")]) {
		raw = ((CGVector (*)(id, SEL))objc_msgSend)(
			event, NSSelectorFromString(@"nonAcceleratedDelta"));
	}
	if ([event respondsToSelector:NSSelectorFromString(@"acceleratedDelta")]) {
		accel = ((CGVector (*)(id, SEL))objc_msgSend)(
			event, NSSelectorFromString(@"acceleratedDelta"));
	}
	if ([event respondsToSelector:NSSelectorFromString(@"_scrollDeviceCategory")]) {
		category = ((NSUInteger (*)(id, SEL))objc_msgSend)(
			event, NSSelectorFromString(@"_scrollDeviceCategory"));
	}
	static uint64_t scrollLog = 0;
	uint64_t n = __sync_add_and_fetch(&scrollLog, 1);
	if (n <= 6) {
		NSLog(@"[VFL scroll] #%llu cat=%lu raw=%.2f,%.2f accel=%.2f,%.2f",
			  (unsigned long long)n, (unsigned long)category,
			  raw.dx, raw.dy, accel.dx, accel.dy);
	}

	// phase 从 HID event flags 解析（VMOI 方案，比 UIScrollEvent.phase 可靠）：
	// flags>>24 的低字节是 HID 接触相位位：0x01=began 0x02=changed
	// 0x04=ended 0x08=cancelled 0x80=mayBegin → VZ 的 phase 位。
	NSUInteger phase = 4;  // 默认 changed
	id hidEvent = [event respondsToSelector:NSSelectorFromString(@"_hidEvent")]
		? ((id (*)(id, SEL))objc_msgSend)(event, NSSelectorFromString(@"_hidEvent")) : nil;
	if (hidEvent != nil) {
		static uint32_t (*getFlags)(CFTypeRef);
		static dispatch_once_t once;
		dispatch_once(&once, ^{
			getFlags = (uint32_t (*)(CFTypeRef))dlsym(RTLD_DEFAULT, "IOHIDEventGetEventFlags");
		});
		if (getFlags != NULL) {
			uint32_t flags = getFlags((__bridge CFTypeRef)hidEvent);
			NSUInteger bits = (flags >> 24) & 0xff;
			NSUInteger p = ((bits & 0x01) ? 0x01 : 0) |
						   ((bits & 0x02) ? 0x04 : 0) |
						   ((bits & 0x04) ? 0x08 : 0) |
						   ((bits & 0x08) ? 0x10 : 0) |
						   ((bits & 0x80) ? 0x20 : 0);
			if (p != 0) phase = p;
			if (n <= 8) {
				NSLog(@"[VFL scroll] #%llu flags=0x%08x bits=0x%lx phase=0x%lx",
					  (unsigned long long)n, flags, (unsigned long)bits, (unsigned long)p);
			}
		}
	}
	if (self.hidInput != nil && (fabs(raw.dx) > 0.01 || fabs(raw.dy) > 0.01 || (phase & 8))) {
		// 同时传 raw（scrollingDelta）和 iPad 加速值（acceleratedScrollingDelta）。
		// 只用 raw 时 guest 几乎不动（raw 很小）；guest 通常用加速值。
		[self.hidInput sendScrollDeltaX:raw.dx deltaY:raw.dy
						   acceleratedX:accel.dx acceleratedY:accel.dy phase:phase];
	}

	// 必须调 super：UIKit 依赖父类实现驱动识别流程（VMOI 也是先处理再 super）。
	Class superClass = class_getSuperclass([VFLScrollRecognizer class]);
	struct objc_super superInfo = { self, superClass };
	((void (*)(struct objc_super *, SEL, id))objc_msgSendSuper)(
		&superInfo, NSSelectorFromString(@"_scrollingChangedWithEvent:"), event);
}

@end
