// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLInputOverlayView.h"
#import "VFLHIDInput.h"
#import <GameController/GameController.h>
#import "VFLDisplayView.h"
#import "VFLScrollRecognizer.h"

/// 按 aspectRatio 在 bounds 内算出居中显示区域；nil/非法时铺满。
static CGRect VFLOverlayAspectFrame(CGRect bounds, NSString *aspectRatio) {
	if (CGRectIsEmpty(bounds) || aspectRatio.length == 0) {
		return bounds;
	}
	NSArray *parts = [aspectRatio componentsSeparatedByString:@":"];
	if (parts.count != 2) {
		return bounds;
	}
	double w = [parts[0] doubleValue], h = [parts[1] doubleValue];
	if (w <= 0 || h <= 0) {
		return bounds;
	}
	double target = w / h, actual = bounds.size.width / bounds.size.height;
	CGRect result = bounds;
	if (actual > target) {
		result.size.width = bounds.size.height * target;
		result.origin.x = (bounds.size.width - result.size.width) / 2.0;
	} else {
		result.size.height = bounds.size.width / target;
		result.origin.y = (bounds.size.height - result.size.height) / 2.0;
	}
	return result;
}

/// 画一个鼠标箭头（白填充 + 黑描边），作为 VFL 自己的光标。
static UIImage *VFLOverlayCursorImage(void) {
	static UIImage *image = nil;
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		CGSize size = CGSizeMake(24, 30);
		UIGraphicsImageRenderer *renderer = [[UIGraphicsImageRenderer alloc] initWithSize:size];
		image = [renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx) {
			CGContextRef c = ctx.CGContext;
			// 箭头路径（经典鼠标指针形状）
			CGMutablePathRef path = CGPathCreateMutable();
			CGPathMoveToPoint(path, NULL, 2, 1);
			CGPathAddLineToPoint(path, NULL, 2, 24);
			CGPathAddLineToPoint(path, NULL, 8, 18);
			CGPathAddLineToPoint(path, NULL, 12, 27);
			CGPathAddLineToPoint(path, NULL, 16, 25);
			CGPathAddLineToPoint(path, NULL, 12, 16);
			CGPathAddLineToPoint(path, NULL, 20, 16);
			CGPathCloseSubpath(path);
			CGContextSetFillColorWithColor(c, UIColor.whiteColor.CGColor);
			CGContextSetStrokeColorWithColor(c, UIColor.blackColor.CGColor);
			CGContextSetLineWidth(c, 1.5);
			CGContextAddPath(c, path);
			CGContextDrawPath(c, kCGPathFillStroke);
			CGPathRelease(path);
		}];
	});
	return image;
}

@interface VFLInputOverlayView ()
@property (nonatomic, strong) UIHoverGestureRecognizer *hoverRecognizer;
@property (nonatomic, assign) CGPoint lastNormalized;
/// 合并的鼠标按钮位（GCMouse 硬件按钮 | 触屏/间接指针按钮），VMOI 同款。
@property (nonatomic, assign) NSUInteger pointerButtons;
@property (nonatomic, strong) UIPanGestureRecognizer *scrollPan;
@property (nonatomic, assign) CGPoint lastScrollTranslation;
@property (nonatomic, strong) UIImageView *cursorView;
@end

@implementation VFLInputOverlayView

