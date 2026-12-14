// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLServerConnection.h"
#import "VFLServer.h"

#import "VFLError.h"
#import "VFLProtocol.h"

#import <errno.h>
#import <stdatomic.h>
#import <unistd.h>

/// VFLServer 的私有回调在 VFLServer.m 的类扩展里声明；这里用协议把契约补上，
/// 让连接实现只依赖 VFLServerConnection.h，不产生头文件循环。
@interface VFLServer (VFLServerConnectionCallbacks) <VFLServerConnectionHost>
@end

#pragma mark - 连接

@implementation VFLServerConnection

- (void)dealloc {
	[_attachedSession removeObserver:self];
}

- (void)readAvailableData {
	uint8_t buffer[4096];
	ssize_t count = read(self.fd, buffer, sizeof(buffer));
	if (count <= 0) {
		if (self.readSource != nil) {
			dispatch_source_cancel(self.readSource);
		}
		return;
	}
	[self.pending appendBytes:buffer length:(NSUInteger)count];

	// 协议是「一行一个 JSON」，粘包在这里拆。
	while (YES) {
		const uint8_t *bytes = self.pending.bytes;
		NSUInteger length = self.pending.length;
		NSUInteger newline = NSNotFound;
		for (NSUInteger index = 0; index < length; index++) {
			if (bytes[index] == '\n') {
				newline = index;
				break;
			}
		}
		if (newline == NSNotFound) {
			break;
		}
		NSData *line = [self.pending subdataWithRange:NSMakeRange(0, newline)];
		[self.pending replaceBytesInRange:NSMakeRange(0, newline + 1) withBytes:NULL length:0];

		NSDictionary *request = line.length > 0
			? [NSJSONSerialization JSONObjectWithData:line options:0 error:NULL] : nil;
		if (![request isKindOfClass:NSDictionary.class]) {
			continue;
		}
		if ([request[@"event"] isEqualToString:VFLEventStdin] && self.attachedSession != nil) {
			NSString *encoded = request[VFLKeyData];
			NSData *payload = encoded != nil ? [[NSData alloc] initWithBase64EncodedString:encoded options:0] : nil;
			[self.attachedSession sendConsoleInput:payload ?: [NSData data]];
			continue;
		}
		[self.server handleRequest:request connection:self];
	}
}

- (void)sendJSON:(NSDictionary *)object {
	NSError *serializationError = nil;
	NSData *body = [NSJSONSerialization dataWithJSONObject:object options:0 error:&serializationError];
	if (body == nil) {
		// 序列化失败也不能静默：尽力回一个最小的错误帧，让客户端知道服务端出问题了。
		NSLog(@"[VFL] 响应 JSON 序列化失败：%@",
			  serializationError.localizedDescription ?: @"未知错误");
		[self sendErrorFrame:@"服务端响应序列化失败"];
		return;
	}
	NSMutableData *line = [body mutableCopy];
	[line appendBytes:"\n" length:1];
	if (![self enqueueData:line]) {
		[self sendErrorFrame:@"服务端写入响应失败"];
	}
}

/// 发送一个最小的错误帧（不再走 sendJSON，避免序列化失败时递归）。
- (void)sendErrorFrame:(NSString *)message {
	NSData *body = [NSJSONSerialization dataWithJSONObject:@{ VFLKeyOk: @NO, VFLKeyError: message }
												   options:0 error:NULL];
	if (body == nil) {
		return;
	}
	NSMutableData *line = [body mutableCopy];
	[line appendBytes:"\n" length:1];
	[self enqueueData:line];
}

- (void)sendConsoleData:(NSData *)data {
	if (data.length == 0) {
		return;
	}
	NSDictionary *event = @{ @"event": VFLEventConsole,
							 VFLKeyData: [data base64EncodedStringWithOptions:0] };
	[self sendJSON:event];
}

/// 把数据排进写队列；返回 NO 表示连接已不可用，调用方可以尽力回错误帧。
- (BOOL)enqueueData:(NSData *)data {
	int fd = self.fd;
	dispatch_queue_t queue = self.writeQueue;
	if (fd < 0 || queue == nil || atomic_load(&_writeClosed)) {
		return NO;
	}
	dispatch_async(queue, ^{
		// close 会先原子置位再关 fd；这里复查后放弃写入，避免 fd 复用后误写。
		if (atomic_load(&_writeClosed)) {
			return;
		}
		const uint8_t *bytes = data.bytes;
		NSUInteger remaining = data.length;
		while (remaining > 0) {
			ssize_t written = write(fd, bytes, remaining);
			if (written <= 0) {
				NSLog(@"[VFL] 写客户端响应失败，errno=%d；丢弃该连接剩余响应", errno);
				// 不能在这里再入队错误帧：writeQueue 是串行队列，坏 fd 会让错误帧
				// 再次写失败、再次入队，形成无限循环。连接断开由读事件负责清理。
				return;
			}
			bytes += written;
			remaining -= (NSUInteger)written;
		}
	});
	return YES;
}

- (void)close {
	if (self.readSource != nil) {
		dispatch_source_cancel(self.readSource);
		self.readSource = nil;
	}
	[self.attachedSession removeObserver:self];
	self.attachedSession = nil;
	// 先阻塞式排空写队列并置 closed，再关 fd：在途任务要么写完，要么看到 closed 放弃；
	// 不在 writeQueue 上同步关 fd，避免 cancel handler 持读队列等写队列时潜在死锁。
	dispatch_sync(self.writeQueue, ^{
		atomic_store(&_writeClosed, true);
	});
	if (self.fd >= 0) {
		close(self.fd);
		self.fd = -1;
	}
	// 最后再从服务端摘掉自己：这一步可能把最后一个强引用释放掉。
	[self.server removeConnection:self];
}

#pragma mark - VFLSessionObserver

- (void)session:(VFLMachineSession *)session didChangeState:(VFLMachineState)state message:(NSString *)message {
	[self sendJSON:@{ @"event": VFLEventState,
					  VFLKeyState: VFLMachineStateText(state),
					  VFLKeyMessage: message ?: @"" }];
}

- (void)session:(VFLMachineSession *)session didOutputConsoleData:(NSData *)data {
	[self sendConsoleData:data];
}

@end
