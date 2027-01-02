// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLMachineSession.h"
#import "VFLHIDInput.h"
#import "VFLVsockBridge.h"

#import "VFLError.h"
#import "VFLProtocol.h"

#import <errno.h>
#import <fcntl.h>
#import <limits.h>
#import <mach/mach_time.h>
#import <string.h>
#import <unistd.h>

#import "VFLVirtualization.h"
#import "VFLVMDefinition.h"
#import "VFLMachineConfigurationBuilder.h"

NSString *const VFLMachineSessionDidCreateMachineNotification = @"VFLMachineSessionDidCreateMachine";

static const NSUInteger VFLConsoleBufferLimit = 256 * 1024;
/// 串口输入在客户机暂时不读时排队，避免方向键整批丢失；上限防止异常输入无限堆积。
static const NSUInteger VFLConsoleInputQueueLimit = 64 * 1024;
/// EAGAIN 后重试间隔；只排队不阻塞调用方（渲染/按键线程）。
static const int64_t VFLConsoleInputRetryDelayNanos = 50 * NSEC_PER_MSEC;
/// 连续写失败时的日志节流间隔，避免刷屏。
static const uint64_t VFLConsoleInputLogIntervalNanos = 1ULL * NSEC_PER_SEC;
/// 控制台日志落盘上限，超出后不再追加，避免把 Media 写满。
static const unsigned long long VFLConsoleLogLimit = 8ULL * 1024 * 1024;

NSString *VFLMachineStateText(VFLMachineState state) {
	switch (state) {
		case VFLMachineStateStopped: return VFLStateStopped;
		case VFLMachineStateStarting: return VFLStateStarting;
		case VFLMachineStateRunning: return VFLStateRunning;
		case VFLMachineStateStopping: return VFLStateStopping;
		case VFLMachineStateError: return VFLStateError;
	}
	return @"unknown";
}

@implementation VFLMachineSession {
	VZVirtualMachine *_machine;
	VFLHIDInput *_hidInput;
	VFLVsockBridge *_vsockBridge;
	NSFileHandle *_consoleReader;
	int _consoleWriteFD;
	dispatch_queue_t _consoleQueue;
	dispatch_source_t _consoleSource;
	/// 以下三个成员只在 _consoleQueue 上访问；retry 由 dispatch_after 投递。
	NSMutableData *_pendingInput;
	BOOL _pendingInputRetryScheduled;
	uint64_t _lastInputWaitLogTime;
	uint64_t _consoleWriteGeneration;  /// fd 每变化一次加一，用来让旧重试自动失效。

	NSMutableData *_consoleBuffer;
	/// 控制台输出同时落盘，方便直接把文件发出来，不用截图。
	NSFileHandle *_consoleLog;
	unsigned long long _consoleLogBytes;
	NSHashTable<id<VFLSessionObserver>> *_observers;
	NSRecursiveLock *_lock;
	NSLock *_startLock;
	dispatch_source_t _stateTimer;

	VFLMachineState _state;
	NSString *_lastMessage;
}

- (instancetype)initWithDefinition:(VFLVMDefinition *)definition {
	self = [super init];
	if (self) {
		_definition = definition;
		_consoleBuffer = [NSMutableData data];
		_observers = [NSHashTable weakObjectsHashTable];
		_lock = [[NSRecursiveLock alloc] init];
		_startLock = [[NSLock alloc] init];
		_consoleQueue = dispatch_queue_create("com.vfl.console", DISPATCH_QUEUE_SERIAL);
		_consoleWriteFD = -1;
		_pendingInput = [NSMutableData data];
		_lastInputWaitLogTime = 0;
		_state = VFLMachineStateStopped;
		_lastMessage = @"已停止";
	}
	return self;
}

