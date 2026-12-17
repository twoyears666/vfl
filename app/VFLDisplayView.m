// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666
//
// 画面与触摸的私有 API 用法参考 nfzerox/VirtualMacOniPad（MIT License）：
// vz/host/VirtualMacApp.m 的 prepareFramebuffer 与 VZNativeTouchInput.m。
// VZ 在 iOS 上没有公开的 VZVirtualMachineView，只能用 _VZFramebufferView，
// 而且不能把它塞进 UIView 树（AppKit/UIKit 布局 ABI 不兼容），只取它的层。

#import "VFLDisplayView.h"

#import "VFLNSViewShim.h"
#import "VFLHIDInput.h"

#import <CoreFoundation/CoreFoundation.h>
#import <dlfcn.h>
#import <math.h>
#import <objc/message.h>
#import <objc/runtime.h>

/// 动态创建实例。走函数指针调用，ARC 不会把返回值当成 +1，
/// 所有权由调用方用一次 CFRelease 配平。
static id VFLAllocInstance(Class cls) {
	static id (*createInstance)(Class, size_t);
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		createInstance = (id (*)(Class, size_t))dlsym(RTLD_DEFAULT, "class_createInstance");
	});
	return createInstance != NULL ? createInstance(cls, 0) : nil;
}

static id VFLObjectForKey(id object, NSString *key) {
	if (object == nil) {
		return nil;
	}
	@try {
		return [object valueForKey:key];
	} @catch (NSException *exception) {
		return nil;
	}
}

static NSUInteger VFLFreeTouchIndex(NSUInteger occupied) {
	for (NSUInteger index = 0; index < 10; index++) {
		if ((occupied & (1UL << index)) == 0) {
			return index;
		}
	}
	return NSNotFound;
}

/// 按 aspectRatio（"W:H"）在 bounds 内算出居中显示区域；nil/非法时铺满。
/// 默认自动 = 铺满（跟容器走），设了比例就锁死该比例、留黑边。
static CGRect VFLAspectFrame(CGRect bounds, NSString *aspectRatio) {
	if (CGRectIsEmpty(bounds)) {
		return bounds;
	}
	if (aspectRatio.length == 0) {
		return bounds;
	}
	NSArray *parts = [aspectRatio componentsSeparatedByString:@":"];
	if (parts.count != 2) {
		return bounds;
	}
	double w = [parts[0] doubleValue];
	double h = [parts[1] doubleValue];
	if (w <= 0 || h <= 0) {
		return bounds;
	}
	double target = w / h;
	double actual = bounds.size.width / bounds.size.height;
	CGRect result = bounds;
	if (actual > target) {
		// 容器更宽：左右留黑边
		result.size.width = bounds.size.height * target;
		result.origin.x = (bounds.size.width - result.size.width) / 2.0;
	} else {
		// 容器更高：上下留黑边
		result.size.height = bounds.size.width / target;
		result.origin.y = (bounds.size.height - result.size.height) / 2.0;
	}
	return result;
}

@interface VFLDisplayView ()

@property (nonatomic, strong, nullable) id machine;
@property (nonatomic, strong) NSArray *framebuffers;
@property (nonatomic, strong, nullable) id touchDevice;
@property (nonatomic, strong, nullable) id framebufferView;
@property (nonatomic, weak, nullable) CALayer *displayLayer;
/// UITouch 指针 → 触控槽位（NSNumber）。
@property (nonatomic, strong) NSMutableDictionary<NSValue *, NSNumber *> *touchIndexes;
/// UITouch 指针 → 最近一次的归一化位置（NSValue 包 CGPoint）。
@property (nonatomic, strong) NSMutableDictionary<NSValue *, NSValue *> *touchPoints;
@property (nonatomic, assign) NSUInteger touchMask;
/// 触控板悬停手势：位置直接转成客户机指针（参考 VMOI handleHover）。
@property (nonatomic, strong, nullable) UIHoverGestureRecognizer *hoverRecognizer;
/// 最近一次指针位置（归一化），供点击时复用。
@property (nonatomic, assign) CGPoint lastPointerNormalized;

@end


