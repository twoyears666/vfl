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

#pragma mark - Guest 光标（hook VZ framebuffer cursor 回调，参考 VMOI）

/// VZFrameUpdateSharedPtr 是两个指针 {object, control}；object 指向光标结构。
/// 光标结构布局（VMOI 反编译 iPadOS 16.3.1）：
///   +0 pixels(void*) +8 width +12 height +16 bpp
///   +24 hotspotX +28 hotspotY +32 imagePresent +40 imageChanged
///   +48 guestX +52 guestY
typedef struct {
	const void *object;
	const void *control;
} VFLFrameUpdateSharedPtr;

static IMP gVFLCursorOriginalIMP = NULL;
static BOOL gVFLCursorHooked = NO;
static UIImageView *gVFLCursorImageView = nil;
static CGSize gVFLCursorPixelSize = {0, 0};
static CGPoint gVFLCursorHotspot = {0, 0};
static uint64_t gVFLCursorUpdateCount = 0;
/// guest 显示像素尺寸（从 framebufferSize 读，用于光标位置换算）。
static CGSize gVFLGuestDisplaySize = {0, 0};

/// 把光标像素数据转成 UIImage（bpp=4, RGBA）。
static UIImage *VFLCursorImageFromData(const uint8_t *cursor) {
	const void *pixels = *(const void *const *)(cursor + 0);
	uint32_t width = *(const uint32_t *)(cursor + 8);
	uint32_t height = *(const uint32_t *)(cursor + 12);
	uint32_t bpp = *(const uint32_t *)(cursor + 16);
	if (pixels == NULL || width == 0 || height == 0 || bpp != 4
		|| width > 4096 || height > 4096) {
		return nil;
	}
	size_t bytesPerRow = (size_t)width * bpp;
	CFDataRef data = CFDataCreate(kCFAllocatorDefault, pixels,
		(CFIndex)(bytesPerRow * height));
	CGDataProviderRef provider = data ? CGDataProviderCreateWithCFData(data) : NULL;
	CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
	CGImageRef cg = provider && space
		? CGImageCreate(width, height, 8, 32, bytesPerRow, space,
			(CGBitmapInfo)0x2004, provider, NULL, false, kCGRenderingIntentDefault)
		: NULL;
	UIImage *image = cg ? [UIImage imageWithCGImage:cg] : nil;
	if (cg) CGImageRelease(cg);
	if (space) CGColorSpaceRelease(space);
	if (provider) CGDataProviderRelease(provider);
	if (data) CFRelease(data);
	return image;
}

/// hook 回调：读 guest 光标位图+位置，更新光标 UIImageView。
static void VFLCursorUpdateTrampoline(id self, SEL selector, id framebuffer,
									  VFLFrameUpdateSharedPtr update) {
	const uint8_t *cursor = (const uint8_t *)update.object;
	if (cursor != NULL && gVFLCursorImageView != nil) {
		BOOL imageChanged = *(const uint8_t *)(cursor + 40) != 0;
		BOOL imagePresent = *(const uint8_t *)(cursor + 32) != 0;
		uint32_t width = *(const uint32_t *)(cursor + 8);
		uint32_t height = *(const uint32_t *)(cursor + 12);
		uint32_t hotspotX = *(const uint32_t *)(cursor + 24);
		uint32_t hotspotY = *(const uint32_t *)(cursor + 28);
		uint32_t guestX = *(const uint32_t *)(cursor + 48);
		uint32_t guestY = *(const uint32_t *)(cursor + 52);
		uint64_t count = __sync_add_and_fetch(&gVFLCursorUpdateCount, 1);
		if (count <= 4) {
			NSLog(@"[VFL cursor] #%llu pos=%u,%u imgChg=%d img=%d %ux%u",
				  (unsigned long long)count, guestX, guestY,
				  imageChanged, imagePresent, width, height);
		}
		UIImage *newImage = (imageChanged && imagePresent)
			? VFLCursorImageFromData(cursor) : nil;
		dispatch_async(dispatch_get_main_queue(), ^{
			if (imageChanged) {
				gVFLCursorImageView.image = newImage;
				gVFLCursorImageView.hidden = (newImage == nil);
				gVFLCursorPixelSize = newImage ? CGSizeMake(width, height) : CGSizeZero;
				gVFLCursorHotspot = newImage ? CGPointMake(hotspotX, hotspotY) : CGPointZero;
			}
			// 位置换算：guest 坐标 → view 坐标。使用当前光标视图的 bounds 作为显示区。
			UIView *host = gVFLCursorImageView.superview;
			if (host != nil && gVFLCursorPixelSize.width > 0) {
				CGRect displayArea = host.bounds;
				CGFloat gw = gVFLGuestDisplaySize.width > 0 ? gVFLGuestDisplaySize.width : 1600;
				CGFloat gh = gVFLGuestDisplaySize.height > 0 ? gVFLGuestDisplaySize.height : 1200;
				CGFloat sx = displayArea.size.width / gw;
				CGFloat sy = displayArea.size.height / gh;
				CGSize size = CGSizeMake(gVFLCursorPixelSize.width * sx,
										 gVFLCursorPixelSize.height * sy);
				CGPoint origin = CGPointMake(displayArea.origin.x +
					((CGFloat)guestX - gVFLCursorHotspot.x) * sx,
					displayArea.origin.y +
					((CGFloat)guestY - gVFLCursorHotspot.y) * sy);
				gVFLCursorImageView.frame = CGRectMake(origin.x, origin.y,
					size.width, size.height);
			}
		});
	}
	// 调用原始实现（保持 VZ 内部逻辑）。
	if (gVFLCursorOriginalIMP != NULL) {
		((void (*)(id, SEL, id, VFLFrameUpdateSharedPtr))gVFLCursorOriginalIMP)(
			self, selector, framebuffer, update);
	}
}

