// SPDX-License-Identifier: Apache-2.0
// 直接 mmap host 渲染器发布的双缓冲共享帧（frame.shm），零拷贝显示。
#import "VFLFrameImageView.h"
#import "VFLDisplaySurface.h"

#include <fcntl.h>
#include <stdatomic.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

@interface VFLFrameImageView () {
    UIImageView *_imageView;
    int _fd;
    dev_t _dev;
    ino_t _ino;
    uint8_t *_map;
    size_t _mapSize;
    uint32_t _lastSeq;
    uint32_t _w, _h;
    dispatch_source_t _timer;
    BOOL _hasReceivedFrame;
    NSTimeInterval _fpsWindowStart;
    NSUInteger _fpsCount;
    NSUInteger _fps;
}
@end

@implementation VFLFrameImageView

- (instancetype)initWithFrame:(CGRect)frame {
    self = [super initWithFrame:frame];
    if (self) {
        _fd = -1;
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

- (void)dealloc {
    [self unmapFrame];
}

- (void)unmapFrame {
    if (_map != NULL) { munmap(_map, _mapSize); _map = NULL; }
    if (_fd >= 0) { close(_fd); _fd = -1; }
    _mapSize = 0;
    _w = _h = 0;
    _lastSeq = 0;
    _dev = 0; _ino = 0;
}

- (BOOL)ensureMapping {
    struct stat st;
    if (stat(VFL_DISPLAY_SHM, &st) != 0 || st.st_size < (off_t)sizeof(struct VFLDisplayHeader)) {
        return NO;
    }
    const struct VFLDisplayHeader *hdr = (const struct VFLDisplayHeader *)_map;
    if (_map != NULL) {
        uint32_t mw = __atomic_load_n(&hdr->w, __ATOMIC_ACQUIRE);
        uint32_t mh = __atomic_load_n(&hdr->h, __ATOMIC_ACQUIRE);
        /* 发布端重启 VM 时会 unlink 重建文件：inode 变了必须重映射，
         * 否则一直读旧 inode 的陈旧画面（表现为白屏/卡住不更新）。 */
        if (st.st_dev == _dev && st.st_ino == _ino &&
            hdr->magic == VFL_DISPLAY_MAGIC && (size_t)st.st_size == _mapSize &&
            mw == _w && mh == _h) return YES;
        [self unmapFrame];
    }
    int fd = open(VFL_DISPLAY_SHM, O_RDONLY, 0);
    if (fd < 0) return NO;
    size_t want = (size_t)st.st_size;
    void *p = mmap(NULL, want, PROT_READ, MAP_SHARED, fd, 0);
    if (p == MAP_FAILED) { close(fd); return NO; }
    _fd = fd; _map = (uint8_t *)p; _mapSize = want;
    _dev = st.st_dev; _ino = st.st_ino;
    const struct VFLDisplayHeader *h = (const struct VFLDisplayHeader *)p;
    if (h->magic != VFL_DISPLAY_MAGIC || h->w == 0 || h->h == 0 ||
        want < sizeof(struct VFLDisplayHeader) + (size_t)h->w * h->h * 4 * VFL_DISPLAY_SLOTS) {
        [self unmapFrame];
        return NO;
    }
    _w = h->w; _h = h->h;
    return YES;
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
                                    dispatch_get_global_queue(QOS_CLASS_USER_INTERACTIVE, 0));
    dispatch_source_set_timer(_timer, DISPATCH_TIME_NOW,
                              (uint64_t)(0.016 * NSEC_PER_SEC),
                              (uint64_t)(0.005 * NSEC_PER_SEC));
    dispatch_source_set_event_handler(_timer, ^{
        [weakSelf pollFrame];
    });
    dispatch_resume(_timer);
}

- (void)pollFrame {
    if (![self ensureMapping]) return;
    const struct VFLDisplayHeader *hdr = (const struct VFLDisplayHeader *)_map;
    uint32_t seq = __atomic_load_n(&hdr->seq, __ATOMIC_ACQUIRE);
    // 新实例第一帧即使 seq 为 0 也显示（静态画面重新进入不空白）
    if (_hasReceivedFrame && seq == _lastSeq) return;
    uint32_t slot = __atomic_load_n(&hdr->slot, __ATOMIC_ACQUIRE);
    if (slot >= VFL_DISPLAY_SLOTS) return;
    _lastSeq = seq;
    size_t bytes = (size_t)_w * _h * 4;
    const uint8_t *pixels = _map + sizeof(struct VFLDisplayHeader) + (size_t)slot * bytes;

    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    // 零拷贝：CGDataProvider 直接引用 mmap 内存；UIImage 持有 provider，
    // 由于下帧会写另一缓冲，当前 UIImage 引用的缓冲在下下次更新前保持有效。
    CGDataProviderRef provider = CGDataProviderCreateWithData(NULL, pixels, bytes, NULL);
    CGImageRef cg = provider && space
        ? CGImageCreate((int)_w, (int)_h, 8, 32, (int)_w * 4, space,
            (CGBitmapInfo)(kCGBitmapByteOrder32Little | kCGImageAlphaPremultipliedFirst),
            provider, NULL, false, kCGRenderingIntentDefault) : NULL;
    if (cg) {
        UIImage *img = [UIImage imageWithCGImage:cg];
        BOOL first = !_hasReceivedFrame;
        _hasReceivedFrame = YES;
        NSTimeInterval now = NSDate.timeIntervalSinceReferenceDate;
        if (_fpsWindowStart == 0) _fpsWindowStart = now;
        _fpsCount += 1;
        if (now - _fpsWindowStart >= 1.0) {
            _fps = (NSUInteger)(_fpsCount / (now - _fpsWindowStart) + 0.5);
            _fpsCount = 0;
            _fpsWindowStart = now;
        }
        if (first) {
            NSLog(@"[VFL frame] 首帧到达 %ux%u seq=%u", _w, _h, seq);
        }
        dispatch_async(dispatch_get_main_queue(), ^{
            self->_imageView.image = img;
            if (first && self.onFirstFrame != nil) self.onFirstFrame();
        });
        CGImageRelease(cg);
    }
    if (provider) CGDataProviderRelease(provider);
    if (space) CGColorSpaceRelease(space);
}

- (NSUInteger)fps { return _fps; }
- (UIImage *)snapshotImage { return _imageView.image; }

@end
