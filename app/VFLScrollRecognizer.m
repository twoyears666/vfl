// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
#import <objc/message.h>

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

	// VMOI 映射：iPad Y 向下 → guest Y 向上，所以 dy 取负；发加速 delta。
	// phase：触控板用 4(changed)，由delta结束自然停下（简化，不做 momentum 桥）。
	if (self.hidInput != nil && (fabs(raw.dx) > 0.01 || fabs(raw.dy) > 0.01)) {
		[self.hidInput sendScrollDeltaX:accel.dx deltaY:accel.dy phase:4];
	}

	// 必须调 super：UIKit 依赖父类实现驱动识别流程（VMOI 也是先处理再 super）。
	Class superClass = class_getSuperclass([VFLScrollRecognizer class]);
	struct objc_super superInfo = { self, superClass };
	((void (*)(struct objc_super *, SEL, id))objc_msgSendSuper)(
		&superInfo, NSSelectorFromString(@"_scrollingChangedWithEvent:"), event);
}

@end