- (void)dealloc {
	if (_stateTimer != nil) {
		dispatch_source_cancel(_stateTimer);
		_stateTimer = nil;
	}
	// dealloc 里绝不能派发捕获 self 的 block 到 consoleQueue：
	// block 会 retain 正在析构的 self，执行完 objc_release 时崩在 _Block_release。
	// 这里同步关掉 fd；对象马上销毁，没有并发访问者，不需要往队列派发清理。
	[_lock lock];
	_consoleWriteGeneration++;
	if (_consoleWriteFD >= 0) {
		close(_consoleWriteFD);
		_consoleWriteFD = -1;
	}
	if (_consoleSource != nil) {
		dispatch_source_cancel(_consoleSource);
		_consoleSource = nil;
	}
	if (_consoleReader != nil) {
		[_consoleReader closeFile];
		_consoleReader = nil;
	}
	if (_consoleLog != nil) {
		[_consoleLog closeFile];
		_consoleLog = nil;
	}
	_pendingInput = nil;
	_pendingInputRetryScheduled = NO;
	[_lock unlock];
	// 不在这里碰 VZ：dealloc 可能发生在任意队列，而 VZ 只接受主队列调用。
}

#pragma mark - 只读属性

- (VFLMachineState)state {
	[_lock lock];
	VFLMachineState state = _state;
	[_lock unlock];
	return state;
}

- (NSString *)lastMessage {
	[_lock lock];
	NSString *message = [_lastMessage copy];
	[_lock unlock];
	return message;
}

- (BOOL)isActive {
	[_lock lock];
	BOOL active = NO;
	if (_state == VFLMachineStateRunning || _state == VFLMachineStateStopping) {
		active = YES;
	} else if (_state == VFLMachineStateStarting) {
		// Starting 但没有机器对象说明上一次初始化早退，允许重试而不是当作成功。
		active = _machine != nil;
	}
	[_lock unlock];
	return active;
}

- (id)virtualMachine {
	return _machine;
}

#pragma mark - 观察者

- (void)addObserver:(id<VFLSessionObserver>)observer {
	if (observer == nil) {
		return;
	}
	[_lock lock];
	if (![_observers containsObject:observer]) {
		[_observers addObject:observer];
	}
	[_lock unlock];
}

- (void)removeObserver:(id<VFLSessionObserver>)observer {
	[_lock lock];
	[_observers removeObject:observer];
	[_lock unlock];
}

- (NSArray<id<VFLSessionObserver>> *)observerSnapshot {
	[_lock lock];
	NSArray *copy = [_observers allObjects];
	[_lock unlock];
	return copy;
}

#pragma mark - 状态

- (void)setState:(VFLMachineState)state message:(NSString *)message {
	[_lock lock];
	_state = state;
	_lastMessage = [message copy];
	NSArray *observers = [_observers allObjects];
	[_lock unlock];
	// VM 活跃标记：SpringBoard tweak（VFLKeyboardTweak）据此抑制系统快捷键
	// （Command+Tab 会让越狱 iPadOS 的 SpringBoard 崩 → 安全模式）。
	if (state == VFLMachineStateRunning) {
		[[NSFileManager defaultManager] createFileAtPath:@"/tmp/vfl-vm-active"
												contents:nil attributes:nil];
	} else if (state == VFLMachineStateStopped || state == VFLMachineStateError) {
		[[NSFileManager defaultManager] removeItemAtPath:@"/tmp/vfl-vm-active" error:nil];
	}
	NSLog(@"[VFL] %@ 状态 %@：%@", self.definition.name, VFLMachineStateText(state), message);
	for (id<VFLSessionObserver> observer in observers) {
		[observer session:self didChangeState:state message:message];
	}
}

#pragma mark - 控制台

- (void)appendConsoleData:(NSData *)data {
	if (data.length == 0) {
		return;
	}
	NSArray *observers = nil;
	[_lock lock];
	[_consoleBuffer appendData:data];
	if (_consoleLog != nil) {
		if (_consoleLogBytes < VFLConsoleLogLimit) {
			@try {
				[_consoleLog writeData:data];
				_consoleLogBytes += data.length;
			} @catch (NSException *exception) {
				NSLog(@"[VFL] 控制台日志写入失败：%@", exception.reason);
				[_consoleLog closeFile];
				_consoleLog = nil;
			}
		} else if (_consoleLogBytes != ULLONG_MAX) {
			_consoleLogBytes = ULLONG_MAX;
			NSLog(@"[VFL] 控制台日志已达 %llu 字节上限，停止写入", VFLConsoleLogLimit);
		}
	}
	if (_consoleBuffer.length > VFLConsoleBufferLimit) {
		NSUInteger excess = _consoleBuffer.length - VFLConsoleBufferLimit;
		[_consoleBuffer replaceBytesInRange:NSMakeRange(0, excess) withBytes:NULL length:0];
	}
	observers = [_observers allObjects];
	[_lock unlock];

	for (id<VFLSessionObserver> observer in observers) {
		[observer session:self didOutputConsoleData:data];
	}
}

