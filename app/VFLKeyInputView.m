// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLKeyInputView.h"
#import "VFLCustomButtons.h"

#pragma mark - 按键映射

/// HID 用法号 → 终端要发送的字符序列。
/// applicationCursorKeys 为 YES 时方向键按 DECCKM 发 SS3。
static NSString *VFLTextForHIDUsage(uint16_t usage, BOOL applicationCursorKeys) {
	switch (usage) {
		case 0x29: return @"\x1b";    // Esc
		case 0x2B: return @"\t";      // Tab
		case 0x28: return @"\r";      // Return
		case 0x58: return @"\r";      // 小键盘回车
		case 0x2A: return @"\x7f";    // Backspace
		case 0x4C: return @"\x1b[3~"; // Delete
		case 0x4F: return applicationCursorKeys ? @"\x1bOC" : @"\x1b[C"; // Right
		case 0x50: return applicationCursorKeys ? @"\x1bOD" : @"\x1b[D"; // Left
		case 0x51: return applicationCursorKeys ? @"\x1bOB" : @"\x1b[B"; // Down
		case 0x52: return applicationCursorKeys ? @"\x1bOA" : @"\x1b[A"; // Up
		case 0x4A: return @"\x1b[H";  // Home
		case 0x4D: return @"\x1b[F";  // End
		case 0x4B: return @"\x1b[5~"; // PageUp
		case 0x4E: return @"\x1b[6~"; // PageDown
		default: return nil;
	}
}

/// 控制字符（退格、回车、Tab、Esc）→ 终端字符。
static NSString *VFLTextForControlCharacter(unichar character) {
	switch (character) {
		case 0x08: case 0x7F: return @"\x7f";
		case 0x0D: case 0x0A: return @"\r";
		case 0x09: return @"\t";
		case 0x1B: return @"\x1b";
	}
	return nil;
}

/// 可打印字符 → HID usage + 是否按 Shift（用于软键盘输入转 HID 给图形界面）。
static BOOL VFLUsageForCharacter(unichar c, uint16_t *usage, BOOL *shift) {
	*shift = NO;
	if (c >= 'a' && c <= 'z') { *usage = 0x04 + (c - 'a'); return YES; }  // HID 键盘 a=0x04
	if (c >= 'A' && c <= 'Z') { *usage = 0x04 + (c - 'A'); *shift = YES; return YES; }
	if (c >= '1' && c <= '9') { *usage = 0x1E + (c - '1'); return YES; }  // 1=0x1E
	if (c == '0') { *usage = 0x27; return YES; }
	switch (c) {
		case ' ': *usage = 0x2C; return YES;
		case '\n': case '\r': *usage = 0x28; return YES;  // Enter
		case '-': *usage = 0x2D; return YES;
		case '=': *usage = 0x2E; return YES;
		case '[': *usage = 0x2F; return YES;
		case ']': *usage = 0x30; return YES;
		case '\\': *usage = 0x31; return YES;
		case ';': *usage = 0x33; return YES;
		case '\'': *usage = 0x34; return YES;
		case '`': *usage = 0x35; return YES;
		case ',': *usage = 0x36; return YES;
		case '.': *usage = 0x37; return YES;
		case '/': *usage = 0x38; return YES;
		case '_': *usage = 0x2D; *shift = YES; return YES;
		case '+': *usage = 0x2E; *shift = YES; return YES;
		case ':': *usage = 0x33; *shift = YES; return YES;
		case '"': *usage = 0x34; *shift = YES; return YES;
		case '~': *usage = 0x35; *shift = YES; return YES;
		case '<': *usage = 0x36; *shift = YES; return YES;
		case '>': *usage = 0x37; *shift = YES; return YES;
		case '?': *usage = 0x38; *shift = YES; return YES;
		default: return NO;
	}
}

/// 这些键需要长按连发。
static BOOL VFLUsageRepeats(uint16_t usage) {
	switch (usage) {
		case 0x2A: case 0x4C:
		case 0x4F: case 0x50: case 0x51: case 0x52:
		case 0x4A: case 0x4D: case 0x4B: case 0x4E:
			return YES;
	}
	return NO;
}