- (instancetype)initWithFrame:(CGRect)frame {
	self = [super initWithFrame:frame];
	if (self) {
		self.backgroundColor = UIColor.clearColor;
		self.multipleTouchEnabled = YES;
		self.opaque = NO;
		_showsOwnCursor = NO;
		self.cursorView = [[UIImageView alloc] initWithImage:VFLOverlayCursorImage()];
		self.cursorView.frame = CGRectMake(0, 0, 24, 30);
		self.cursorView.hidden = YES;
		self.cursorView.userInteractionEnabled = NO;
		[self addSubview:self.cursorView];
		if (@available(iOS 13.0, *)) {
			UIHoverGestureRecognizer *hover = [[UIHoverGestureRecognizer alloc]
				initWithTarget:self action:@selector(handleHover:)];
			[self addGestureRecognizer:hover];
			self.hoverRecognizer = hover;
			UIPointerInteraction *pointer = [[UIPointerInteraction alloc] initWithDelegate:self];
			[self addInteraction:pointer];
			// 触控板点击走 GCMouse 按钮（不是 touchesBegan），照抄 VMOI。
			[self installGCMouseButtons];
			// 触控板滚动：照抄 VMOI —— allowedScrollTypesMask 是关键开关，
			// allowedTouchTypes=@[] 表示这是滚轮识别器（不是触摸识别器）。
			VFLScrollRecognizer *scroll = [[VFLScrollRecognizer alloc]
				initWithTarget:self action:@selector(handleScrollFallback:)];
			if (@available(iOS 13.0, *)) {
				scroll.allowedScrollTypesMask = UIScrollTypeMaskAll;
			}
			scroll.allowedTouchTypes = @[];
			scroll.cancelsTouchesInView = NO;
			scroll.hidInput = self.hidInput;
			[self addGestureRecognizer:scroll];
			// 触屏双指滚动（VMOI 同款）：allowedTouchTypes=Direct, min/max=2。
			UIPanGestureRecognizer *touchScroll = [[UIPanGestureRecognizer alloc]
				initWithTarget:self action:@selector(handlePanScroll:)];
			touchScroll.minimumNumberOfTouches = 2;
			touchScroll.maximumNumberOfTouches = 2;
			touchScroll.allowedTouchTypes = @[ @(UITouchTypeDirect) ];
			touchScroll.cancelsTouchesInView = NO;
			[self addGestureRecognizer:touchScroll];
		}
	}
	return self;
}

- (void)setShowsOwnCursor:(BOOL)showsOwnCursor {
	_showsOwnCursor = showsOwnCursor;
	self.cursorView.hidden = !showsOwnCursor;
}

- (void)setInputEnabled:(BOOL)inputEnabled {
	_inputEnabled = inputEnabled;
	self.userInteractionEnabled = inputEnabled;
	self.hidden = !inputEnabled;
	if (!inputEnabled) self.cursorView.hidden = YES;
}

/// 始终拦截显示区域的触摸，避免事件传到下面的 _VZFramebufferView
/// （它是 AppKit view，收到 UIKit 的 setNeedsLayout 会崩）。
- (BOOL)pointInside:(CGPoint)point withEvent:(UIEvent *)event {
	if (!self.inputEnabled) {
		return [super pointInside:point withEvent:event];
	}
	return CGRectContainsPoint(self.bounds, point);
}

- (void)handleScrollFallback:(UIPanGestureRecognizer *)g {
	static uint64_t n = 0;
	uint64_t c = __sync_add_and_fetch(&n, 1);
	if (c <= 3) NSLog(@"[VFL scroll] action#%llu state=%ld", (unsigned long long)c, (long)g.state);
}

/// 与 VFLDisplayView 一致的显示比例（aspectRatio 为空时用 guest 尺寸比例）。
- (NSString *)displayRatio {
	if (self.aspectRatio.length > 0) return self.aspectRatio;
	CGSize gs = VFLGuestDisplaySize();
	if (gs.width > 0 && gs.height > 0) {
		return [NSString stringWithFormat:@"%.0f:%.0f", gs.width, gs.height];
	}
	return nil;
}

- (void)setHidInput:(VFLHIDInput *)hidInput {
	_hidInput = hidInput;
	for (UIGestureRecognizer *g in self.gestureRecognizers) {
		if ([g isKindOfClass:VFLScrollRecognizer.class]) {
			((VFLScrollRecognizer *)g).hidInput = hidInput;
		}
	}
}