/// 诊断用：打印 framebuffer 的观察者数量与最近一帧指针，判断画面到底有没有来帧。
static void VFLLogFramebufferState(id framebuffer, id view, NSString *phase) {
	if (framebuffer == nil) {
		return;
	}
	Class cls = object_getClass(framebuffer);
	Ivar observersIvar = class_getInstanceVariable(cls, "_observers");
	Ivar lastFrameIvar = class_getInstanceVariable(cls, "_lastFrameUpdate");
	Ivar rateIvar = class_getInstanceVariable(cls, "_currentFrameRate");
	const uint8_t *bytes = (const uint8_t *)(__bridge const void *)framebuffer;
	NSUInteger observerCount = 0;
	const void *first = NULL, *second = NULL;
	if (observersIvar != NULL) {
		const void *const *observers = (const void *const *)(bytes + ivar_getOffset(observersIvar));
		first = observers[0];
		second = observers[1];
		if (first != NULL && second != NULL) {
			observerCount = (NSUInteger)((const uint8_t *)second - (const uint8_t *)first) / 16;
		}
	}
	uint64_t rate = 0;
	if (rateIvar != NULL) {
		rate = *(const uint64_t *)(bytes + ivar_getOffset(rateIvar));
	}
	const void *lastFrame = NULL;
	if (lastFrameIvar != NULL) {
		const void *const *frame = (const void *const *)(bytes + ivar_getOffset(lastFrameIvar));
		lastFrame = frame[0];
	}
	NSLog(@"[VFL] framebuffer %@：observers=%lu rate=%llu lastFrame=%p window=%p",
		  phase, (unsigned long)observerCount, (unsigned long long)rate, lastFrame,
		  view != nil ? [view valueForKey:@"window"] : NULL);
}

@implementation VFLDisplayView

- (instancetype)initWithMachine:(id)machine {
	self = [super initWithFrame:CGRectZero];
	if (self) {
		_machine = machine;
		_touchIndexes = [NSMutableDictionary dictionary];
		_touchPoints = [NSMutableDictionary dictionary];
		_displayIndex = 0;
		self.backgroundColor = UIColor.blackColor;
		self.clipsToBounds = YES;
		self.multipleTouchEnabled = YES;
		[self reloadDevices];
		[self rebuildFramebufferView];
		// 触控板：hover 手势给客户机送指针位置；pointer interaction 隐藏 iPad 光标。
		if (@available(iOS 13.0, *)) {
			UIHoverGestureRecognizer *hover = [[UIHoverGestureRecognizer alloc]
				initWithTarget:self action:@selector(handleHover:)];
			hover.delegate = self;
			[self addGestureRecognizer:hover];
			self.hoverRecognizer = hover;
			UIPointerInteraction *pointer = [[UIPointerInteraction alloc] initWithDelegate:self];
			[self addInteraction:pointer];
		}
	}
	return self;
}

- (void)dealloc {
	[self teardownFramebufferView];
}

#pragma mark - 设备

- (void)reloadDevices {
	NSArray *graphicsDevices = VFLObjectForKey(self.machine, @"_graphicsDevices")
		?: VFLObjectForKey(self.machine, @"graphicsDevices");
	id graphicsDevice = [graphicsDevices isKindOfClass:NSArray.class] ? [graphicsDevices firstObject] : nil;
	NSArray *framebuffers = VFLObjectForKey(graphicsDevice, @"framebuffers");
	self.framebuffers = [framebuffers isKindOfClass:NSArray.class] ? framebuffers : @[];

	NSArray *touchDevices = VFLObjectForKey(self.machine, @"_multiTouchDevices");
	id device = [touchDevices isKindOfClass:NSArray.class] ? [touchDevices firstObject] : nil;
	self.touchDevice = [device respondsToSelector:NSSelectorFromString(@"sendMultiTouchEvents:")] ? device : nil;
}

- (BOOL)available {
	return self.framebufferView != nil;
}

- (NSUInteger)displayCount {
	return MAX((NSUInteger)1, self.framebuffers.count);
}

- (void)setDisplayIndex:(NSUInteger)displayIndex {
	NSUInteger limit = self.framebuffers.count;
	if (limit == 0 || displayIndex >= limit) {
		return;
	}
	if (_displayIndex == displayIndex && self.framebufferView != nil) {
		return;
	}
	_displayIndex = displayIndex;
	[self rebuildFramebufferView];
}

#pragma mark - Framebuffer

- (void)teardownFramebufferView {
	[self cancelAllTouches];
	[self.displayLayer removeFromSuperlayer];
	self.displayLayer = nil;
	self.framebufferView = nil;
}