#pragma mark -

@interface VFLKeyInputView () <UITextFieldDelegate>

/// 已按下、还没抬起的键（HID 用法号）。
@property (nonatomic, strong) NSMutableSet<NSNumber *> *pressedUsages;
@property (nonatomic, strong) UITextField *softKeyboardField;
/// 软键盘 accessory 按键条（VMOI 26 键），只在软键盘唤起时出现。
@property (nonatomic, strong) UIView *accessoryBar;
/// 当前按住的修饰键（⇧⌃⌥⌘ 切换保持）。
@property (nonatomic, strong) NSMutableSet<NSNumber *> *heldModifiers;
/// 每个键独立维护“首次延迟”和“重复”两个 timer，互不取消。
@property (nonatomic, strong) NSMutableDictionary<NSNumber *, NSTimer *> *keyRepeatDelayTimers;
@property (nonatomic, strong) NSMutableDictionary<NSNumber *, NSTimer *> *keyRepeatTimers;

@end

@implementation VFLKeyInputView

- (instancetype)initWithFrame:(CGRect)frame {
	self = [super initWithFrame:frame];
	if (self) {
		_pressedUsages = [NSMutableSet set];
		_heldModifiers = [NSMutableSet set];
		_keyRepeatDelayTimers = [NSMutableDictionary dictionary];
		_keyRepeatTimers = [NSMutableDictionary dictionary];
		self.backgroundColor = [UIColor colorWithWhite:0.09 alpha:0.94];
		self.userInteractionEnabled = YES;
	}
	return self;
}

- (BOOL)canBecomeFirstResponder {
	return YES;
}

- (BOOL)resignFirstResponder {
	[self stopAllKeyRepeat];
	// 释放按住的修饰键，避免 guest 收到卡住的 Shift/Ctrl。
	for (NSNumber *usage in [self.heldModifiers copy]) {
		if (self.hidHandler != nil) {
			self.hidHandler((uint16_t)usage.unsignedShortValue, NO);
		}
	}
	[self.heldModifiers removeAllObjects];
	return [super resignFirstResponder];
}

- (void)dealloc {
	[self stopAllKeyRepeat];
}

- (void)focus {
	// 软键盘输入框占着第一响应者时，外接键盘事件不会走 pressesBegan。
	// 先收掉它（只有用户显式点键盘按钮才会再弹出），再把输入焦点交回本视图。
	if (self.softKeyboardField.isFirstResponder) {
		[self.softKeyboardField resignFirstResponder];
	}
	BOOL ok = [self becomeFirstResponder];
	NSLog(@"[VFL key] focus -> %@ (softKb=%d)", ok ? @"YES" : @"NO",
		  self.softKeyboardField.isFirstResponder);
}

- (void)showSoftKeyboard {
	if (self.softKeyboardField == nil) {
		UITextField *field = [[UITextField alloc] initWithFrame:CGRectMake(-8.0, -8.0, 1.0, 1.0)];
		field.delegate = self;
		field.autocorrectionType = UITextAutocorrectionTypeNo;
		field.autocapitalizationType = UITextAutocapitalizationTypeNone;
		field.spellCheckingType = UITextSpellCheckingTypeNo;
		field.smartQuotesType = UITextSmartQuotesTypeNo;
		field.smartDashesType = UITextSmartDashesTypeNo;
		field.keyboardAppearance = UIKeyboardAppearanceDark;
		field.textColor = UIColor.clearColor;
		field.tintColor = UIColor.clearColor;
		// 常驻一个空格：内容为空时退格不会触发 delegate。
		field.text = @" ";
		// 按键条作为软键盘 accessory：只在软键盘唤起时出现。
		field.inputAccessoryView = [self buildAccessoryBar];
		[self addSubview:field];
		self.softKeyboardField = field;
	}
	[self.softKeyboardField becomeFirstResponder];
}

