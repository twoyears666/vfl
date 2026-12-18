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

#pragma mark - Guest 光标（hook VZ didUpdateCursor，两层解引用 + VMOI 偏移）

typedef struct { const void *object; const void *control; } VFLFrameUpdateSharedPtr;

static IMP gVFLCursorOriginalIMP = NULL;
static BOOL gVFLCursorHooked = NO;
static UIImageView *gVFLCursorImageView = nil;
static CGSize gVFLCursorPixelSize = {0, 0};
static CGPoint gVFLCursorHotspot = {0, 0};
static CGSize gVFLGuestSize = {0, 0};
static BOOL gVFLCursorHiddenForTouch = NO;
static uint64_t gVFLCursorCount = 0;
/// 最近一次 guest 光标归一化位置（SDDM 坐标系 0..1），供点击使用（所见即所点）。
static CGPoint gVFLCursorNormalized = {0, 0};
CGPoint VFLCursorCurrentNormalized(void) { return gVFLCursorNormalized; }
CGSize VFLGuestDisplaySize(void) { return gVFLGuestSize; }

/// 从 cursor 结构（+0 pixels +8 w +12 h +16 bpp +24/28 hotspot
/// +32 present +40 changed +48/52 guestXY）读位图。
static UIImage *VFLCursorImage(const uint8_t *c) {
	const void *pixels = *(const void *const *)(c + 0);
	uint32_t w = *(const uint32_t *)(c + 8), h = *(const uint32_t *)(c + 12);
	uint32_t bpp = *(const uint32_t *)(c + 16);
	if (!pixels || w == 0 || h == 0 || w > 4096 || h > 4096 || bpp != 4) return nil;
	size_t row = (size_t)w * bpp;
	CFDataRef data = CFDataCreate(kCFAllocatorDefault, pixels, (CFIndex)(row * h));
	CGDataProviderRef p = data ? CGDataProviderCreateWithCFData(data) : NULL;
	CGColorSpaceRef sp = CGColorSpaceCreateDeviceRGB();
	CGImageRef cg = p && sp ? CGImageCreate(w, h, 8, 32, row, sp,
		(CGBitmapInfo)(kCGBitmapByteOrder32Little | kCGImageAlphaPremultipliedFirst), p, NULL, false, kCGRenderingIntentDefault) : NULL;
	UIImage *img = cg ? [UIImage imageWithCGImage:cg] : nil;
	if (cg) CGImageRelease(cg); if (sp) CGColorSpaceRelease(sp);
	if (p) CGDataProviderRelease(p); if (data) CFRelease(data);
	return img;
}