- (NSData *)consoleSnapshot {
	[_lock lock];
	NSData *snapshot = [_consoleBuffer copy];
	[_lock unlock];
	return snapshot;
}

/// 只在 consoleQueue 上调用：尽力把队首数据写进 fd，写不完/写不进就保留并安排重试。
/// fd 是入口处锁内拷贝的局部值；closeConsolePipes 会令 generation 失效并清空重试。
- (void)flushPendingInputToFD:(int)fd generation:(uint64_t)generation {
	if (_pendingInput.length == 0 || fd < 0) {
		return;
	}
	NSInteger consumed = 0;
	NSInteger held = (NSInteger)_pendingInput.length;
	BOOL shouldRetry = NO;
	const uint8_t *bytes = _pendingInput.bytes;
	while (consumed < held) {
		ssize_t written = write(fd, bytes + consumed, (size_t)(held - consumed));
		if (written > 0) {
			consumed += (NSInteger)written;
			continue;
		}
		if (written < 0 && errno == EINTR) {
			continue;
		}
		if (written < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
			shouldRetry = YES;
			uint64_t now = mach_absolute_time();
			if (now - _lastInputWaitLogTime >= VFLConsoleInputLogIntervalNanos) {
				NSLog(@"[VFL] 串口输入缓冲满，保留 %ld 字节并在 %lld ms 后重试",
					  (long)(held - consumed),
					  (long long)(VFLConsoleInputRetryDelayNanos / NSEC_PER_MSEC));
				_lastInputWaitLogTime = now;
			}
		} else {
			NSLog(@"[VFL] 串口写入失败：%s，保留 %ld 字节等待重试",
				  strerror(errno), (long)(held - consumed));
			shouldRetry = YES;
		}
		break;
	}
	if (consumed > 0) {
		[_pendingInput replaceBytesInRange:NSMakeRange(0, (NSUInteger)consumed) withBytes:NULL length:0];
	}
	if (!shouldRetry || _pendingInput.length == 0) {
		return;
	}
	if (_pendingInputRetryScheduled) {
		return;  // 已有重试在路上，避免重复投递。
	}
	_pendingInputRetryScheduled = YES;
	__weak typeof(self) weakSelf = self;
	// dispatch_after 会 copy block；block 里绝不能再引用 self->_pendingInputRetry
	// （那是 copy 后的另一个 block，自引用会在释放时 _Block_release 崩溃）。
	// 只用一个 BOOL 标记，彻底避开 block 自引用。
	dispatch_after(dispatch_time(DISPATCH_TIME_NOW, VFLConsoleInputRetryDelayNanos),
				   _consoleQueue, ^{
		typeof(self) queueSelf = weakSelf;
		if (queueSelf == nil) {
			return;
		}
		[queueSelf->_lock lock];
		BOOL stale = !queueSelf->_pendingInputRetryScheduled
			|| queueSelf->_consoleWriteGeneration != generation;
		[queueSelf->_lock unlock];
		if (stale) {
			return;
		}
		queueSelf->_pendingInputRetryScheduled = NO;
		[queueSelf flushPendingInputToFD:fd generation:generation];
	});
}