- (void)sendPoint:(CGPoint)point pressed:(BOOL)pressed {
	CGRect frame = VFLOverlayAspectFrame(self.bounds, [self displayRatio]);
	if (CGRectIsEmpty(frame)) {
		return;
	}
	double x = fmin(1.0, fmax(0.0, (point.x - frame.origin.x) / frame.size.width));
	double y = fmin(1.0, fmax(0.0, (point.y - frame.origin.y) / frame.size.height));
	self.lastNormalized = CGPointMake(x, y);
	// VFL 自绘光标：本机 VZ 的 setShowsCursor:YES 会崩溃，guest 光标无法渲染，
	// 只能用自绘箭头（隐藏 iPad 光标 + 自绘跟随）作为唯一稳定的可见光标方案。
	if (self.showsOwnCursor && self.cursorView != nil) {
		CGPoint anchor = CGPointMake(frame.origin.x + x * frame.size.width,
									 frame.origin.y + y * frame.size.height);
		self.cursorView.frame = CGRectMake(anchor.x - 2.0, anchor.y - 1.0, 24, 30);
		self.cursorView.hidden = NO;
	}
	[self.hidInput sendPointerAtX:x y:y pressed:pressed];
}

#pragma mark - 触控板 hover

/// 触控板点击（GCMouse.leftButton）→ 客户机鼠标按下/松开（VMOI 同款）。
- (void)installGCMouseButtons {
	GCMouse *mouse = GCMouse.current;
	if (mouse == nil) {
		NSLog(@"[VFL overlay] GCMouse 无（等连接通知）");
		[[NSNotificationCenter defaultCenter] addObserver:self
			selector:@selector(gcMouseChanged:) name:GCMouseDidConnectNotification object:nil];
		return;
	}
	__weak typeof(self) weakSelf = self;
	mouse.mouseInput.leftButton.pressedChangedHandler =
		^(GCControllerButtonInput *button, float value, BOOL pressed) {
		typeof(self) strongSelf = weakSelf;
		if (strongSelf == nil || !strongSelf.inputEnabled) return;
		if (pressed) strongSelf.pointerButtons |= 1; else strongSelf.pointerButtons &= ~1UL;
		// VMOI 同款：用 host 鼠标位置（hover 实时位置），不用 guest 光标位置——
		// guest 光标有延迟，按下瞬间位置会跳，导致拖拽选中框错位。
		CGPoint p = strongSelf.lastNormalized;
		// clamp：guest 光标位置可能越界
		p.x = fmin(1.0, fmax(0.0, p.x));
		p.y = fmin(1.0, fmax(0.0, p.y));
		[strongSelf.hidInput sendPointerAtX:p.x y:p.y pressed:(strongSelf.pointerButtons != 0)];
		NSLog(@"[VFL overlay] GC left click pressed=%d buttons=0x%lx at=%.3f,%.3f",
			  pressed, (unsigned long)strongSelf.pointerButtons, p.x, p.y);
	};
	mouse.mouseInput.rightButton.pressedChangedHandler =
		^(GCControllerButtonInput *button, float value, BOOL pressed) {
		typeof(self) strongSelf = weakSelf;
		if (strongSelf == nil || !strongSelf.inputEnabled) return;
		CGPoint p = strongSelf.lastNormalized;
		[strongSelf.hidInput sendPointerAtX:p.x y:p.y pressed:pressed];
	};
	NSLog(@"[VFL overlay] GCMouse 按钮已装");
}

- (void)gcMouseChanged:(NSNotification *)note {
	[self installGCMouseButtons];
}

- (void)handleHover:(UIHoverGestureRecognizer *)recognizer {
	static uint64_t hc = 0;
	uint64_t n = __sync_add_and_fetch(&hc, 1);
	CGPoint p = [recognizer locationInView:self];
	if (n <= 5) {
		NSLog(@"[VFL overlay] hover#%llu state=%ld at=%.0f,%.0f enabled=%d",
			  (unsigned long long)n, (long)recognizer.state, p.x, p.y, self.inputEnabled);
	}
	// 触控板/键盘操作：隐藏 guest 光标（跟随系统指针）。
	VFLCursorSetHiddenForTouch(NO);  // 触控板：显示 guest 光标
	[self sendPoint:p pressed:(self.pointerButtons != 0)];
}

