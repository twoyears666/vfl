// SPDX-License-Identifier: Apache-2.0
// host 渲染器直显：读 /var/mobile/Media/VFL/run/display.json 里的 IOSurface ID，
// IOSurfaceLookup 后用 Metal 直接显示（零拷贝，不经过 guest，不依赖 X11/Wayland）。
#import <UIKit/UIKit.h>

@interface VFLSurfaceView : UIView
/// 是否已经收到过至少一帧 host 渲染结果。
@property (nonatomic, readonly) BOOL hasReceivedFrame;
/// 第一次收到 host 渲染帧时回调（主线程）。
@property (nonatomic, copy, nullable) void (^onFirstFrame)(void);
@property (nonatomic, assign, getter=isRunning) BOOL running;
@end