/// 安装 hook（只装一次）。
static void VFLInstallCursorHook(void) {
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		Class cls = objc_getClass("_VZFramebufferView");
		if (cls == Nil) return;
		SEL sel = NSSelectorFromString(@"framebuffer:didUpdateCursor:");
		Method method = class_getInstanceMethod(cls, sel);
		if (method == NULL) return;
		IMP orig = method_getImplementation(method);
		if (orig == NULL || orig == (IMP)VFLCursorUpdateTrampoline) return;
		gVFLCursorOriginalIMP = method_setImplementation(method,
			(IMP)VFLCursorUpdateTrampoline);
		gVFLCursorHooked = (gVFLCursorOriginalIMP != NULL);
		NSLog(@"[VFL cursor] hook installed=%d", gVFLCursorHooked);
	});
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

	// guest 显示尺寸（从 framebuffer 的 framebufferSize 读，用于光标位置换算）。
	id framebuffer = self.framebuffers.firstObject;
	if (framebuffer != nil) {
		NSValue *sizeValue = VFLObjectForKey(framebuffer, @"framebufferSize");
		if ([sizeValue isKindOfClass:NSValue.class]) {
			CGSize sz = sizeValue.CGSizeValue;
			if (sz.width > 0 && sz.height > 0) {
				gVFLGuestDisplaySize = sz;
				NSLog(@"[VFL cursor] guest display %.0fx%.0f", sz.width, sz.height);
			}
		}
	}

	// 安装 cursor hook + 建光标视图（VMOI 方案：显示 guest 自己的光标位图）。
	VFLInstallCursorHook();
	if (gVFLCursorImageView == nil) {
		gVFLCursorImageView = [[UIImageView alloc] initWithFrame:CGRectMake(0, 0, 24, 24)];
		gVFLCursorImageView.backgroundColor = UIColor.clearColor;
		gVFLCursorImageView.contentMode = UIViewContentModeScaleToFill;
		gVFLCursorImageView.userInteractionEnabled = NO;
		gVFLCursorImageView.hidden = YES;
	}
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
	// guest 光标视图（VMOI 方案）挂在 framebuffer 层之上。
	if (gVFLCursorImageView != nil) {
		[gVFLCursorImageView removeFromSuperview];
		[self addSubview:gVFLCursorImageView];
	}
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

/// 不让触摸传到 sublayer 的 _VZFramebufferView（AppKit view，
/// 收到 UIKit setNeedsLayout 会崩）。触摸由上层 overlay 处理。
- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event {
	if (self.hidden || !self.userInteractionEnabled) {
		return nil;
	}
	if (CGRectContainsPoint(self.bounds, point)) {
		return self;  // 只返回自己，不下钻到 framebuffer layer 的 view
	}
	return nil;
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