- (void)sendConsoleInput:(NSData *)data {
	if (data.length == 0) {
		return;
	}
	// 锁内同时拷贝 fd、generation 与有效标志，block 只用局部值。
	[_lock lock];
	int fd = _consoleWriteFD;
	uint64_t generation = _consoleWriteGeneration;
	BOOL valid = fd >= 0;
	[_lock unlock];
	if (!valid) {
		return;
	}
	NSData *payload = [data copy];
	__weak typeof(self) weakSelf = self;
	dispatch_async(_consoleQueue, ^{
		typeof(self) queueSelf = weakSelf;
		if (queueSelf == nil) {
			return;
		}
		// 再次在锁内核对：closeConsolePipes 可能已经换过 fd。
		[queueSelf->_lock lock];
		BOOL stale = (queueSelf->_consoleWriteFD != fd
					  || queueSelf->_consoleWriteGeneration != generation || fd < 0);
		[queueSelf->_lock unlock];
		if (stale) {
			return;
		}
		[queueSelf->_pendingInput appendData:payload];
		NSUInteger backlog = queueSelf->_pendingInput.length;
		if (backlog > VFLConsoleInputQueueLimit) {
			NSUInteger dropped = backlog - VFLConsoleInputQueueLimit;
			[queueSelf->_pendingInput replaceBytesInRange:NSMakeRange(0, dropped) withBytes:NULL length:0];
			NSLog(@"[VFL] 串口输入队列超过 %lu 字节，丢弃最旧 %lu 字节",
				  (unsigned long)VFLConsoleInputQueueLimit, (unsigned long)dropped);
		}
		[queueSelf flushPendingInputToFD:fd generation:generation];
	});
}

- (void)closeConsolePipes {
	// 先在锁内让 fd/generation 失效：在途 sendConsoleInput 的 block 会据此跳过，
	// 不会在 close 之后还往已关（或被复用）的 fd 写。
	[_lock lock];
	_consoleWriteGeneration++;
	if (_consoleWriteFD >= 0) {
		close(_consoleWriteFD);
		_consoleWriteFD = -1;
	}
	[_lock unlock];
	// 清队列用异步：绝不持 _lock 跨队列同步，避免和 consoleQueue 上的
	// appendConsoleData（也取 _lock）形成 ABBA 死锁。
	__weak typeof(self) weakSelfForCleanup = self;
	dispatch_async(_consoleQueue, ^{
		typeof(self) cleanupSelf = weakSelfForCleanup;
		if (cleanupSelf == nil) {
			return;
		}
		cleanupSelf->_pendingInput = [NSMutableData data];
		cleanupSelf->_pendingInputRetryScheduled = NO;
	});
	[_lock lock];
	if (_consoleSource != nil) {
		dispatch_source_cancel(_consoleSource);
		_consoleSource = nil;
	}
	if (_consoleReader != nil) {
		[_consoleReader closeFile];
		_consoleReader = nil;
	}
	if (_consoleLog != nil) {
		[_consoleLog closeFile];
		_consoleLog = nil;
	}
	[_lock unlock];
}

#pragma mark - 启动失败收尾

/// 所有早退路径统一走这里：清控制台/定时器、进入 Error、回填 NSError。
/// NSRecursiveLock 允许 setState 等内部再次取锁，避免调用方自己处理锁状态。
- (BOOL)failStartWithCode:(VFLErrorCode)code
				  message:(NSString *)message
				   detail:(NSError *)detail
					error:(NSError **)error {
	[self closeConsolePipes];
	if (_stateTimer != nil) {
		dispatch_source_cancel(_stateTimer);
		_stateTimer = nil;
	}
	// 异步 start 失败时 _machine 已经赋值；不清掉会让下次 start 在这个对象上
	// 再建一台 VZVirtualMachine，旧 VMM/串口资源全泄漏。
	[_lock lock];
	_machine = nil;
	_hidInput = nil;
	[_lock unlock];
	[self setState:VFLMachineStateError message:message];
	if (error != NULL) {
		*error = detail ?: VFLError(code, @"%@", message ?: @"启动失败");
	}
	return NO;
}

- (BOOL)failStartWithCode:(VFLErrorCode)code message:(NSString *)message error:(NSError **)error {
	return [self failStartWithCode:code message:message detail:nil error:error];
}

#pragma mark - 启动

