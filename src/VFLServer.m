// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLServer.h"

#import "VFLError.h"
#import "VFLProtocol.h"

#import <errno.h>
#import <fcntl.h>
#import <stdatomic.h>
#import <string.h>
#import <sys/socket.h>
#import <sys/stat.h>
#import <sys/un.h>
#import <unistd.h>

#import "VFLVMDefinition.h"

/// 一条客户端连接。所有读都发生在 socket 队列上，写走自己的串行队列。
@interface VFLServerConnection : NSObject <VFLSessionObserver>
@property (nonatomic, assign) int fd;
/// close 先原子置位，写队列里的任务据此放弃写入，避免 fd 被复用后误写到别的连接。
@property (nonatomic, assign) atomic_bool writeClosed;
@property (nonatomic, strong) NSMutableData *pending;
@property (nonatomic, strong) dispatch_queue_t writeQueue;
@property (nonatomic, strong) dispatch_source_t readSource;
@property (nonatomic, strong, nullable) VFLMachineSession *attachedSession;
@property (nonatomic, weak, nullable) VFLServer *server;
- (void)sendJSON:(NSDictionary *)object;
- (void)sendConsoleData:(NSData *)data;
- (void)readAvailableData;
- (void)close;
@end

@interface VFLServer () <VFLSessionObserver>
@property (nonatomic, strong) NSMutableDictionary<NSString *, VFLMachineSession *> *sessionsByName;
/// 客户端连接要由服务端持有，否则 accept 返回后连接对象立刻被释放。
@property (nonatomic, strong) NSMutableArray<VFLServerConnection *> *connections;
@property (nonatomic, strong) NSRecursiveLock *lock;
@property (nonatomic, assign) int listenFD;
@property (nonatomic, strong, nullable) dispatch_source_t listenSource;
/// 已发起启动、但还没真正进入 running 的虚拟机；只有真正跑起来才落盘 firstBoot。
@property (nonatomic, strong) NSMutableSet<NSString *> *firstBootPendingNames;
- (void)handleRequest:(NSDictionary *)request connection:(VFLServerConnection *)connection;
- (void)acceptPendingConnections;
- (void)removeConnection:(VFLServerConnection *)connection;
- (void)trackFirstBootForSession:(VFLMachineSession *)session;
- (void)finishFirstBootForSession:(VFLMachineSession *)session;
- (void)cancelFirstBootForSession:(VFLMachineSession *)session;
- (void)detachFirstBootObservers;
@end

@implementation VFLServer

- (instancetype)init {
	self = [super init];
	if (self) {
		_sessionsByName = [NSMutableDictionary dictionary];
		_connections = [NSMutableArray array];
		_lock = [[NSRecursiveLock alloc] init];
		_firstBootPendingNames = [NSMutableSet set];
		_listenFD = -1;
	}
	return self;
}

- (void)dealloc {
	[self detachFirstBootObservers];
}

- (void)removeConnection:(VFLServerConnection *)connection {
	if (connection == nil) {
		return;
	}
	[_lock lock];
	[self.connections removeObjectIdenticalTo:connection];
	[_lock unlock];
}

- (NSArray<VFLMachineSession *> *)sessions {
	[_lock lock];
	NSArray *all = self.sessionsByName.allValues;
	[_lock unlock];
	return [all sortedArrayUsingComparator:^NSComparisonResult(VFLMachineSession *a, VFLMachineSession *b) {
		return [a.definition.name localizedStandardCompare:b.definition.name];
	}];
}

- (VFLMachineSession *)sessionNamed:(NSString *)name {
	[_lock lock];
	VFLMachineSession *session = self.sessionsByName[name];
	[_lock unlock];
	return session;
}

- (VFLMachineSession *)ensureSessionForDefinitionName:(NSString *)name error:(NSError **)error {
	[_lock lock];
	VFLMachineSession *existing = self.sessionsByName[name];
	if (existing != nil) {
		[_lock unlock];
		return existing;
	}
	VFLVMDefinition *definition = [[[VFLVMStore alloc] init] definitionNamed:name];
	if (definition == nil) {
		[_lock unlock];
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeServerDefinitionNotFound,
							  @"没有名为 %@ 的虚拟机", name);
		}
		return nil;
	}
	existing = [[VFLMachineSession alloc] initWithDefinition:definition];
	self.sessionsByName[name] = existing;
	[_lock unlock];
	return existing;
}

