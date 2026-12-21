// SPDX-License-Identifier: Apache-2.0
// VFL vsock 桥接：guest vsock ↔ host unix socket（渲染服务）。
#import <Foundation/Foundation.h>

@interface VFLVsockBridge : NSObject
// 在 VM 启动后调用，设置 VZVirtioSocketListener 监听 GPU 端口。
// unixSocketPath 是 VMM 渲染服务的 AF_UNIX socket 路径。
- (instancetype)initWithSocketDevice:(id)socketDevice
                       unixSocketPath:(NSString *)unixSocketPath;
- (void)start;
- (void)stop;
@end