- (void)rebuildFramebufferView {
	[self teardownFramebufferView];

	if (self.framebuffers.count == 0) {
		return;
	}
	Class viewClass = NSClassFromString(@"_VZFramebufferView");
	if (viewClass == Nil) {
		NSLog(@"[VFL] 没有 _VZFramebufferView，退回串口控制台");
		return;
	}
	id framebuffer = self.framebuffers[MIN(self.displayIndex, self.framebuffers.count - 1)];
	if (![framebuffer respondsToSelector:NSSelectorFromString(@"setFramebuffer:")] && framebuffer == nil) {
		return;
	}

	// 顺序照参考实现（VirtualMacOniPad）：先建视图、把它的层挂进容器，再
	// setFramebuffer:，最后补 viewDidMoveToWindow / layout。先 setFramebuffer
	// 再挂层时层拿不到内容，画面是空的。
	VZSetNSViewFrameRequestsSuppressed(NO);
	CGRect frame = VFLAspectFrame(self.bounds, self.aspectRatio);
	if (CGRectIsEmpty(frame)) {
		frame = CGRectMake(0, 0, 1280, 800);
	}
	id view = [[viewClass alloc] initWithFrame:frame];
	if (![view respondsToSelector:NSSelectorFromString(@"setFramebuffer:")]) {
		return;
	}
	if ([view respondsToSelector:@selector(setBackgroundColor:)]) {
		[view setValue:UIColor.blackColor forKey:@"backgroundColor"];
	}
	CALayer *layer = [view respondsToSelector:@selector(layer)] ? [view layer] : nil;
	if (layer == nil) {
		return;
	}
	layer.frame = frame;
	[self.layer insertSublayer:layer atIndex:0];
	if ([view respondsToSelector:NSSelectorFromString(@"setShowsCursor:")]) {
		((void (*)(id, SEL, BOOL))objc_msgSend)(view, NSSelectorFromString(@"setShowsCursor:"), NO);
	}
	@try {
		[view setValue:framebuffer forKey:@"framebuffer"];
	} @catch (NSException *exception) {
		NSLog(@"[VFL] 设置 framebuffer 失败：%@", exception.reason);
		return;
	}
	if ([view respondsToSelector:@selector(layout)]) {
		((void (*)(id, SEL))objc_msgSend)(view, NSSelectorFromString(@"layout"));
	}
	if ([view respondsToSelector:NSSelectorFromString(@"viewDidMoveToWindow")]) {
		((void (*)(id, SEL))objc_msgSend)(view, NSSelectorFromString(@"viewDidMoveToWindow"));
	}

	self.framebufferView = view;
	self.displayLayer = layer;
	VFLLogFramebufferState(framebuffer, view, @"挂载后");
	dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(3.0 * NSEC_PER_SEC)),
				   dispatch_get_main_queue(), ^{
		VFLLogFramebufferState(framebuffer, view, @"3 秒后");
	});
}

- (void)setAspectRatio:(NSString *)aspectRatio {
	if (_aspectRatio == aspectRatio || [_aspectRatio isEqualToString:aspectRatio]) {
		return;
	}
	_aspectRatio = [aspectRatio copy];
	[self setNeedsLayout];
}

- (void)layoutSubviews {
	[super layoutSubviews];
	CGRect frame = VFLAspectFrame(self.bounds, self.aspectRatio);
	self.displayLayer.frame = frame;
	// 建视图时 bounds 还是零，_VZFramebufferView 会按零尺寸建层、什么都不画。
	// 布局后把真实尺寸同步过去，再让它重新 layout。
	if (self.framebufferView != nil && !CGRectIsEmpty(frame)) {
		id view = self.framebufferView;
		if ([view respondsToSelector:NSSelectorFromString(@"setFrame:")]) {
			((void (*)(id, SEL, CGRect))objc_msgSend)(view,
				NSSelectorFromString(@"setFrame:"), frame);
		}
		if ([view respondsToSelector:NSSelectorFromString(@"layout")]) {
			((void (*)(id, SEL))objc_msgSend)(view, NSSelectorFromString(@"layout"));
		}
	}
}

/// 把 view 坐标（考虑比例黑边）转成归一化客户机指针坐标并发送。
- (void)sendPointerAtViewPoint:(CGPoint)point pressed:(BOOL)pressed {
	CGRect frame = VFLAspectFrame(self.bounds, self.aspectRatio);
	if (self.hidInput == nil || CGRectIsEmpty(frame)) {
		return;
	}
	double x = fmin(1.0, fmax(0.0, (point.x - frame.origin.x) / frame.size.width));
	double y = fmin(1.0, fmax(0.0, (point.y - frame.origin.y) / frame.size.height));
	self.lastPointerNormalized = CGPointMake(x, y);
	[self.hidInput sendPointerAtX:x y:y pressed:pressed];
}

