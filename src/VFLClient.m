// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLClient.h"

#import "VFLError.h"
#import "VFLProtocol.h"

#import <errno.h>
#import <string.h>
#import <sys/socket.h>
#import <sys/time.h>
#import <sys/un.h>
#import <unistd.h>

#import "VFLVMDefinition.h"

/// VFLErrorDomain 的实现放在这里（VFL_SHARED_FILES 同时进入 App 与 CLI），
/// 头文件只做 FOUNDATION_EXPORT 声明，避免新增 .m 而改动 Makefile。
NSString *const VFLErrorDomain = @"vfl";

/// 同步读的超时：服务端卡住时不要让调用方永久挂在 read 上。
static NSTimeInterval const kVFLReadTimeoutSeconds = 10.0;
/// 同步写的超时：服务端/管道暂时不收时按键线程不能永久挂在 write 上。
static NSTimeInterval const kVFLWriteTimeoutSeconds = 5.0;

@interface VFLClient ()
@property (nonatomic, assign) int fd;
@property (nonatomic, strong) NSMutableData *pending;
@property (nonatomic, strong) NSRecursiveLock *writeLock;
@property (nonatomic, assign) BOOL streaming;
/// 进入控制台时的 VM 名：detach 需要把它带回服务端（服务端除 list 外都要求 vm）。
@property (nonatomic, copy, nullable) NSString *controlVM;
@property (nonatomic, copy, readwrite) NSString *lastState;
@end

@implementation VFLClient

- (instancetype)init {
	self = [super init];
	if (self) {
		_fd = -1;
		_pending = [NSMutableData data];
		_writeLock = [[NSRecursiveLock alloc] init];
	}
	return self;
}

- (void)dealloc {
	[self close];
}

+ (instancetype)connectWithError:(NSError **)error {
	NSString *path = VFLSocketPath();
	int fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (fd < 0) {
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeConnectFailed, @"无法创建 socket");
		}
		return nil;
	}
	struct sockaddr_un address = { 0 };
	address.sun_family = AF_UNIX;
	strlcpy(address.sun_path, path.UTF8String, sizeof(address.sun_path));
	if (connect(fd, (struct sockaddr *)&address, sizeof(address)) != 0) {
		close(fd);
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeConnectFailedAlt, @"连不上 vfl 守护进程");
		}
		return nil;
	}
	// 阻塞读加超时：否则服务端不回包时同步命令会永久挂住。
	struct timeval receiveTimeout = { .tv_sec = (time_t)kVFLReadTimeoutSeconds, .tv_usec = 0 };
	if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &receiveTimeout, sizeof(receiveTimeout)) != 0) {
		close(fd);
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeSocketOptionFailed, @"无法设置接收超时");
		}
		return nil;
	}
	// 同步写同样加超时：control 模式下 sendConsoleInput 走这里的 writeData，
	// 服务端端口短暂背压时最多卡 5 秒，不能把 UI 渲染线程永久挂住。
	struct timeval sendTimeout = { .tv_sec = (time_t)kVFLWriteTimeoutSeconds, .tv_usec = 0 };
	if (setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &sendTimeout, sizeof(sendTimeout)) != 0) {
		close(fd);
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeWriteFailed, @"无法设置发送超时");
		}
		return nil;
	}
	VFLClient *client = [[VFLClient alloc] init];
	client.fd = fd;
	return client;
}

#pragma mark - 收发

- (BOOL)writeData:(NSData *)data {
	[_writeLock lock];
	BOOL ok = YES;
	const uint8_t *bytes = data.bytes;
	NSUInteger remaining = data.length;
	while (remaining > 0) {
		ssize_t written = write(self.fd, bytes, remaining);
		if (written <= 0) {
			ok = NO;
			break;
		}
		bytes += written;
		remaining -= (NSUInteger)written;
	}
	[_writeLock unlock];
	return ok;
}

