// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

#import <errno.h>
#import <fcntl.h>
#import <signal.h>
#import <string.h>
#import <sys/select.h>
#import <sys/types.h>
#import <signal.h>
#import <termios.h>
#import <unistd.h>

#import "VFLClient.h"
#import "VFLServer.h"
#import "VFLError.h"
#import "VFLVMDefinition.h"
#import "VFLISOExtractor.h"
#import "VFLProtocol.h"

/// 串口是「字节流」，终端是「字符设备」：所有输出都要排进同一条队，
/// 否则后台事件线程与主线程的消息会互相插进半行。
static NSLock *VFLOutputLock(void) {
	static NSLock *lock = nil;
	static dispatch_once_t once;
	dispatch_once(&once, ^{
		lock = [[NSLock alloc] init];
	});
	return lock;
}

static void VFLWriteData(NSData *data) {
	if (data.length == 0) {
		return;
	}
	[VFLOutputLock() lock];
	const uint8_t *bytes = data.bytes;
	NSUInteger remaining = data.length;
	while (remaining > 0) {
		ssize_t written = write(STDOUT_FILENO, bytes, remaining);
		if (written <= 0) {
			break;
		}
		bytes += written;
		remaining -= (NSUInteger)written;
	}
	[VFLOutputLock() unlock];
}

static void VFLWriteString(NSString *string) {
	VFLWriteData([string dataUsingEncoding:NSUTF8StringEncoding]);
}

static void VFLWriteError(NSString *string) {
	NSString *line = [string hasSuffix:@"\n"] ? string : [string stringByAppendingString:@"\n"];
	VFLWriteData([line dataUsingEncoding:NSUTF8StringEncoding]);
}

static NSString *VFLConnectFailure(NSError *error) {
	return [NSString stringWithFormat:@"vfl: %@", error.localizedDescription ?: @"连不上守护进程"];
}

static void VFLPrintUsage(FILE *stream) {
	fputs("用法：\n"
		  "  vfl list              列出虚拟机\n"
		  "  vfl start <名称>      启动虚拟机\n"
		  "  vfl control <名称>    连接串口控制台（Ctrl-C 退出，重连仍是同一上下文）\n"
		  "  vfl shut <名称>       正常关机\n"
		  "  vfl kill <名称>       强制关机\n"
		  "  vfl input <名称> <hex>  往串口注入字节（如 1b5b41=上）\n"

		  "  vfl daemon            守护进程（由 LaunchDaemon 调起）\n", stream);
}

#pragma mark - 终端原始模式

static struct termios VFLSavedTermios;
static BOOL VFLTerminalIsRaw = NO;

static void VFLRestoreTerminal(void) {
	if (!VFLTerminalIsRaw) {
		return;
	}
	tcsetattr(STDIN_FILENO, TCSANOW, &VFLSavedTermios);
	VFLTerminalIsRaw = NO;
}

static void VFLSignalHandler(int signalNumber) {
	VFLRestoreTerminal();
	_exit(128 + signalNumber);
}

static BOOL VFLEnterRawMode(void) {
	if (tcgetattr(STDIN_FILENO, &VFLSavedTermios) != 0) {
		return NO;
	}
	struct termios raw = VFLSavedTermios;
	cfmakeraw(&raw);
	// 保留输出换行转换，客户机只发 \n 时终端也能回到行首。
	raw.c_oflag |= OPOST;
	if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0) {
		return NO;
	}
	VFLTerminalIsRaw = YES;
	signal(SIGINT, VFLSignalHandler);
	signal(SIGTERM, VFLSignalHandler);
	signal(SIGHUP, VFLSignalHandler);
	atexit(VFLRestoreTerminal);
	return YES;
}

#pragma mark - 简单命令