#pragma mark - 触控板（悬停手势 + 指针交互）

/// iPad 触控板移动：光标到哪，客户机指针到哪（参考 VMOI handleHover）。
- (void)handleHover:(UIHoverGestureRecognizer *)recognizer {
	static uint64_t hoverCount = 0;
	uint64_t hc = __sync_add_and_fetch(&hoverCount, 1);
	CGPoint location = [recognizer locationInView:self];
	if (hc <= 6 || hc % 100 == 0) {
		NSLog(@"[VFL] hover#%llu state=%ld at=%.0f,%.0f",
			  (unsigned long long)hc, (long)recognizer.state, location.x, location.y);
	}
	[self sendPointerAtViewPoint:location pressed:NO];
}

/// 隐藏 iPad 系统光标：进到画面视图后只显示客户机自己的光标。
- (UIPointerStyle *)pointerInteraction:(UIPointerInteraction *)interaction
					  styleForRegion:(UIPointerRegion *)region {
	if (@available(iOS 14.0, *)) {
		return [UIPointerStyle hiddenPointerStyle];
	}
	return nil;
}

- (BOOL)gestureRecognizer:(UIGestureRecognizer *)gestureRecognizer
shouldRecognizeSimultaneouslyWithGestureRecognizer:(UIGestureRecognizer *)otherGestureRecognizer {
	return YES;
}

#pragma mark - 触摸（触屏点击 + 触控板点击）

- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
	static uint64_t touchCount = 0;
	uint64_t tc = __sync_add_and_fetch(&touchCount, 1);
	if (tc <= 6) {
		NSMutableArray *types = [NSMutableArray array];
		for (UITouch *t in touches) [types addObject:@(t.type)];
		NSLog(@"[VFL] touchBegan#%llu types=%@", (unsigned long long)tc, types);
	}
	for (UITouch *touch in touches) {
		// 触屏和触控板点击都转成客户机鼠标主键；触控板移动由 hover 处理。
		if (touch.type == UITouchTypeDirect || touch.type == UITouchTypeIndirectPointer) {
			[self sendPointerAtViewPoint:[touch locationInView:self] pressed:YES];
		}
	}
	[self sendTouches:[touches allObjects]];
}

- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
	for (UITouch *touch in touches) {
		if (touch.type == UITouchTypeIndirectPointer) {
			// 触控板按住拖动：UIKit 悬停会暂停，靠间接指针 touch 续上位置。
			[self sendPointerAtViewPoint:[touch locationInView:self] pressed:YES];
		}
	}
	[self sendTouches:[touches allObjects]];
}

- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
	for (UITouch *touch in touches) {
		if (touch.type == UITouchTypeDirect || touch.type == UITouchTypeIndirectPointer) {
			[self sendPointerAtViewPoint:[touch locationInView:self] pressed:NO];
		}
	}
	[self sendTouches:[touches allObjects]];
}

- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
	// 取消时松开按键，位置沿用最近一次（别跳到左上角）。
	if (self.hidInput != nil) {
		[self.hidInput sendPointerAtX:self.lastPointerNormalized.x
									y:self.lastPointerNormalized.y pressed:NO];
	}
	[self sendTouches:[touches allObjects]];
}

- (void)cancelAllTouches {
	if (self.touchIndexes.count == 0 || self.touchDevice == nil) {
		[self.touchIndexes removeAllObjects];
		[self.touchPoints removeAllObjects];
		self.touchMask = 0;
		return;
	}
	NSMutableArray<NSDictionary *> *frame = [NSMutableArray array];
	for (NSValue *key in self.touchIndexes) {
		CGPoint point = [self.touchPoints[key] CGPointValue];
		[frame addObject:@{ @"index": self.touchIndexes[key], @"phase": @4,
							@"x": @(point.x), @"y": @(point.y) }];
	}
	[self sendFrame:frame];
	[self.touchIndexes removeAllObjects];
	[self.touchPoints removeAllObjects];
	self.touchMask = 0;
}