/// 双指滚动：UIPan 的 translation 差分 → HID 滚轮事件（VMOI 兜底方案）。
- (void)handlePanScroll:(UIPanGestureRecognizer *)pan {
	if (self.hidInput == nil || !self.inputEnabled) return;
	static uint64_t scrollLog = 0;
	uint64_t sl = __sync_add_and_fetch(&scrollLog, 1);
	CGPoint t = [pan translationInView:self];
	if (sl <= 5) NSLog(@"[VFL overlay] pan#%llu state=%ld touches=%lu t=%.0f,%.0f",
		(unsigned long long)sl, (long)pan.state,
		(unsigned long)pan.numberOfTouches, t.x, t.y);
	UIGestureRecognizerState st = pan.state;
	NSUInteger phase = st == UIGestureRecognizerStateBegan ? 1
		: st == UIGestureRecognizerStateEnded || st == UIGestureRecognizerStateCancelled ? 8 : 4;
	double dx = t.x - self.lastScrollTranslation.x;
	double dy = t.y - self.lastScrollTranslation.y;
	self.lastScrollTranslation = t;
	if (st == UIGestureRecognizerStateBegan) {
		self.lastScrollTranslation = CGPointZero;
		return;
	}
	if (fabs(dx) > 0.5 || fabs(dy) > 0.5) {
		[self.hidInput sendScrollDeltaX:dx deltaY:dy phase:phase];
	}
}

#pragma mark - 触摸（触屏 + 触控板点击）

- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event {
	// 台前调度窗口顶部 24pt 是系统标题栏（safeArea 之上），
	// 画面铺满到这里，但触控不响应，避免和系统拖窗口手势冲突。
	if (self.safeAreaInsets.top > 0 && point.y < self.safeAreaInsets.top) {
		return nil;
	}
	return [super hitTest:point withEvent:event];
}

- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
	static uint64_t tc = 0;
	uint64_t n = __sync_add_and_fetch(&tc, 1);
	for (UITouch *touch in touches) {
		// 只有触屏（direct）才隐藏 guest 光标；触控板点击是 indirect pointer，
		// 不能隐藏（之前无条件隐藏 → 按住鼠标时光标消失）。
		if (touch.type == UITouchTypeDirect) {
			VFLCursorSetHiddenForTouch(YES);
		}
		if (n <= 5) {
			NSLog(@"[VFL overlay] touchBegan#%llu type=%ld at=%.0f,%.0f enabled=%d",
				  (unsigned long long)n, (long)touch.type,
				  [touch locationInView:self].x, [touch locationInView:self].y, self.inputEnabled);
		}
		self.pointerButtons |= 1;
		[self sendPoint:[touch locationInView:self] pressed:YES];
	}
}

- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
	for (UITouch *touch in touches) {
		// 拖动时保持按下；触控板按住期间 hover 会暂停，靠这里续位置。
		[self sendPoint:[touch locationInView:self] pressed:(self.pointerButtons != 0)];
	}
}

- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
	for (UITouch *touch in touches) {
		self.pointerButtons &= ~1UL;
		[self sendPoint:[touch locationInView:self] pressed:(self.pointerButtons != 0)];
	}
}

- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
	self.pointerButtons = 0;
	if (self.hidInput != nil) {
		[self.hidInput sendPointerAtX:self.lastNormalized.x
									y:self.lastNormalized.y pressed:NO];
	}
}

- (BOOL)gestureRecognizer:(UIGestureRecognizer *)g
shouldRecognizeSimultaneouslyWithGestureRecognizer:(UIGestureRecognizer *)other {
	return YES;
}

#pragma mark - 隐藏 iPad 系统光标

- (UIPointerRegion *)pointerInteraction:(UIPointerInteraction *)interaction
					  regionForRequest:(UIPointerRegionRequest *)request
						 defaultRegion:(UIPointerRegion *)defaultRegion {
	return [UIPointerRegion regionWithRect:self.bounds identifier:@"VFLDisplay"];
}

- (UIPointerStyle *)pointerInteraction:(UIPointerInteraction *)interaction
					  styleForRegion:(UIPointerRegion *)region {
	// 用 Linux guest 自己的光标：隐藏 iPad 系统指针，避免双重光标。
	if (@available(iOS 14.0, *)) {
		return [UIPointerStyle hiddenPointerStyle];
	}
	return nil;
}

@end