/// 把 VM 的 ISO 启动项改指向 GRUB，绕过 shim 的 MOK 变量处理。
static int VFLRunPatchISO(NSString *name) {
	VFLVMStore *store = [[VFLVMStore alloc] init];
	NSError *error = nil;
	VFLVMDefinition *definition = [store definitionNamed:name];
	if (definition == nil) {
		VFLWriteError([NSString stringWithFormat:@"vfl: 找不到虚拟机 %@", name]);
		return 1;
	}
	NSString *isoPath = nil;
	NSUInteger isoIndex = NSNotFound;
	NSUInteger index = 0;
	for (NSString *path in definition.diskPaths) {
		if ([path.lowercaseString hasSuffix:@".iso"]) {
			isoPath = path;
			isoIndex = index;
		}
		index++;
	}
	if (isoPath == nil) {
		VFLWriteError(@"vfl: 这台虚拟机没有挂载 ISO 镜像");
		return 1;
	}
	NSString *base = [isoPath.lastPathComponent stringByDeletingPathExtension];
	NSString *destination = [[isoPath stringByDeletingLastPathComponent]
							 stringByAppendingPathComponent:[base stringByAppendingString:@"-grub.iso"]];
	if (![VFLISOExtractor patchGRUBBootEntryInISOAtPath:isoPath toPath:destination error:&error]) {
		VFLWriteError([NSString stringWithFormat:@"vfl: 修补 ISO 失败：%@",
					   error.localizedDescription ?: @"未知错误"]);
		return 1;
	}
	NSMutableArray<NSString *> *disks = [definition.diskPaths mutableCopy];
	disks[isoIndex] = destination;
	definition.diskPaths = disks;
	if (![store saveDefinition:definition error:&error]) {
		VFLWriteError([NSString stringWithFormat:@"vfl: 已生成 %@，但保存 VM 定义失败：%@",
					   destination, error.localizedDescription ?: @"未知错误"]);
		return 1;
	}
	VFLWriteString([NSString stringWithFormat:@"已生成 %@，并更新虚拟机 %@ 使用这份镜像。\n",
					destination, name]);
	return 0;
}

/// 往串口注入原始字节，hex 是连续十六进制字符串。
static int VFLRunInput(NSString *name, NSString *hex) {
	NSMutableData *data = [NSMutableData data];
	NSUInteger length = hex.length / 2;
	for (NSUInteger index = 0; index < length; index++) {
		unsigned int value = 0;
		[[NSScanner scannerWithString:[hex substringWithRange:NSMakeRange(index * 2, 2)]]
			scanHexInt:&value];
		uint8_t byte = (uint8_t)value;
		[data appendBytes:&byte length:1];
	}
	if (data.length == 0) {
		VFLWriteError(@"vfl: 无效的 hex 字节串\n");
		return 2;
	}
	NSError *error = nil;
	VFLClient *client = [VFLClient connectWithError:&error];
	if (client == nil) {
		VFLWriteError(VFLConnectFailure(error));
		return 1;
	}
	NSDictionary *response = [client sendRequest:@{
		VFLKeyCmd: VFLCommandInput,
		VFLKeyVM: name,
		VFLKeyData: [data base64EncodedStringWithOptions:0],
	} error:&error];
	[client close];
	if (response == nil || ![response[VFLKeyOk] boolValue]) {
		VFLWriteError([NSString stringWithFormat:@"vfl: 注入失败：%@\n",
					   response[VFLKeyError] ?: error.localizedDescription ?: @"未知错误"]);
		return 1;
	}
	VFLWriteString([NSString stringWithFormat:@"已注入 %lu 字节\n", (unsigned long)data.length]);
	return 0;
}

