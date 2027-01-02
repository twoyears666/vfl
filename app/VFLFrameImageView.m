// SPDX-License-Identifier: Apache-2.0
#import "VFLFrameImageView.h"

static NSString * const VFLFramePath = @"/var/mobile/Media/VFL/run/frame.rgba";

@implementation VFLFrameImageView {
	UIImageView *_imageView;
	uint32_t _lastSeq;
	dispatch_source_t _timer;
	BOOL _hasReceivedFrame;
	NSTimeInterval _fpsWindowStart;
	NSUInteger _fpsCount;
	NSUInteger _fps;
}

- (instancetype)initWithFrame:(CGRect)frame {
	self = [super initWithFrame:frame];
	if (self) {
		_imageView = [[UIImageView alloc] initWithFrame:CGRectZero];
		_imageView.translatesAutoresizingMaskIntoConstraints = NO;
		_imageView.contentMode = UIViewContentModeScaleAspectFit;
		[self addSubview:_imageView];
		[NSLayoutConstraint activateConstraints:@[
			[_imageView.topAnchor constraintEqualToAnchor:self.topAnchor],
			[_imageView.leadingAnchor constraintEqualToAnchor:self.leadingAnchor],
			[_imageView.trailingAnchor constraintEqualToAnchor:self.trailingAnchor],
			[_imageView.bottomAnchor constraintEqualToAnchor:self.bottomAnchor],
		]];
		self.backgroundColor = UIColor.blackColor;
	}
	return self;
}

- (void)setRunning:(BOOL)running {
	if (_running == running) return;
	_running = running;
	if (!running) {
		if (_timer) { dispatch_source_cancel(_timer); _timer = nil; }
		return;
	}
	__weak typeof(self) weakSelf = self;
	_timer = dispatch_source_create(DISPATCH_SOURCE_TYPE_TIMER, 0, 0,
									dispatch_get_global_queue(QOS_CLASS_UTILITY, 0));
	dispatch_source_set_timer(_timer, DISPATCH_TIME_NOW, (uint64_t)(0.1 * NSEC_PER_SEC),
							  (uint64_t)(0.05 * NSEC_PER_SEC));
	dispatch_source_set_event_handler(_timer, ^{
		[weakSelf pollFrame];
	});
	dispatch_resume(_timer);
}

- (void)pollFrame {
	NSData *data = [NSData dataWithContentsOfFile:VFLFramePath options:NSDataReadingMappedIfSafe error:NULL];
	if (data.length < 12) return;
	const uint8_t *p = (const uint8_t *)data.bytes;
	uint32_t w = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
	uint32_t h = p[4] | (p[5] << 8) | (p[6] << 16) | (p[7] << 24);
	uint32_t seq = p[8] | (p[9] << 8) | (p[10] << 16) | (p[11] << 24);
	// 新实例第一帧即使 seq 没变（画面静止）也要显示当前帧，避免重新进入黑屏/空白
	if (w == 0 || h == 0 || w > 4096 || h > 4096 || (_hasReceivedFrame && seq == _lastSeq)) return;
	if (data.length < 12 + (size_t)w * h * 4) return;
	_lastSeq = seq;

	CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
	CGDataProviderRef provider = CGDataProviderCreateWithCFData((__bridge CFDataRef)[data subdataWithRange:NSMakeRange(12, (NSUInteger)(w * h * 4))]);
	CGImageRef cg = provider && space ? CGImageCreate(w, h, 8, 32, (size_t)w * 4, space,
		(CGBitmapInfo)(kCGBitmapByteOrder32Little | kCGImageAlphaPremultipliedFirst),
		provider, NULL, false, kCGRenderingIntentDefault) : NULL;
	UIImage *img = cg ? [UIImage imageWithCGImage:cg] : nil;
	if (cg) CGImageRelease(cg);
	if (provider) CGDataProviderRelease(provider);
	if (space) CGColorSpaceRelease(space);
	if (img) {
		BOOL first = !_hasReceivedFrame;
		_hasReceivedFrame = YES;
		NSTimeInterval now = NSDate.timeIntervalSinceReferenceDate;
		if (_fpsWindowStart == 0) _fpsWindowStart = now;
		_fpsCount += 1;
		if (now - _fpsWindowStart >= 1.0) {
			self->_fps = (NSUInteger)(_fpsCount / (now - _fpsWindowStart) + 0.5);
			_fpsCount = 0;
			_fpsWindowStart = now;
		}
		dispatch_async(dispatch_get_main_queue(), ^{
			self->_imageView.image = img;
			if (first && self.onFirstFrame != nil) self.onFirstFrame();
		});
	}
}

- (NSUInteger)fps {
	return _fps;
}

- (UIImage *)snapshotImage {
	return _imageView.image;
}

- (void)dealloc {
	if (_timer) { dispatch_source_cancel(_timer); _timer = nil; }
}

@end
