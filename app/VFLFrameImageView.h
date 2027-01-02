// SPDX-License-Identifier: Apache-2.0
// 从 /var/mobile/Media/VFL/run/frame.rgba 读取 guest 经 vsock 送回的桌面帧。
// 用于 virtio-gpu KMS 扫描输出不可用时显示桌面（Xorg 仍由 zink GPU 渲染）。
#import <UIKit/UIKit.h>

@interface VFLFrameImageView : UIView
@property (nonatomic, assign) BOOL running;
/// 是否已经收到过至少一帧。
@property (nonatomic, readonly) BOOL hasReceivedFrame;
/// 第一次收到帧时回调（主线程）。
@property (nonatomic, copy, nullable) void (^onFirstFrame)(void);
- (nullable UIImage *)snapshotImage;
@property (nonatomic, readonly) NSUInteger fps;
@end