static int VFLRunList(void) {
	NSError *error = nil;
	VFLClient *client = [VFLClient connectWithError:&error];
	if (client == nil) {
		VFLWriteError(VFLConnectFailure(error));
		return 1;
	}
	NSDictionary *response = [client sendRequestWithCommand:VFLCommandList vm:nil error:&error];
	if (response == nil) {
		VFLWriteError(VFLConnectFailure(error));
		return 1;
	}
	if (![response[VFLKeyOk] boolValue]) {
		VFLWriteError([NSString stringWithFormat:@"vfl: %@", response[VFLKeyError] ?: @"查询失败"]);
		return 1;
	}
	NSArray *vms = [response[VFLKeyVms] isKindOfClass:NSArray.class] ? response[VFLKeyVms] : @[];
	if (vms.count == 0) {
		VFLWriteString(@"还没有虚拟机。先在 VFL App 里新建一台。\n");
		return 0;
	}
	VFLWriteString([NSString stringWithFormat:@"%-18s %-10s %9s %4s %4s\n",
					"名称", "状态", "内存", "CPU", "显示"]);
	for (NSDictionary *item in vms) {
		NSMutableString *name = [(item[@"name"] ?: @"") mutableCopy];
		while (name.length < 18) {
			[name appendString:@" "];
		}
		NSMutableString *state = [(item[VFLKeyState] ?: @"") mutableCopy];
		while (state.length < 10) {
			[state appendString:@" "];
		}
		VFLWriteString([NSString stringWithFormat:@"%@ %@ %7lluM %4lu %4lu\n",
						name,
						state,
						[item[@"memoryMB"] unsignedLongLongValue],
						(unsigned long)[item[@"cpuCount"] unsignedIntegerValue],
						(unsigned long)[item[@"displays"] unsignedIntegerValue]]);
	}
	return 0;
}

static int VFLRunSimple(NSString *command, NSString *name) {
	NSError *error = nil;
	VFLClient *client = [VFLClient connectWithError:&error];
	if (client == nil) {
		VFLWriteError(VFLConnectFailure(error));
		return 1;
	}
	NSDictionary *response = [client sendRequestWithCommand:command vm:name error:&error];
	if (response == nil) {
		VFLWriteError(VFLConnectFailure(error));
		return 1;
	}
	if (![response[VFLKeyOk] boolValue]) {
		VFLWriteError([NSString stringWithFormat:@"vfl: %@", response[VFLKeyError] ?: @"命令失败"]);
		return 1;
	}
	NSString *state = response[VFLKeyState];
	if (state.length > 0) {
		VFLWriteString([NSString stringWithFormat:@"%@：%@\n", name, state]);
	}
	return 0;
}

#pragma mark - 控制台

