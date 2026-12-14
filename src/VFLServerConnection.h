// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>
#import <stdatomic.h>

#import "VFLMachineSession.h"

NS_ASSUME_NONNULL_BEGIN

@class VFLServer;

/// 一条客户端连接。所有读都发生在 socket 队列上，写走自己的串行队列。
@interface VFLServerConnection : NSObject <VFLSessionObserver>
@property (nonatomic, assign) int fd;
/// close 先原子置位，写队列里的任务据此放弃写入，避免 fd 被复用后误写到别的连接。
@property (nonatomic, assign) atomic_bool writeClosed;
@property (nonatomic, strong) NSMutableData *pending;
@property (nonatomic, strong) dispatch_queue_t writeQueue;
@property (nonatomic, strong, nullable) dispatch_source_t readSource;
@property (nonatomic, strong, nullable) VFLMachineSession *attachedSession;
@property (nonatomic, weak, nullable) VFLServer *server;
- (void)sendJSON:(NSDictionary *)object;
- (void)sendConsoleData:(NSData *)data;
- (void)readAvailableData;
- (void)close;
@end

/// 连接回调服务端所需的最小契约。VFLServer 在自己的实现里满足它，
/// 这样连接实现不需要看见 VFLServer 的私有类扩展，也避免头文件互相 import。
@protocol VFLServerConnectionHost <NSObject>
- (void)handleRequest:(NSDictionary *)request connection:(VFLServerConnection *)connection;
- (void)removeConnection:(VFLServerConnection *)connection;
@end

NS_ASSUME_NONNULL_END