- (void)hideSoftKeyboard {
	[self.softKeyboardField resignFirstResponder];
	[self becomeFirstResponder];
}

- (BOOL)isSoftKeyboardVisible {
	return self.softKeyboardField.isFirstResponder;
}

#pragma mark - UITextFieldDelegate

- (BOOL)textField:(UITextField *)textField
	shouldChangeCharactersInRange:(NSRange)range
				replacementString:(NSString *)string {
	if (string.length == 0) {
		[self sendText:@"\x7f"];
	} else {
		[self sendText:string];
	}
	// 文本只借它来触发回调，内容不留。
	textField.text = @" ";
	return NO;
}

- (BOOL)textFieldShouldReturn:(UITextField *)textField {
	[self sendText:@"\r"];
	return NO;
}

- (void)textFieldDidEndEditing:(UITextField *)textField {
	[self becomeFirstResponder];
}

#pragma mark - 底部单键

- (UIView *)buildAccessoryBar {
	UIInputView *bar = [[UIInputView alloc]
		initWithFrame:CGRectMake(0, 0, UIScreen.mainScreen.bounds.size.width, 52)
		inputViewStyle:UIInputViewStyleKeyboard];
	UIScrollView *scroll = [[UIScrollView alloc] initWithFrame:bar.bounds];
	scroll.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
	scroll.showsHorizontalScrollIndicator = NO;
	scroll.alwaysBounceHorizontal = YES;
	[bar addSubview:scroll];

	// 参考 VMOI 的 26 键：esc/tab/⇧⌃⌥⌘/方向/home/end/pgup/pgdn/F1-F12。
	NSArray<NSArray *> *specs = @[
		@[ @"esc", @0x29, @NO ], @[ @"tab", @0x2B, @NO ],
		@[ @"⇧", @0xE1, @YES ], @[ @"⌃", @0xE0, @YES ],
		@[ @"⌥", @0xE2, @YES ], @[ @"⌘", @0xE3, @YES ],
		@[ @"←", @0x50, @NO ], @[ @"↓", @0x51, @NO ], @[ @"↑", @0x52, @NO ], @[ @"→", @0x4F, @NO ],
		@[ @"home", @0x4A, @NO ], @[ @"end", @0x4D, @NO ],
		@[ @"pg up", @0x4B, @NO ], @[ @"pg dn", @0x4E, @NO ],
		@[ @"F1", @0x3A, @NO ], @[ @"F2", @0x3B, @NO ], @[ @"F3", @0x3C, @NO ], @[ @"F4", @0x3D, @NO ],
		@[ @"F5", @0x3E, @NO ], @[ @"F6", @0x3F, @NO ], @[ @"F7", @0x40, @NO ], @[ @"F8", @0x41, @NO ],
		@[ @"F9", @0x42, @NO ], @[ @"F10", @0x43, @NO ], @[ @"F11", @0x44, @NO ], @[ @"F12", @0x45, @NO ],
	];
	CGFloat x = 8.0;
	for (NSArray *spec in specs) {
		NSString *title = spec[0];
		uint16_t usage = (uint16_t)[spec[1] integerValue];
		CGFloat width = title.length > 3 ? 62.0 : 48.0;
		UIButton *button = [UIButton buttonWithType:UIButtonTypeCustom];
		button.frame = CGRectMake(x, 6.0, width, 40.0);
		[button setTitle:title forState:UIControlStateNormal];
		button.titleLabel.font = [UIFont systemFontOfSize:17 weight:UIFontWeightSemibold];
		[button setTitleColor:UIColor.labelColor forState:UIControlStateNormal];
		button.backgroundColor = UIColor.secondarySystemBackgroundColor;
		button.layer.cornerRadius = 7.0;
		button.layer.borderWidth = 0.5;
		button.layer.borderColor = UIColor.separatorColor.CGColor;
		button.tag = usage;
		[button addTarget:self action:@selector(accessoryTapped:) forControlEvents:UIControlEventTouchUpInside];
		[scroll addSubview:button];
		x += width + 6.0;
	}
	// 自定义虚拟按钮（用户添加的任意按键）。
	for (NSDictionary<NSString *, id> *custom in [VFLCustomButtons buttons]) {
		NSString *title = [custom[@"title"] isKindOfClass:NSString.class] ? custom[@"title"] : @"?";
		NSNumber *usageNumber = [custom[@"usage"] isKindOfClass:NSNumber.class] ? custom[@"usage"] : nil;
		if (usageNumber == nil) continue;
		CGFloat width = title.length > 3 ? 62.0 : 48.0;
		UIButton *button = [UIButton buttonWithType:UIButtonTypeCustom];
		button.frame = CGRectMake(x, 6.0, width, 40.0);
		[button setTitle:title forState:UIControlStateNormal];
		button.titleLabel.font = [UIFont systemFontOfSize:17 weight:UIFontWeightSemibold];
		[button setTitleColor:UIColor.systemBlueColor forState:UIControlStateNormal];
		button.backgroundColor = UIColor.tertiarySystemBackgroundColor;
		button.layer.cornerRadius = 7.0;
		button.layer.borderWidth = 0.5;
		button.layer.borderColor = UIColor.separatorColor.CGColor;
		button.tag = (NSInteger)usageNumber.unsignedShortValue;
		[button addTarget:self action:@selector(accessoryTapped:) forControlEvents:UIControlEventTouchUpInside];
		[scroll addSubview:button];
		x += width + 6.0;
	}
	scroll.contentSize = CGSizeMake(x + 8.0, 52.0);
	self.accessoryBar = bar;
	return bar;
}