- (void)discardStoppedSessionNamed:(NSString *)name {
	if (name.length == 0) {
		return;
	}
	[_lock lock];
	VFLMachineSession *session = self.sessionsByName[name];
	if (session != nil && !session.isActive) {
		[self.sessionsByName removeObjectForKey:name];
	}
	[_lock unlock];
}

#pragma mark - 首次启动落盘

/// 启动已发起：登记观察者，等真正进入 running 才改磁盘上的 firstBoot。
/// 重复 start 同一会话只会登记一次，VFLMachineSession 内部也会去重。
- (void)trackFirstBootForSession:(VFLMachineSession *)session {
	NSString *name = session.definition.name;
	if (name.length == 0) {
		return;
	}
	[_lock lock];
	[self.firstBootPendingNames addObject:name];
	[_lock unlock];
	[session addObserver:self];
	// 极小概率：VZ 的完成回调先于 addObserver 到达，补一次状态检查。
	VFLMachineState state = session.state;
	if (state == VFLMachineStateRunning) {
		[self finishFirstBootForSession:session];
	} else if (state == VFLMachineStateStopped || state == VFLMachineStateError) {
		[self cancelFirstBootForSession:session];
	}
}

/// 收到 running：只有仍在待落盘集合里的会话才写盘，写完立即摘观察者防止重复保存。
- (void)finishFirstBootForSession:(VFLMachineSession *)session {
	NSString *name = session.definition.name;
	[_lock lock];
	if (![self.firstBootPendingNames containsObject:name]) {
		[_lock unlock];
		return;
	}
	[self.firstBootPendingNames removeObject:name];
	[_lock unlock];
	[session removeObserver:self];

	VFLVMStore *store = [[VFLVMStore alloc] init];
	VFLVMDefinition *definition = [store definitionNamed:name];
	if (definition == nil || !definition.firstBoot) {
		return;
	}
	definition.firstBoot = NO;
	NSError *saveError = nil;
	if (![store saveDefinition:definition error:&saveError]) {
		NSLog(@"[VFL] %@ 首次启动标记落盘失败：%@", name,
			  saveError.localizedDescription ?: @"未知错误");
	}
}

/// 启动失败或客户机已停：这次不再等 running，清掉待落盘标记与观察者。
- (void)cancelFirstBootForSession:(VFLMachineSession *)session {
	NSString *name = session.definition.name;
	[_lock lock];
	BOOL wasTracked = [self.firstBootPendingNames containsObject:name];
	if (wasTracked) {
		[self.firstBootPendingNames removeObject:name];
	}
	[_lock unlock];
	if (wasTracked) {
		[session removeObserver:self];
	}
}

/// 服务端停止/释放时把观察者从所有会话上摘干净。
- (void)detachFirstBootObservers {
	[_lock lock];
	NSArray<VFLMachineSession *> *sessions = self.sessionsByName.allValues;
	[self.firstBootPendingNames removeAllObjects];
	[_lock unlock];
	for (VFLMachineSession *session in sessions) {
		[session removeObserver:self];
	}
}

#pragma mark - VFLSessionObserver（服务端只关心首次 running）

- (void)session:(VFLMachineSession *)session didChangeState:(VFLMachineState)state message:(NSString *)message {
	if (state == VFLMachineStateRunning) {
		[self finishFirstBootForSession:session];
	} else if (state == VFLMachineStateStopped || state == VFLMachineStateError) {
		[self cancelFirstBootForSession:session];
	}
}

- (void)session:(VFLMachineSession *)session didOutputConsoleData:(NSData *)data {
	// 控制台输出由各个客户端连接自己订阅，服务端不消费。
}

#pragma mark - 监听