/// 读一行 JSON。最长等 kVFLReadTimeoutSeconds，超时返回明确的 vfl/36 错误。
- (nullable NSDictionary *)readLineWithError:(NSError **)error {
	while (YES) {
		const uint8_t *bytes = self.pending.bytes;
		NSUInteger length = self.pending.length;
		for (NSUInteger index = 0; index < length; index++) {
			if (bytes[index] != '\n') {
				continue;
			}
			NSData *line = [self.pending subdataWithRange:NSMakeRange(0, index)];
			[self.pending replaceBytesInRange:NSMakeRange(0, index + 1) withBytes:NULL length:0];
			NSDictionary *object = line.length > 0
				? [NSJSONSerialization JSONObjectWithData:line options:0 error:NULL] : nil;
			return [object isKindOfClass:NSDictionary.class] ? object : @{};
		}
		uint8_t buffer[4096];
		ssize_t count = read(self.fd, buffer, sizeof(buffer));
		int readErrno = errno;
		if (count < 0 && readErrno == EINTR) {
			continue;
		}
		if (count <= 0) {
			BOOL timedOut = count < 0 && (readErrno == EAGAIN || readErrno == EWOULDBLOCK);
			if (error != NULL) {
				*error = VFLError(timedOut ? VFLErrorCodeReadTimeout : VFLErrorCodeConnectionClosed,
								  @"%@", timedOut ? @"读取回应超时" : @"连接被关闭");
			}
			return nil;
		}
		[self.pending appendBytes:buffer length:(NSUInteger)count];
	}
}

- (BOOL)sendJSON:(NSDictionary *)object {
	NSData *body = [NSJSONSerialization dataWithJSONObject:object options:0 error:NULL];
	if (body == nil) {
		return NO;
	}
	NSMutableData *line = [body mutableCopy];
	[line appendBytes:"\n" length:1];
	return [self writeData:line];
}

- (NSDictionary *)sendRequest:(NSDictionary *)request error:(NSError **)error {
	if (![self sendJSON:request]) {
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeSendFailed, @"发送命令失败");
		}
		return nil;
	}
	return [self readLineWithError:error];
}

- (NSDictionary *)sendRequestWithCommand:(NSString *)command
									  vm:(NSString *)vm
								   error:(NSError **)error {
	NSMutableDictionary *request = [@{ VFLKeyCmd: command } mutableCopy];
	if (vm.length > 0) {
		request[VFLKeyVM] = vm;
	}
	return [self sendRequest:request error:error];
}

#pragma mark - 控制台

- (BOOL)enterControlModeWithVM:(NSString *)name error:(NSError **)error {
	NSDictionary *response = [self sendRequestWithCommand:VFLCommandControl vm:name error:error];
	if (response == nil) {
		return NO;
	}
	if (![response[VFLKeyOk] boolValue]) {
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeControlFailed, @"%@",
							  response[VFLKeyError] ?: @"无法进入控制台");
		}
		return NO;
	}
	self.streaming = YES;
	self.controlVM = [name copy];
	self.lastState = response[VFLKeyState] ?: @"";
	// 后台线程持续读事件（console/state），调用方继续处理自己的输入。
	NSThread *thread = [[NSThread alloc] initWithBlock:^{
		[self runEventLoop];
	}];
	thread.name = @"vfl.console";
	[thread start];
	return YES;
}

- (void)runEventLoop {
	while (self.streaming) {
		NSError *error = nil;
		NSDictionary *event = [self readLineWithError:&error];
		if (event == nil) {
			// 控制台空闲时读超时不是断线，继续等事件；只有真正的连接错误才退出。
			if ([error.domain isEqualToString:VFLErrorDomain] && error.code == VFLErrorCodeReadTimeout) {
				continue;
			}
			break;
		}
		void (^handler)(NSDictionary *) = self.eventHandler;
		if (handler != nil) {
			handler(event);
		}
	}
}

- (void)sendConsoleInput:(NSData *)data {
	if (data.length == 0) {
		return;
	}
	[self sendJSON:@{ @"event": VFLEventStdin, VFLKeyData: [data base64EncodedStringWithOptions:0] }];
}

- (void)sendHIDEvent:(NSData *)payload vm:(NSString *)vm {
	if (payload.length == 0 || vm.length == 0) return;
	[self sendJSON:@{ VFLKeyCmd: VFLCommandHID, VFLKeyVM: vm,
					  VFLKeyData: [payload base64EncodedStringWithOptions:0] }];
}

- (void)detach {
	if (self.streaming) {
		self.streaming = NO;
		// 服务端除 list 外都要求 vm，detach 也得把进入控制台时的 VM 名带上。
		NSMutableDictionary *request = [@{ VFLKeyCmd: VFLCommandDetach } mutableCopy];
		if (self.controlVM.length > 0) {
			request[VFLKeyVM] = self.controlVM;
		}
		[self sendJSON:request];
		self.controlVM = nil;
	}
}

- (void)close {
	self.streaming = NO;
	[_writeLock lock];
	if (self.fd >= 0) {
		close(self.fd);
		self.fd = -1;
	}
	[_writeLock unlock];
}

@end