- (void)accessoryTapped:(UIButton *)sender {
	uint16_t usage = (uint16_t)sender.tag;
	NSLog(@"[VFL key] accessory tap 0x%x", usage);
	// 修饰键（⇧⌃⌥⌘）：按一下保持、再按一下释放（VMOI 同款）。
	if (usage >= 0xE0 && usage <= 0xE7) {
		BOOL held = [self.heldModifiers containsObject:@(usage)];
		if (held) {
			[self.heldModifiers removeObject:@(usage)];
			sender.backgroundColor = UIColor.secondarySystemBackgroundColor;
		} else {
			[self.heldModifiers addObject:@(usage)];
			sender.backgroundColor = UIColor.systemGray3Color;
		}
		if (self.hidHandler != nil) {
			self.hidHandler(usage, !held);
		}
		return;
	}
	[self sendUsage:usage];
}

- (void)keyTapped:(UIButton *)sender {
	// 点完按钮把第一响应者抢回来，否则外接键盘的按键会断。
	[self becomeFirstResponder];
	[self sendUsage:(uint16_t)sender.tag];
}

#pragma mark - 发送

- (void)sendData:(NSData *)data {
	if (data.length == 0) {
		return;
	}
	if (self.sendHandler != nil) {
		self.sendHandler(data);
	}
}

- (void)sendText:(NSString *)text {
	[self sendData:[text dataUsingEncoding:NSUTF8StringEncoding]];
	// 图形界面（SDDM/KDE）只吃 HID：软键盘字符也要转成 USB HID 键盘事件。
	if (self.hidHandler != nil) {
		for (NSUInteger i = 0; i < text.length; i++) {
			unichar c = [text characterAtIndex:i];
			uint16_t usage = 0;
			BOOL shift = NO;
			if (VFLUsageForCharacter(c, &usage, &shift)) {
				if (shift) self.hidHandler(0xE1, YES);  // 左 Shift
				self.hidHandler(usage, YES);
				self.hidHandler(usage, NO);
				if (shift) self.hidHandler(0xE1, NO);
			}
		}
	}
}

- (void)sendUsage:(uint16_t)usage {
	NSString *text = VFLTextForHIDUsage(usage, self.applicationCursorKeys);
	if (text.length > 0) {
		[self sendText:text];
	}
	// 图形安装器只吃 HID：底部按钮按下后立即抬起。
	if (self.hidHandler != nil) {
		self.hidHandler(usage, YES);
		self.hidHandler(usage, NO);
	}
}