/// 只读文件尾部，避免把几十 MB 的 VMM 日志全塞进 app.log。
static NSString *VFLLogTail(NSString *path, NSUInteger limit) {
	NSFileHandle *handle = [NSFileHandle fileHandleForReadingAtPath:path];
	if (handle == nil) {
		return @"(没有内容)";
	}
	@try {
		unsigned long long length = [handle seekToEndOfFile];
		if (length == 0) {
			return @"(没有内容)";
		}
		if (length > (unsigned long long)limit) {
			[handle seekToFileOffset:length - (unsigned long long)limit];
		}
		NSData *data = [handle readDataToEndOfFile];
		if (data.length == 0) {
			return @"(没有内容)";
		}
		return [[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding] ?: @"(无法解码)";
	} @catch (NSException *exception) {
		return [NSString stringWithFormat:@"(读取失败：%@)", exception.reason ?: @"未知错误"];
	} @finally {
		[handle closeFile];
	}
}

/// 启动卡住时把 VMM 侧日志带进 app.log，省得再去翻 /tmp。
- (void)logVMCompositeLaunchDetail {
	NSLog(@"[VFL] 启动 20 秒仍未完成，导出 VMM 侧日志");
	NSArray<NSString *> *paths = @[
		@"/tmp/vzxpchook.log",
		@"/tmp/vmmhook.log",
		[VFLDataDirectory() stringByAppendingPathComponent:@"vmm.stderr.log"],
	];
	for (NSString *path in paths) {
		NSLog(@"[VFL] %@:\n%@", path, VFLLogTail(path, 4096));
	}
}

- (BOOL)startWithError:(NSError **)error {
	// 并发 start 必须串行：否则两个请求都能通过 isActive 检查并抢同一台机器。
	[_startLock lock];
	BOOL active = NO;
	if (_state == VFLMachineStateRunning || _state == VFLMachineStateStopping) {
		active = YES;
	} else if (_state == VFLMachineStateStarting) {
		// 只有真正创建出机器对象才算启动中；没有机器的 Starting 一律留给调用方重试。
		active = _machine != nil;
	}
	if (active) {
		[_startLock unlock];
		return YES;
	}

	NSString *diagnostic = nil;
	NSLog(@"[VFL] 启动 %@：准备 VZ 运行时", self.definition.name);
	BOOL prepared = VFLVirtualizationPrepare(&diagnostic);
	if (!prepared) {
		[_startLock unlock];
		NSLog(@"[VFL] VZ 运行时就绪失败：%@", diagnostic);
		[self failStartWithCode:VFLErrorCodeVirtualizationUnavailable message:diagnostic ?: @"Virtualization 不可用" error:error];
		return NO;
	}
	VFLVMDefinition *definition = self.definition;

	[self setState:VFLMachineStateStarting message:@"创建虚拟硬件…"];

	// 上一轮跑过的管道与旧画面都要清掉，否则重启会读到残留输出。
	[self closeConsolePipes];
	[_lock lock];
	[_consoleBuffer setLength:0];
	NSString *consoleLogName = [definition.name stringByReplacingOccurrencesOfString:@"/" withString:@"_"];
	NSString *consoleLogPath = [VFLDataDirectory() stringByAppendingPathComponent:
		[NSString stringWithFormat:@"console-%@.log", consoleLogName]];
	[NSFileManager.defaultManager createFileAtPath:consoleLogPath contents:nil attributes:nil];
	_consoleLog = [NSFileHandle fileHandleForWritingAtPath:consoleLogPath];
	_consoleLogBytes = 0;
	[_lock unlock];
	NSLog(@"[VFL] 控制台输出同时写入 %@", consoleLogPath);

	// 串口：hostToGuest 让客户机读，guestToHost 让客户机写。pipe fd 归 session 所有，
	// 串口 attachment 在这里建好，再交给 builder 塞进配置。
	int hostToGuest[2] = { -1, -1 };
	int guestToHost[2] = { -1, -1 };
	if (pipe(hostToGuest) != 0 || pipe(guestToHost) != 0) {
		// 第二条 pipe 失败时第一条的 fd 也要关掉，不能留给下一次启动。
		for (int index = 0; index < 2; index++) {
			if (hostToGuest[index] >= 0) close(hostToGuest[index]);
			if (guestToHost[index] >= 0) close(guestToHost[index]);
		}
		[_startLock unlock];
		return [self failStartWithCode:VFLErrorCodeSerialPipeFailed message:@"串口管道创建失败" error:error];
	}
	fcntl(hostToGuest[1], F_SETFL, O_NONBLOCK);
	[_lock lock];
	_consoleWriteFD = hostToGuest[1];
	_consoleWriteGeneration++;
	[_lock unlock];

	NSFileHandle *reading = [[NSFileHandle alloc] initWithFileDescriptor:hostToGuest[0] closeOnDealloc:YES];
	NSFileHandle *writing = [[NSFileHandle alloc] initWithFileDescriptor:guestToHost[1] closeOnDealloc:YES];
	VZFileHandleSerialPortAttachment *attachment =
		[(VZFileHandleSerialPortAttachment *)VFLAlloc(@"VZFileHandleSerialPortAttachment")
		 initWithFileHandleForReading:reading
				 fileHandleForWriting:writing];
	// 串口硬件优先用 PL011（固定地址的独立 UART）：EFI 固件阶段没有 virtio 驱动，
	// 只能靠它打印。VZSerialPortConfiguration 是抽象基类，具体实现叫
	// _VZPL011SerialPortConfiguration；直接实例化基类会抛 "Create a concrete instance"。
	Class pl011PortClass = NSClassFromString(@"_VZPL011SerialPortConfiguration");
	id serialPort = nil;
	if (pl011PortClass != Nil) {
		@try {
			serialPort = [(id)[pl011PortClass alloc] init];
			[serialPort setValue:attachment forKey:@"attachment"];
			NSLog(@"[VFL] 串口使用 PL011（_VZPL011SerialPortConfiguration）");
		} @catch (NSException *exception) {
			NSLog(@"[VFL] PL011 串口创建失败：%@", exception.reason);
			serialPort = nil;
		}
	}
	if (serialPort == nil) {
		Class virtioPortClass = NSClassFromString(@"VZVirtioConsoleDeviceSerialPortConfiguration");
		if (virtioPortClass != Nil) {
			serialPort = [(id)[virtioPortClass alloc] init];
			[serialPort setValue:attachment forKey:@"attachment"];
			NSLog(@"[VFL] 串口退化为 virtio-console，固件阶段可能没有控制台");
		}
	}
	NSArray *serialPorts = serialPort != nil ? @[ serialPort ] : @[];

	// 纯配置构造交给 builder；失败文案与错误码由它原样回填。
	NSError *configurationError = nil;
	VZVirtualMachineConfiguration *configuration =
		[VFLMachineConfigurationBuilder configurationWithDefinition:definition
													serialPorts:serialPorts
														  error:&configurationError];
	if (configuration == nil) {
		// guestToHost[0] 还没交给 startConsoleReaderWithDescriptor，这里自己关掉。
		close(guestToHost[0]);
		[_startLock unlock];
		NSError *detail = configurationError.userInfo[VFLConfigurationBuilderUnderlyingErrorKey];
		return [self failStartWithCode:(VFLErrorCode)configurationError.code
							  message:configurationError.localizedDescription
							   detail:detail
								error:error];
	}

	NSError *validationError = nil;
	if (![configuration validateWithError:&validationError]) {
		close(guestToHost[0]);
		[_startLock unlock];
		return [self failStartWithCode:VFLErrorCodeValidationFailed
							  message:validationError.localizedDescription ?: @"配置校验失败"
								detail:validationError
								 error:error];
	}

	// 私有框架不能静态链接，必须运行时取类，否则 ld 找不到 _OBJC_CLASS_$_VZVirtualMachine。
	[self startConsoleReaderWithDescriptor:guestToHost[0]];

	// VZ 规定所有调用都必须在虚拟机创建时所在的队列上（默认主队列）。
	// 之前在 dispatch 全局队列里调 start，Virtualization 内部的
	// dispatch_assert_queue 直接抛 SIGTRAP——这就是“到 EFI 就没日志”的原因。
	__weak typeof(self) weakSelf = self;
	__block NSString *__strong startFailure = nil;
	NSError *__autoreleasing *errorOut = error;
	void (^beginStart)(void) = ^{
		typeof(self) strongSelf = weakSelf;
		if (strongSelf == nil) {
			return;
		}
		@try {
			VZVirtualMachine *machine = [(VZVirtualMachine *)VFLAlloc(@"VZVirtualMachine")
					initWithConfiguration:configuration];
			if (machine == nil) {
				startFailure = @"创建虚拟机失败";
				return;
			}
			strongSelf->_machine = machine;
			strongSelf->_hidInput = [[VFLHIDInput alloc] initWithMachine:machine];
			// 画面视图要在 start 之前建好并 setFramebuffer:，否则收不到帧。
			[[NSNotificationCenter defaultCenter]
				postNotificationName:VFLMachineSessionDidCreateMachineNotification
							  object:strongSelf];
			[strongSelf startStatePolling];
			NSLog(@"[VFL] 开始启动（内核直启模式）");
			@try {
				[strongSelf->_machine startWithCompletionHandler:^(NSError *startError) {
					typeof(self) insideSelf = weakSelf;
					if (insideSelf == nil) {
						return;
					}
					if (startError != nil) {
						NSLog(@"[VFL] 启动失败：%@", startError);
						dispatch_async(dispatch_get_main_queue(), ^{
							typeof(self) errorSelf = weakSelf;
							[errorSelf failStartWithCode:VFLErrorCodeVMStartFailed
												 message:startError.localizedDescription ?: @"启动失败"
												   detail:startError
													error:NULL];
						});
						return;
					}
					// 告诉 VZHostCompat 虚拟机已启动：它会把启动前扣住的帧更新放行。
					VFLNotifyHostVMStarted();
					// GPU 转发：VM running 后再注册 vsock listener（设备此时才就绪）。
					id socketDevices = [insideSelf->_machine valueForKey:@"socketDevices"];
					id socketDevice = [socketDevices isKindOfClass:[NSArray class]]
						? ((NSArray *)socketDevices).firstObject : nil;
					if (socketDevice != nil) {
						NSString *renderSock = @"/var/mobile/Media/VFL/run/render.sock";
						insideSelf->_vsockBridge = [[VFLVsockBridge alloc]
							initWithSocketDevice:socketDevice unixSocketPath:renderSock];
						[insideSelf->_vsockBridge start];
						NSLog(@"[VFL] vsock GPU bridge started (after VM running)");
					} else {
						NSLog(@"[VFL] vsock: no socket device after start!");
					}
					[insideSelf setState:VFLMachineStateRunning message:@"客户机运行中"];
				}];
			} @catch (NSException *exception) {
				NSLog(@"[VFL] 启动异常：%@", exception);
				startFailure = exception.reason ?: @"启动异常";
			}
		} @catch (NSException *exception) {
			NSLog(@"[VFL] 创建虚拟机异常：%@", exception);
			startFailure = exception.reason ?: @"创建虚拟机失败";
		}
	};
	if (NSThread.isMainThread) {
		beginStart();
	} else {
		dispatch_sync(dispatch_get_main_queue(), beginStart);
	}
	[_startLock unlock];
	if (startFailure != nil) {
		return [self failStartWithCode:VFLErrorCodeVMStartFailed message:startFailure error:errorOut];
	}
	__weak typeof(self) monitorSelf = self;
	dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(20 * NSEC_PER_SEC)),
				   dispatch_get_global_queue(QOS_CLASS_UTILITY, 0), ^{
		typeof(self) strongSelf = monitorSelf;
		if (strongSelf != nil && strongSelf.state == VFLMachineStateStarting) {
			[strongSelf logVMCompositeLaunchDetail];
		}
	});
	return YES;
}