static int VFLRunControl(NSString *name) {
	NSError *error = nil;
	VFLClient *client = [VFLClient connectWithError:&error];
	if (client == nil) {
		VFLWriteError(VFLConnectFailure(error));
		return 1;
	}

	// 事件线程要能把主线程从 select 里叫醒（虚拟机被关掉时）。
	int wake[2] = { -1, -1 };
	if (pipe(wake) != 0) {
		VFLWriteError(@"vfl: 无法创建唤醒管道");
		return 1;
	}
	int wakeReadFD = wake[0];
	int wakeWriteFD = wake[1];
	fcntl(wakeWriteFD, F_SETFL, O_NONBLOCK);

	__block volatile BOOL finished = NO;

	client.eventHandler = ^(NSDictionary *event) {
		NSString *kind = event[@"event"];
		if ([kind isEqualToString:VFLEventConsole]) {
			NSString *encoded = event[VFLKeyData];
			NSData *payload = encoded != nil
				? [[NSData alloc] initWithBase64EncodedString:encoded options:0] : nil;
			VFLWriteData(payload);
			return;
		}
		if ([kind isEqualToString:VFLEventState]) {
			NSString *state = event[VFLKeyState] ?: @"";
			NSString *message = event[VFLKeyMessage] ?: @"";
			VFLWriteString([NSString stringWithFormat:@"\r\n[vfl] %@%@%@\r\n",
							state, message.length > 0 ? @"：" : @"", message]);
			if ([state isEqualToString:VFLStateStopped] || [state isEqualToString:VFLStateError]) {
				finished = YES;
				char byte = 1;
				(void)write(wakeWriteFD, &byte, 1);
			}
		}
	};

	if (![client enterControlModeWithVM:name error:&error]) {
		VFLWriteError([NSString stringWithFormat:@"vfl: %@",
					   error.localizedDescription ?: @"无法进入控制台"]);
		return 1;
	}

	NSString *initialState = client.lastState;
	if (![initialState isEqualToString:VFLStateRunning] && ![initialState isEqualToString:VFLStateStarting]) {
		[client detach];
		[client close];
		VFLWriteError([NSString stringWithFormat:
					   @"vfl: %@ 当前状态是 %@，请先执行 vfl start %@",
					   name, initialState.length > 0 ? initialState : @"未知", name]);
		return 1;
	}
	if (!VFLEnterRawMode()) {
		[client detach];
		[client close];
		VFLWriteError(@"vfl: 无法把终端切到原始模式");
		return 1;
	}

	VFLWriteString([NSString stringWithFormat:
					@"[vfl] 已连接 %@，Ctrl-C 退出控制台（虚拟机继续运行）\r\n", name]);

	while (!finished) {
		fd_set readSet;
		FD_ZERO(&readSet);
		FD_SET(STDIN_FILENO, &readSet);
		FD_SET(wakeReadFD, &readSet);
		int maxFD = MAX(STDIN_FILENO, wakeReadFD) + 1;

		int ready = select(maxFD, &readSet, NULL, NULL, NULL);
		if (ready < 0) {
			if (errno == EINTR) {
				continue;
			}
			break;
		}
		if (FD_ISSET(wakeReadFD, &readSet)) {
			char drain[64];
			while (read(wakeReadFD, drain, sizeof(drain)) > 0) {
			}
		}
		if (finished) {
			break;
		}
		if (!FD_ISSET(STDIN_FILENO, &readSet)) {
			continue;
		}

		uint8_t buffer[1024];
		ssize_t count = read(STDIN_FILENO, buffer, sizeof(buffer));
		if (count <= 0) {
			break;
		}
		// Ctrl-C 只退出控制台，不发给客户机。
		ssize_t cut = -1;
		for (ssize_t index = 0; index < count; index++) {
			if (buffer[index] == 0x03) {
				cut = index;
				break;
			}
		}
		NSUInteger sendLength = cut >= 0 ? (NSUInteger)cut : (NSUInteger)count;
		if (sendLength > 0) {
			[client sendConsoleInput:[NSData dataWithBytes:buffer length:sendLength]];
		}
		if (cut >= 0) {
			break;
		}
	}

	[client detach];
	[client close];
	close(wake[0]);
	close(wake[1]);
	VFLRestoreTerminal();
	VFLWriteString(@"\r\n[vfl] 已退出控制台，虚拟机仍在运行。再次 control 会回到同一上下文。\r\n");
	return 0;
}

#pragma mark - 守护进程

/* iPhoneOS SDK 不带 libproc.h，但越狱运行时 libSystem 里有这两个符号。 */
extern int proc_listpids(uint32_t type, uint32_t typeinfo, void *buffer, int buffersize);
extern int proc_pidpath(int pid, void *buffer, uint32_t buffersize);
#define VFL_PROC_ALL_PIDS 1u
#define VFL_PROC_PIDPATHINFO_MAXSIZE 4096u

/// App 前台运行时由 App 内置 VFLServer 持有 socket：只有 App 进程内的
/// VZVirtualMachine 才能挂 VFLDisplayView 显示画面；独立 daemon 若抢锁，
/// App 会退化为客户端模式导致全屏黑屏。因此 daemon 检测 App 在运行时让位。
static BOOL VFLAppIsRunning(void) {
	int pids[1024];
	int n = proc_listpids(VFL_PROC_ALL_PIDS, 0, pids, sizeof(pids));
	if (n <= 0) return NO;
	char path[VFL_PROC_PIDPATHINFO_MAXSIZE];
	for (int i = 0; i < n / (int)sizeof(int); ++i) {
		if (pids[i] <= 0) continue;
		if (proc_pidpath(pids[i], path, sizeof(path)) <= 0) continue;
		// 匹配 .../VFL.app/VFL（不含 VFL.app/VirtualMachine.xpc/...）
		size_t len = strlen(path);
		const char *suffix = "VFL.app/VFL";
		size_t slen = strlen(suffix);   /* 11 */
		if (len >= slen && strcmp(path + len - slen, suffix) == 0) {
			return YES;
		}
	}
	return NO;
}