- (BOOL)startWithError:(NSError **)error {
	NSString *directory = VFLRunDirectory();
	[NSFileManager.defaultManager createDirectoryAtPath:directory
						   withIntermediateDirectories:YES
											attributes:nil
												 error:NULL];

	NSString *path = VFLSocketPath();
	unlink(path.UTF8String);

	int fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (fd < 0) {
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeServerSocketCreateFailed, @"无法创建 socket");
		}
		return NO;
	}

	struct sockaddr_un address = { 0 };
	address.sun_family = AF_UNIX;
	strlcpy(address.sun_path, path.UTF8String, sizeof(address.sun_path));
	if (bind(fd, (struct sockaddr *)&address, sizeof(address)) != 0) {
		close(fd);
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeServerBindFailed, @"无法绑定 %@", path);
		}
		return NO;
	}
	// GUI 以 mobile 身份连、CLI 可能以 root 身份连，权限放开到所有用户。
	chmod(path.UTF8String, 0666);
	if (listen(fd, 8) != 0) {
		close(fd);
		if (error != NULL) {
			*error = VFLError(VFLErrorCodeServerListenFailed, @"listen 失败");
		}
		return NO;
	}
	// accept 不能阻塞，否则读事件触发后会把整个队列挂住。
	fcntl(fd, F_SETFL, O_NONBLOCK);
	_listenFD = fd;
	__weak typeof(self) weakSelf = self;
	dispatch_source_t source = dispatch_source_create(DISPATCH_SOURCE_TYPE_READ, (uintptr_t)fd, 0,
													 dispatch_get_global_queue(QOS_CLASS_UTILITY, 0));
	dispatch_source_set_event_handler(source, ^{
		[weakSelf acceptPendingConnections];
	});
	dispatch_resume(source);
	_listenSource = source;
	NSLog(@"[VFL] 服务端已监听 %@", path);
	return YES;
}

- (void)stop {
	[self detachFirstBootObservers];
	if (_listenSource != nil) {
		dispatch_source_cancel(_listenSource);
		_listenSource = nil;
	}
	if (_listenFD >= 0) {
		close(_listenFD);
		_listenFD = -1;
	}
	unlink(VFLSocketPath().UTF8String);
}

- (void)acceptPendingConnections {
	while (YES) {
		int client = accept(_listenFD, NULL, NULL);
		if (client < 0) {
			return;
		}
		VFLServerConnection *connection = [[VFLServerConnection alloc] init];
		connection.fd = client;
		connection.pending = [NSMutableData data];
		connection.writeQueue = dispatch_queue_create("com.vfl.connection.write", DISPATCH_QUEUE_SERIAL);
		connection.server = self;

		dispatch_source_t source = dispatch_source_create(DISPATCH_SOURCE_TYPE_READ, (uintptr_t)client, 0,
														  dispatch_get_global_queue(QOS_CLASS_UTILITY, 0));
		__weak VFLServerConnection *weakConnection = connection;
		dispatch_source_set_event_handler(source, ^{
			[weakConnection readAvailableData];
		});
		dispatch_source_set_cancel_handler(source, ^{
			[weakConnection close];
		});
		connection.readSource = source;
		[_lock lock];
		[self.connections addObject:connection];
		[_lock unlock];
		dispatch_resume(source);
	}
}

#pragma mark - 命令分发

