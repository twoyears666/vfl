// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
#import <objc/message.h>

#import "VFLScrollRecognizer.h"
#import "VFLHIDInput.h"

@interface VFLScrollRecognizer ()
@property (nonatomic, assign) CGVector pendingDelta;
@end

@implementation VFLScrollRecognizer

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

	// 不调 super：我们只需要滚动 delta 转发给客户机，不需要 UIKit 手势状态。
}

@end