static int VFLRunDaemon(void) {
	// 客户端断开后 socket 写入会触发 SIGPIPE，守护进程不能因此死掉。
	signal(SIGPIPE, SIG_IGN);

	if (VFLAppIsRunning()) {
		fprintf(stderr, "vfl daemon: VFL App 正在运行，由 App 内置服务托管虚拟机（避免黑屏）\n");
		return 0;
	}

	VFLServer *server = [[VFLServer alloc] init];
	NSError *error = nil;
	if (![server startWithError:&error]) {
		if (error.code == VFLErrorCodeServerAlreadyRunning) {
			// App 已在进程内托管服务：不抢占 socket，安静退出交给 LaunchDaemon 节流重试。
			fprintf(stderr, "vfl daemon: %s（已有服务，跳过）\n",
					(error.localizedDescription ?: @"启动失败").UTF8String);
			return 0;
		}
		fprintf(stderr, "vfl daemon: %s\n", (error.localizedDescription ?: @"启动失败").UTF8String);
		return 1;
	}
	fprintf(stdout, "vfl daemon: 已监听 %s\n", VFLSocketPath().UTF8String);
	fflush(stdout);

	// Virtualization.framework 的回调依赖 RunLoop 存活。
	[[NSRunLoop currentRunLoop] run];
	[server stop];
	return 0;
}

int main(int argc, char *argv[]) {
	@autoreleasepool {
		signal(SIGPIPE, SIG_IGN);

		if (argc < 2) {
			VFLPrintUsage(stdout);
			return 0;
		}
		NSString *command = [NSString stringWithUTF8String:argv[1]];
		if ([command isEqualToString:@"daemon"]) {
			return VFLRunDaemon();
		}
		if ([command isEqualToString:VFLCommandList]) {
			return VFLRunList();
		}
		if ([command isEqualToString:VFLCommandInput]) {
			if (argc < 4) {
				fprintf(stderr, "vfl: input 需要虚拟机名称和 hex 字节串\n");
				return 2;
			}
			NSString *name = [NSString stringWithUTF8String:argv[2]];
			NSString *hex = [NSString stringWithUTF8String:argv[3]];
			return VFLRunInput(name, hex);
		}
		if ([command isEqualToString:@"patch-iso"]) {
			if (argc < 3) {
				fprintf(stderr, "vfl: patch-iso 需要虚拟机名称\n");
				return 2;
			}
			NSString *name = [NSString stringWithUTF8String:argv[2]];
			if (name.length == 0) {
				fprintf(stderr, "vfl: 虚拟机名称不能为空\n");
				return 2;
			}
			return VFLRunPatchISO(name);
		}
		if ([command isEqualToString:VFLCommandStart] || [command isEqualToString:VFLCommandControl]
			|| [command isEqualToString:@"shut"] || [command isEqualToString:VFLCommandKill]) {
			if (argc < 3) {
				fprintf(stderr, "vfl: %s 需要虚拟机名称\n", argv[1]);
				return 2;
			}
			NSString *name = [NSString stringWithUTF8String:argv[2]];
			// 空名字会让服务端拿 nil 当字典键（启动命令会崩），在 CLI 这边就拦住。
			if (name.length == 0) {
				fprintf(stderr, "vfl: 虚拟机名称不能为空\n");
				return 2;
			}
			if ([command isEqualToString:VFLCommandControl]) {
				return VFLRunControl(name);
			}
			NSString *serverCommand = [command isEqualToString:@"shut"] ? VFLCommandShutdown : command;
			return VFLRunSimple(serverCommand, name);
		}

		VFLPrintUsage(stderr);
		return 2;
	}
}