- (void)handleRequest:(NSDictionary *)request connection:(VFLServerConnection *)connection {
	NSString *command = request[VFLKeyCmd];
	NSString *name = request[VFLKeyVM];

	// 入口统一校验：cmd 必须是非空字符串；除 list 外 vm 也必须是非空字符串。
	// 非法请求直接回错误帧，不让 nil/空名字流到后面的字典键操作里。
	if (![command isKindOfClass:NSString.class] || command.length == 0) {
		[connection sendJSON:@{ VFLKeyOk: @NO, VFLKeyError: @"缺少命令 cmd" }];
		return;
	}
	if (![command isEqualToString:VFLCommandList]
		&& (![name isKindOfClass:NSString.class] || name.length == 0)) {
		[connection sendJSON:@{ VFLKeyOk: @NO, VFLKeyError: @"虚拟机名不能为空" }];
		return;
	}

	if ([command isEqualToString:VFLCommandList]) {
		NSMutableArray *items = [NSMutableArray array];
		for (VFLVMDefinition *definition in [[[VFLVMStore alloc] init] definitions]) {
			VFLMachineSession *session = [self sessionNamed:definition.name];
			[items addObject:@{
				@"name": definition.name,
				VFLKeyState: session != nil ? VFLMachineStateText(session.state) : VFLStateStopped,
				@"memoryMB": @(definition.memoryMB),
				@"cpuCount": @(definition.cpuCount),
				@"displays": @(definition.displayCount),
			}];
		}
		[connection sendJSON:@{ VFLKeyOk: @YES, VFLKeyVms: items }];
		return;
	}

	if ([command isEqualToString:VFLCommandStart] || [command isEqualToString:VFLCommandControl]
		|| [command isEqualToString:VFLCommandShutdown] || [command isEqualToString:VFLCommandKill]
		|| [command isEqualToString:VFLCommandInput]) {
		// 启动前丢掉已停止的旧会话，让磁盘 / 内存等定义改动真正生效。
		if ([command isEqualToString:VFLCommandStart]) {
			[self discardStoppedSessionNamed:name];
		}
		NSError *error = nil;
		VFLMachineSession *session = [self ensureSessionForDefinitionName:name error:&error];
		if (session == nil) {
			[connection sendJSON:@{ VFLKeyOk: @NO, VFLKeyError: error.localizedDescription ?: @"找不到虚拟机" }];
			return;
		}

		if ([command isEqualToString:VFLCommandStart]) {
			if (![session startWithError:&error]) {
				[connection sendJSON:@{ VFLKeyOk: @NO, VFLKeyError: error.localizedDescription ?: @"启动失败" }];
				return;
			}
			// startWithError 返回 YES 只表示启动已发起：等观察者收到 running 才落盘，
			// 否则 EFI 固件失败也会把 firstBoot 清掉，GUI 会误以为该删安装 ISO。
			[self trackFirstBootForSession:session];
			[connection sendJSON:@{ VFLKeyOk: @YES, VFLKeyState: VFLMachineStateText(session.state) }];
			return;
		}

		if ([command isEqualToString:VFLCommandInput]) {
			NSString *base64 = request[VFLKeyData];
		NSData *data = [base64 isKindOfClass:NSString.class]
			? [[NSData alloc] initWithBase64EncodedString:base64 options:0] : nil;
		if (data.length == 0) {
			[connection sendJSON:@{ VFLKeyOk: @NO, VFLKeyError: @"缺少 data（base64）" }];
			return;
		}
		[session sendConsoleInput:data];
		[connection sendJSON:@{ VFLKeyOk: @YES, VFLKeyBytes: @(data.length) }];
		return;
	}

	if ([command isEqualToString:VFLCommandShutdown]) {
			VFLMachineState state = session.state;
			// 只有真正 running 才发关机请求；其它状态如实回报，不能让 CLI 以为关机成功。
			if (state != VFLMachineStateRunning) {
				[connection sendJSON:@{ VFLKeyOk: @NO,
										VFLKeyState: VFLMachineStateText(state),
										VFLKeyError: [NSString stringWithFormat:@"虚拟机未在运行（当前状态：%@）",
												   VFLMachineStateText(state)] }];
				return;
			}
			[session requestShutdown];
			[connection sendJSON:@{ VFLKeyOk: @YES, VFLKeyState: VFLMachineStateText(session.state) }];
			return;
		}

		if ([command isEqualToString:VFLCommandKill]) {
			VFLMachineState state = session.state;
			// forceStop 只有在底层 machine 已创建且仍处于活动周期时才有意义。
			if (session.virtualMachine == nil || !session.isActive) {
				[connection sendJSON:@{ VFLKeyOk: @NO,
										VFLKeyState: VFLMachineStateText(state),
										VFLKeyError: [NSString stringWithFormat:@"虚拟机未启动（当前状态：%@）",
												   VFLMachineStateText(state)] }];
				return;
			}
			[session forceStop];
			[connection sendJSON:@{ VFLKeyOk: @YES, VFLKeyState: VFLMachineStateText(session.state) }];
			return;
		}

		// control：先挂观察者，再回 ok + 历史快照，避免挂观察者之前产生的
		// console/state 事件永久漏掉。事件与快照可能短暂重复（快照取于挂观察者之后），
		// 但终端按乱序/重复帧幂等处理，漏数据比重复数据难排查得多。
		connection.attachedSession = session;
		[session addObserver:connection];
		[connection sendJSON:@{ VFLKeyOk: @YES,
								VFLKeyState: VFLMachineStateText(session.state),
								VFLKeyMessage: session.lastMessage ?: @"" }];
		[connection sendConsoleData:[session consoleSnapshot]];
		return;
	}

	if ([command isEqualToString:VFLCommandDetach]) {
		[connection.attachedSession removeObserver:connection];
		connection.attachedSession = nil;
		[connection sendJSON:@{ VFLKeyOk: @YES }];
		return;
	}

	[connection sendJSON:@{ VFLKeyOk: @NO, VFLKeyError: [NSString stringWithFormat:@"未知命令 %@", command ?: @""] }];
}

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