/// 客户机自己关机时 VZ 不会通知我们（iOS 上没有 delegate 头文件），轮询 state 兜底。
- (void)startStatePolling {
	if (_stateTimer != nil) {
		return;
	}
	// 轮询也在主队列：VZ 的 state getter 同样要求当前队列是虚拟机所在队列。
	_stateTimer = dispatch_source_create(DISPATCH_SOURCE_TYPE_TIMER, 0, 0,
										 dispatch_get_main_queue());
	dispatch_source_set_timer(_stateTimer,
							  dispatch_time(DISPATCH_TIME_NOW, NSEC_PER_SEC),
							  NSEC_PER_SEC,
							  100 * NSEC_PER_MSEC);
	__weak typeof(self) weakSelf = self;
	dispatch_source_set_event_handler(_stateTimer, ^{
		typeof(self) strongSelf = weakSelf;
		if (strongSelf == nil) {
			return;
		}
		VZVirtualMachine *machine = strongSelf->_machine;
		if (machine == nil) {
			return;
		}
		if (strongSelf.state == VFLMachineStateRunning
			&& machine.state == VZVirtualMachineStateStopped) {
			[strongSelf closeConsolePipes];
			[strongSelf setState:VFLMachineStateStopped message:@"客户机已关机"];
		}
	});
	dispatch_resume(_stateTimer);
}