- (void)sendTouches:(NSArray<UITouch *> *)touches {
	if (self.touchDevice == nil) {
		return;
	}

	NSMutableSet<NSValue *> *present = [NSMutableSet set];
	NSMutableArray<NSDictionary *> *frame = [NSMutableArray array];

	for (UITouch *touch in touches) {
		if (touch.type != UITouchTypeDirect) {
			continue;
		}
		NSValue *key = [NSValue valueWithPointer:(__bridge const void *)touch];
		[present addObject:key];

		NSInteger phase = (NSInteger)touch.phase;
		if (phase < 0 || phase > 4) {
			continue;
		}
		NSNumber *index = self.touchIndexes[key];
		if (phase == 0) {
			if (index != nil) {
				continue;
			}
			NSUInteger slot = VFLFreeTouchIndex(self.touchMask);
			if (slot == NSNotFound) {
				continue;
			}
			index = @(slot);
			self.touchIndexes[key] = index;
			self.touchMask |= (1UL << slot);
		}
		if (index == nil) {
			continue;
		}
		CGPoint point = [touch locationInView:self];
		CGFloat width = MAX(self.bounds.size.width, 1.0);
		CGFloat height = MAX(self.bounds.size.height, 1.0);
		CGPoint normalized = CGPointMake(fmin(1.0, fmax(0.0, point.x / width)),
										 fmin(1.0, fmax(0.0, point.y / height)));
		self.touchPoints[key] = [NSValue valueWithCGPoint:normalized];
		[frame addObject:@{
			@"index": index,
			@"phase": @(phase),
			@"x": @(normalized.x),
			@"y": @(normalized.y),
		}];
	}

	// 这一帧里没出现的手指保持按住，否则客户机会当成全部抬起。
	for (NSValue *key in self.touchIndexes) {
		if ([present containsObject:key]) {
			continue;
		}
		CGPoint point = [self.touchPoints[key] CGPointValue];
		[frame addObject:@{ @"index": self.touchIndexes[key], @"phase": @2,
							@"x": @(point.x), @"y": @(point.y) }];
	}

	[self sendFrame:frame];

	for (UITouch *touch in touches) {
		if (touch.phase != UITouchPhaseEnded && touch.phase != UITouchPhaseCancelled) {
			continue;
		}
		NSValue *key = [NSValue valueWithPointer:(__bridge const void *)touch];
		NSNumber *index = self.touchIndexes[key];
		if (index == nil) {
			continue;
		}
		self.touchMask &= ~(1UL << index.unsignedIntegerValue);
		[self.touchIndexes removeObjectForKey:key];
		[self.touchPoints removeObjectForKey:key];
	}
}

- (void)sendFrame:(NSArray<NSDictionary *> *)frame {
	if (frame.count == 0 || self.touchDevice == nil) {
		return;
	}
	Class touchClass = NSClassFromString(@"_VZTouch");
	Class eventClass = NSClassFromString(@"_VZMultiTouchEvent");
	if (touchClass == Nil || eventClass == Nil) {
		return;
	}

	NSMutableSet *touchObjects = [NSMutableSet set];
	for (NSDictionary *entry in frame) {
		CGPoint location = CGPointMake([entry[@"x"] doubleValue], [entry[@"y"] doubleValue]);
		id (*makeTouch)(id, SEL, unsigned char, NSInteger, CGPoint, NSInteger, double) =
			(id (*)(id, SEL, unsigned char, NSInteger, CGPoint, NSInteger, double))objc_msgSend;
		// 私有初始化器只能用函数指针调用，括号里的 CFRelease 平衡 +1。
		id raw = VFLAllocInstance(touchClass);
		id touch = makeTouch(raw,
							 NSSelectorFromString(@"initWithIndex:phase:location:swipeAim:timestamp:"),
							 (unsigned char)[entry[@"index"] unsignedIntegerValue],
							 [entry[@"phase"] integerValue],
							 location,
							 0,
							 NSProcessInfo.processInfo.systemUptime);
		if (touch != nil) {
			[touchObjects addObject:touch];
			CFRelease((__bridge CFTypeRef)touch);
		}
	}
	if (touchObjects.count == 0) {
		return;
	}

	id (*makeEvent)(id, SEL, id) = (id (*)(id, SEL, id))objc_msgSend;
	id rawEvent = VFLAllocInstance(eventClass);
	id multiTouchEvent = makeEvent(rawEvent,
								   NSSelectorFromString(@"initWithTouches:"),
								   touchObjects);
	if (multiTouchEvent == nil) {
		return;
	}
	((void (*)(id, SEL, id))objc_msgSend)(self.touchDevice,
										 NSSelectorFromString(@"sendMultiTouchEvents:"),
										 @[ multiTouchEvent ]);
	CFRelease((__bridge CFTypeRef)multiTouchEvent);
}

@end