static void VFLCursorTrampoline(id self, SEL sel, id fb, VFLFrameUpdateSharedPtr update) {
	// 关键：两层解引用（VMOI）。update.object 是 shared_ptr 的托管对象，
	// 它本身又是一个 {object, control}，object 才是真正的 cursor 结构。
	const VFLFrameUpdateSharedPtr *shared = (const VFLFrameUpdateSharedPtr *)update.object;
	const uint8_t *c = shared ? (const uint8_t *)shared->object : NULL;
	if (c != NULL && gVFLCursorImageView != nil) {
		BOOL changed = *(const uint8_t *)(c + 40) != 0;
		BOOL present = *(const uint8_t *)(c + 32) != 0;
		uint32_t w = *(const uint32_t *)(c + 8), h = *(const uint32_t *)(c + 12);
		uint32_t hx = *(const uint32_t *)(c + 24), hy = *(const uint32_t *)(c + 28);
		uint32_t gx = *(const uint32_t *)(c + 48), gy = *(const uint32_t *)(c + 52);
		uint64_t n = __sync_add_and_fetch(&gVFLCursorCount, 1);
		BOOL sane = (w > 0 && w <= 256 && h > 0 && h <= 256);
		if (n <= 4) {
			// 诊断：位图前 4 个像素 + guest 尺寸
			const uint32_t *px = *(const uint32_t *const *)(c + 0);
			NSLog(@"[VFL cursor] #%llu present=%d chg=%d %ux%u hot=%u,%u pos=%u,%u sane=%d guest=%.0fx%.0f px0=%08x,%08x,%08x,%08x",
				(unsigned long long)n, present, changed, w, h, hx, hy, gx, gy, sane,
				gVFLGuestSize.width, gVFLGuestSize.height,
				px ? px[0] : 0, px ? px[1] : 0, px ? px[2] : 0, px ? px[3] : 0);
		}
		if (sane && changed && present) {
			UIImage *img = VFLCursorImage(c);
			CGSize pixel = CGSizeMake(w, h);
			CGPoint hot = CGPointMake(hx, hy);
			dispatch_async(dispatch_get_main_queue(), ^{
				gVFLCursorImageView.image = img;
				gVFLCursorPixelSize = pixel;
				gVFLCursorHotspot = hot;
				gVFLCursorImageView.hidden = gVFLCursorHiddenForTouch;
			});
		} else if (changed && !present) {
			dispatch_async(dispatch_get_main_queue(), ^{ gVFLCursorImageView.hidden = YES; });
		}
		// 位置每次都更新（不依赖 present/changed），避免光标卡住。
		if (gx <= 8192 && gy <= 8192) {
			CGFloat cw = gVFLGuestSize.width > 0 ? gVFLGuestSize.width : 1600;
			CGFloat ch = gVFLGuestSize.height > 0 ? gVFLGuestSize.height : 1200;
			// clamp：guest 光标坐标可能超出 scanout（边缘/未更新），归一化必须 0..1。
			gVFLCursorNormalized = CGPointMake(fmin(1.0, fmax(0.0, gx / cw)),
												fmin(1.0, fmax(0.0, gy / ch)));
			dispatch_async(dispatch_get_main_queue(), ^{
				UIView *host = gVFLCursorImageView.superview;
				if (host != nil && gVFLCursorPixelSize.width > 0) {
					CGFloat gw = gVFLGuestSize.width > 0 ? gVFLGuestSize.width : 1600;
					CGFloat gh = gVFLGuestSize.height > 0 ? gVFLGuestSize.height : 1200;
					// 光标区域必须和画面显示区域一致：自动比例 = 铺满 bounds
					//（台前调度自由比例跟窗口走）；显式比例才 letterbox。
					CGRect area = host.bounds;
					NSString *ratio = nil;
					if ([host isKindOfClass:VFLDisplayView.class]) {
						ratio = ((VFLDisplayView *)host).aspectRatio;
					}
					if (ratio.length > 0) {
						NSArray<NSString *> *parts = [ratio componentsSeparatedByString:@":"];
						if (parts.count == 2) {
							double target = [parts[0] doubleValue] / [parts[1] doubleValue];
							double actual = area.size.width / area.size.height;
							if (target > 0) {
								if (actual > target) {
									area.size.width = area.size.height * target;
									area.origin.x = (host.bounds.size.width - area.size.width) / 2.0;
								} else {
									area.size.height = area.size.width / target;
									area.origin.y = (host.bounds.size.height - area.size.height) / 2.0;
								}
							}
						}
					}
					CGFloat scaleX = area.size.width / gw;
					CGFloat scaleY = area.size.height / gh;
					CGFloat scale = MIN(scaleX, scaleY);
					CGSize sz = CGSizeMake(gVFLCursorPixelSize.width * scale,
										   gVFLCursorPixelSize.height * scale);
					gVFLCursorImageView.frame = CGRectMake(
						area.origin.x + (CGFloat)gx * scaleX - gVFLCursorHotspot.x * scale,
						area.origin.y + (CGFloat)gy * scaleY - gVFLCursorHotspot.y * scale,
						sz.width, sz.height);
				}
			});
		}
	}
	if (gVFLCursorOriginalIMP) {
		((void (*)(id, SEL, id, VFLFrameUpdateSharedPtr))gVFLCursorOriginalIMP)(
			self, sel, fb, update);
	}
}