- (void)startConsoleReaderWithDescriptor:(int)descriptor {	_consoleReader = [[NSFileHandle alloc] initWithFileDescriptor:descriptor closeOnDealloc:YES];
	int fd = descriptor;
	dispatch_source_t source = dispatch_source_create(DISPATCH_SOURCE_TYPE_READ, (uintptr_t)fd, 0, _consoleQueue);
	__weak typeof(self) weakSelf = self;
	dispatch_source_set_event_handler(source, ^{
		typeof(self) strongSelf = weakSelf;
		if (strongSelf == nil) {
			return;
		}
		uint8_t buffer[4096];
		ssize_t count = read(fd, buffer, sizeof(buffer));
		if (count > 0) {
			[strongSelf appendConsoleData:[NSData dataWithBytes:buffer length:(NSUInteger)count]];
		}
	});
	dispatch_resume(source);
	_consoleSource = source;
}

- (void)handleHIDEvent:(NSData *)payload {
	if (_hidInput == nil || payload.length < 1) return;
	const uint8_t *b = payload.bytes;
	NSUInteger n = payload.length;
	switch (b[0]) {
		case 1: {   /* key: u16 usage + u8 pressed */
			if (n < 4) return;
			uint16_t usage = b[1] | (b[2] << 8);
			[_hidInput sendKeyUsage:usage pressed:(b[3] != 0)];
			break;
		}
		case 2: {   /* pointer: f64 x + f64 y + u8 pressed */
			if (n < 18) return;
			double x = 0, y = 0;
			memcpy(&x, b + 1, 8); memcpy(&y, b + 9, 8);
			[_hidInput sendPointerAtX:x y:y pressed:(b[17] != 0)];
			break;
		}
		case 3: {   /* scroll: 4*f64 + u32 phase */
			if (n < 34) return;
			double dx = 0, dy = 0, adx = 0, ady = 0;
			uint32_t phase = 0;
			memcpy(&dx, b + 1, 8); memcpy(&dy, b + 9, 8);
			memcpy(&adx, b + 17, 8); memcpy(&ady, b + 25, 8);
			memcpy(&phase, b + 33, 4);
			[_hidInput sendScrollDeltaX:dx deltaY:dy acceleratedX:adx acceleratedY:ady phase:phase];
			break;
		}
		default: break;
	}
}