#pragma mark - 长按重复

/// 每个 usage 独立计时：别的键按下/抬起不会取消这个键的连发。
- (void)startKeyRepeatForUsage:(uint16_t)usage {
	if (!VFLUsageRepeats(usage)) {
		return;
	}
	NSNumber *key = @(usage);
	if (self.keyRepeatDelayTimers[key] != nil || self.keyRepeatTimers[key] != nil) {
		return;
	}
	__weak typeof(self) weakSelf = self;
	NSTimer *timer = [NSTimer timerWithTimeInterval:0.45 repeats:NO block:^(NSTimer *fired) {
		[weakSelf beginRepeatingUsage:usage];
	}];
	[NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
	self.keyRepeatDelayTimers[key] = timer;
}

- (void)beginRepeatingUsage:(uint16_t)usage {
	NSNumber *key = @(usage);
	[self.keyRepeatDelayTimers removeObjectForKey:key];
	// 延迟期内已经抬起的键不再进入连发。
	if (![self.pressedUsages containsObject:key]) {
		return;
	}
	__weak typeof(self) weakSelf = self;
	NSTimer *timer = [NSTimer timerWithTimeInterval:0.09 repeats:YES block:^(NSTimer *fired) {
		typeof(self) strongSelf = weakSelf;
		if (strongSelf != nil && [strongSelf.pressedUsages containsObject:@(usage)]) {
			[strongSelf sendUsage:usage];
		}
	}];
	[NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
	self.keyRepeatTimers[key] = timer;
}

- (void)stopKeyRepeatForUsage:(uint16_t)usage {
	NSNumber *key = @(usage);
	[self.keyRepeatDelayTimers[key] invalidate];
	[self.keyRepeatDelayTimers removeObjectForKey:key];
	[self.keyRepeatTimers[key] invalidate];
	[self.keyRepeatTimers removeObjectForKey:key];
}

- (void)stopAllKeyRepeat {
	for (NSTimer *timer in self.keyRepeatDelayTimers.allValues) {
		[timer invalidate];
	}
	[self.keyRepeatDelayTimers removeAllObjects];
	for (NSTimer *timer in self.keyRepeatTimers.allValues) {
		[timer invalidate];
	}
	[self.keyRepeatTimers removeAllObjects];
}

#pragma mark - 硬件键盘

/// 拦截 Command+Tab：iPadOS SpringBoard 处理它会崩（SBCommandTabViewController
/// viewDidLoad SIGSEGV → SpringBoard 崩溃 → iPad 进安全模式）。VMOI 用越狱
/// tweak 拦，我们在 App 层用 keyCommands 先消费，转成 HID 发给 guest。
- (NSArray<UIKeyCommand *> *)keyCommands {
	static uint64_t kcCount = 0;
	if (__sync_add_and_fetch(&kcCount, 1) <= 3) NSLog(@"[VFL key] keyCommands queried");
	UIKeyCommand *cmdTab = [UIKeyCommand keyCommandWithInput:@"\t"
											  modifierFlags:UIKeyModifierCommand
													 action:@selector(handleCommandTab:)];
	// iOS 15+：系统快捷键（Command+Tab）默认优先于 App 的 keyCommands；
	// 必须设置 wantsPriorityOverSystemBehavior 才能让 App 先拿到。
	if (@available(iOS 15.0, *)) {
		cmdTab.wantsPriorityOverSystemBehavior = YES;
	}
	return @[ cmdTab ];
}

- (void)handleCommandTab:(UIKeyCommand *)command {
	(void)command;
	NSLog(@"[VFL key] Command+Tab intercepted");
	if (self.hidHandler != nil) {
		self.hidHandler(0xE3, YES);   // Command down
		self.hidHandler(0x2B, YES);   // Tab down
		self.hidHandler(0x2B, NO);
		self.hidHandler(0xE3, NO);
	}
}

- (void)pressesBegan:(NSSet<UIPress *> *)presses withEvent:(UIPressesEvent *)event {
	BOOL consumed = NO;
	for (UIPress *press in presses) {
		UIKey *key = press.key;
		if (key == nil) {
			continue;
		}
		uint16_t usage = (uint16_t)key.keyCode;
		static uint64_t pressCount = 0;
		if (__sync_add_and_fetch(&pressCount, 1) <= 10) {
			NSLog(@"[VFL key] press#%llu usage=0x%x chars=%lu hid=%d",
				  (unsigned long long)pressCount, usage,
				  (unsigned long)key.characters.length, self.hidHandler != nil);
		}
		// 特殊键（方向/Home/End 等）：走 sendUsage，它内部会发一次按下+抬起。
		// 之前这里先发一次按下、sendUsage 又发一次，guest 收到重复按下 → 混乱。
		if (VFLTextForHIDUsage(usage, self.applicationCursorKeys) != nil) {
			consumed = YES;
			if ([self.pressedUsages containsObject:@(usage)]) {
				continue;
			}
			[self.pressedUsages addObject:@(usage)];
			[self sendUsage:usage];
			[self startKeyRepeatForUsage:usage];
			continue;
		}
		// 其它键（字母/数字/修饰键）：HID 按下在这里发、抬起在 pressesEnded 发，
		// 保证 guest 看到正确的按下/抬起配对。
		if (self.hidHandler != nil && usage != 0) {
			self.hidHandler(usage, YES);
		}
		NSString *characters = key.characters;
		if (characters.length == 0) {
			// 纯修饰键也吞掉：交给 iPadOS 会触发系统快捷键（command-tab 等），
			// 可能导致 SpringBoard 异常/进安全模式（VMOI 用越狱 tweak 拦截同类问题）。
			// HID 事件已经在上面发给 guest 了，所以 guest 仍能收到修饰键。
			consumed = YES;
			continue;
		}
		consumed = YES;
		// Ctrl-C：iPad 外接键盘不一定把字符直接给成 0x03，按修饰键 + c 合成。
		if ((key.modifierFlags & UIKeyModifierControl) != 0
			&& [[characters lowercaseString] isEqualToString:@"c"]) {
			[self sendText:@"\x03"];
			continue;
		}
		if (characters.length == 1) {
			unichar character = [characters characterAtIndex:0];
			NSString *control = VFLTextForControlCharacter(character);
			if (control.length > 0) {
				[self sendText:control];
				continue;
			}
			if (character == 0x03) {
				[self sendText:@"\x03"];
				continue;
			}
		}
		NSMutableString *printable = [NSMutableString string];
		for (NSUInteger index = 0; index < characters.length; index++) {
			unichar character = [characters characterAtIndex:index];
			if (character >= 0x20 && character != 0x7F) {
				[printable appendFormat:@"%C", character];
			}
		}
		[self sendText:printable];
	}
	if (!consumed) {
		[super pressesBegan:presses withEvent:event];
	}
}

- (void)pressesEnded:(NSSet<UIPress *> *)presses withEvent:(UIPressesEvent *)event {
	BOOL consumed = NO;
	for (UIPress *press in presses) {
		UIKey *key = press.key;
		if (key == nil) {
			continue;
		}
		uint16_t usage = (uint16_t)key.keyCode;
		if (self.hidHandler != nil && usage != 0) {
			self.hidHandler(usage, NO);
		}
		// 与 pressesBegan 一致：所有按键都吞，不交给 iPadOS（避免系统快捷键）。
		consumed = YES;
		if ([self.pressedUsages containsObject:@(usage)]) {
			[self.pressedUsages removeObject:@(usage)];
			[self stopKeyRepeatForUsage:usage];
		}
	}
	if (!consumed) {
		[super pressesEnded:presses withEvent:event];
	}
}

- (void)pressesCancelled:(NSSet<UIPress *> *)presses withEvent:(UIPressesEvent *)event {
	[self pressesEnded:presses withEvent:event];
}

@end
