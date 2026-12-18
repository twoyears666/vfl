// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLCustomButtons.h"

static NSString * const kVFLUserButtonsKey = @"VFLUserButtons";

@implementation VFLCustomButtons

+ (NSArray<NSDictionary<NSString *, id> *> *)buttons {
	NSArray *raw = [NSUserDefaults.standardUserDefaults arrayForKey:kVFLUserButtonsKey];
	return [raw isKindOfClass:NSArray.class] ? raw : @[];
}

+ (void)setButtons:(NSArray<NSDictionary<NSString *, id> *> *)buttons {
	[NSUserDefaults.standardUserDefaults setObject:buttons forKey:kVFLUserButtonsKey];
}

+ (NSArray<NSDictionary<NSString *, id> *> *)presets {
	return @[
		@{ @"title": @"Esc", @"usage": @0x29 }, @{ @"title": @"Tab", @"usage": @0x2B },
		@{ @"title": @"Enter", @"usage": @0x28 }, @{ @"title": @"Backspace", @"usage": @0x2A },
		@{ @"title": @"Delete", @"usage": @0x4C }, @{ @"title": @"Space", @"usage": @0x2C },
		@{ @"title": @"←", @"usage": @0x50 }, @{ @"title": @"→", @"usage": @0x4F },
		@{ @"title": @"↑", @"usage": @0x52 }, @{ @"title": @"↓", @"usage": @0x51 },
		@{ @"title": @"Home", @"usage": @0x4A }, @{ @"title": @"End", @"usage": @0x4D },
		@{ @"title": @"PgUp", @"usage": @0x4B }, @{ @"title": @"PgDn", @"usage": @0x4E },
		@{ @"title": @"F1", @"usage": @0x3A }, @{ @"title": @"F2", @"usage": @0x3B },
		@{ @"title": @"F3", @"usage": @0x3C }, @{ @"title": @"F4", @"usage": @0x3D },
		@{ @"title": @"F5", @"usage": @0x3E }, @{ @"title": @"F6", @"usage": @0x3F },
		@{ @"title": @"F7", @"usage": @0x40 }, @{ @"title": @"F8", @"usage": @0x41 },
		@{ @"title": @"F9", @"usage": @0x42 }, @{ @"title": @"F10", @"usage": @0x43 },
		@{ @"title": @"F11", @"usage": @0x44 }, @{ @"title": @"F12", @"usage": @0x45 },
		@{ @"title": @"⇧", @"usage": @0xE1 }, @{ @"title": @"⌃", @"usage": @0xE0 },
		@{ @"title": @"⌥", @"usage": @0xE2 }, @{ @"title": @"⌘", @"usage": @0xE3 },
	];
}

@end