#pragma mark - 停止

- (void)requestShutdown {
	if (_machine == nil || self.state != VFLMachineStateRunning) {
		return;
	}
	[self setState:VFLMachineStateStopping message:@"正在关机…"];
	__weak typeof(self) weakSelf = self;
	dispatch_async(dispatch_get_main_queue(), ^{
		typeof(self) strongSelf = weakSelf;
		if (strongSelf == nil) {
			return;
		}
		NSError *error = nil;
		if (![strongSelf->_machine requestStopWithError:&error]) {
			[strongSelf setState:VFLMachineStateRunning
						 message:error.localizedDescription ?: @"关机请求失败"];
			return;
		}
		// 客户机不响应优雅关机请求时，超时后强制停止，避免一直卡在“关机中”。
		dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(10 * NSEC_PER_SEC)),
					   dispatch_get_main_queue(), ^{
			typeof(self) insideSelf = weakSelf;
			if (insideSelf == nil) return;
			if (insideSelf.state == VFLMachineStateStopping) {
				[insideSelf forceStop];
			}
		});
	});
}

- (void)forceStop {
	if (_machine == nil) {
		return;
	}
	[self setState:VFLMachineStateStopping message:@"强制关机…"];
	__weak typeof(self) weakSelf = self;
	dispatch_async(dispatch_get_main_queue(), ^{
		typeof(self) strongSelf = weakSelf;
		if (strongSelf == nil) {
			return;
		}
		[strongSelf->_machine stopWithCompletionHandler:^(NSError *error) {
			typeof(self) insideSelf = weakSelf;
			if (insideSelf == nil) {
				return;
			}
			if (error != nil) {
				[insideSelf setState:VFLMachineStateError
							  message:error.localizedDescription ?: @"强制关机失败"];
				return;
			}
			[insideSelf setState:VFLMachineStateStopped message:@"已停止"];
		}];
	});
}

@end