static void VFLInstallCursorHook(void) {
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		Class cls = objc_getClass("_VZFramebufferView");
		Method m = class_getInstanceMethod(cls, NSSelectorFromString(@"framebuffer:didUpdateCursor:"));
		if (!m) return;
		IMP orig = method_getImplementation(m);
		if (!orig || orig == (IMP)VFLCursorTrampoline) return;
		gVFLCursorOriginalIMP = method_setImplementation(m, (IMP)VFLCursorTrampoline);
		gVFLCursorHooked = (gVFLCursorOriginalIMP != NULL);
		NSLog(@"[VFL cursor] hook=%d", gVFLCursorHooked);
	});
}

/// 触屏时隐藏 guest 光标（用户期望触屏无鼠标），触控板时显示（游戏时 guest 自己隐藏）。
void VFLCursorSetHiddenForTouch(BOOL hidden) {
	gVFLCursorHiddenForTouch = hidden;
	dispatch_async(dispatch_get_main_queue(), ^{
		gVFLCursorImageView.hidden = hidden || gVFLCursorImageView.image == nil;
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

- (void)setGuestSize:(CGSize)guestSize {
	_guestSize = guestSize;
	if (guestSize.width > 0 && guestSize.height > 0) {
		gVFLGuestSize = guestSize;
		NSLog(@"[VFL cursor] guest size %.0fx%.0f", guestSize.width, guestSize.height);
	}
}

- (void)reloadDevices {
	NSArray *graphicsDevices = VFLObjectForKey(self.machine, @"_graphicsDevices")
		?: VFLObjectForKey(self.machine, @"graphicsDevices");
	id graphicsDevice = [graphicsDevices isKindOfClass:NSArray.class] ? [graphicsDevices firstObject] : nil;
	NSArray *framebuffers = VFLObjectForKey(graphicsDevice, @"framebuffers");
	self.framebuffers = [framebuffers isKindOfClass:NSArray.class] ? framebuffers : @[];

	NSArray *touchDevices = VFLObjectForKey(self.machine, @"_multiTouchDevices");
	id device = [touchDevices isKindOfClass:NSArray.class] ? [touchDevices firstObject] : nil;
	self.touchDevice = [device respondsToSelector:NSSelectorFromString(@"sendMultiTouchEvents:")] ? device : nil;

	// guest 尺寸：由 HostService 从 definition 传入（scanout 配置在 device 对象上读不到）。
	if (self.guestSize.width > 0 && self.guestSize.height > 0) {
		gVFLGuestSize = self.guestSize;
	}
	NSLog(@"[VFL cursor] guest size %.0fx%.0f", gVFLGuestSize.width, gVFLGuestSize.height);
	// 安装 cursor hook + 建光标视图
	VFLInstallCursorHook();
	if (gVFLCursorImageView == nil) {
		gVFLCursorImageView = [[UIImageView alloc] initWithFrame:CGRectMake(0, 0, 24, 24)];
		gVFLCursorImageView.backgroundColor = UIColor.clearColor;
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
	CGRect frame = VFLAspectFrame(self.bounds, VFLDisplayRatio(self));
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

/// aspectRatio 为空 = 自动：铺满容器（跟台前调度的自由比例窗口走）。
/// 只有显式设了比例才 letterbox。
static NSString *VFLDisplayRatio(VFLDisplayView *view) {
	return view.aspectRatio;
}

- (void)layoutSubviews {
	[super layoutSubviews];
	CGRect frame = VFLAspectFrame(self.bounds, VFLDisplayRatio(self));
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

- (UIImage *)snapshotImage {
	if (self.displayLayer == nil || CGRectIsEmpty(self.bounds)) {
		return nil;
	}
	UIGraphicsImageRenderer *renderer = [[UIGraphicsImageRenderer alloc]
		initWithSize:self.bounds.size];
	return [renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx) {
		[self.displayLayer renderInContext:ctx.CGContext];
	}];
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
