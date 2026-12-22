// SPDX-License-Identifier: Apache-2.0
// VFL vsock 桥接实现（运行时 API，无 VZ headers）。
#import "VFLVsockBridge.h"
#import <objc/runtime.h>
#import <objc/message.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <string.h>

static const uint32_t kVFLGpuVsockPort = 6666;

@interface VFLVsockBridge ()
- (void)bridgeVsockConnection:(id)connection;
@property (nonatomic, strong) id socketDevice;
@property (nonatomic, strong) id listener;
@property (nonatomic, copy) NSString *unixSocketPath;
@end

/* VZVirtioSocketListenerDelegate 的转发类 */
@interface VFLVsockListenerDelegate : NSObject
@property (nonatomic, weak) VFLVsockBridge *bridge;
@end

@implementation VFLVsockListenerDelegate
/* listener:shouldAcceptNewConnection:fromSocketDevice: */
- (BOOL)listener:(id)listener shouldAcceptNewConnection:(id)connection
  fromSocketDevice:(id)device {
    NSLog(@"[VFL vsock] accepted connection from guest: %@", connection);
    if (connection) {
        dispatch_async(dispatch_get_global_queue(QOS_CLASS_DEFAULT, 0), ^{
            [self.bridge bridgeVsockConnection:connection];
        });
    }
    return YES;
}
@end

@implementation VFLVsockBridge

- (instancetype)initWithSocketDevice:(id)socketDevice
                       unixSocketPath:(NSString *)unixSocketPath {
    self = [super init];
    if (self) {
        _socketDevice = socketDevice;
        _unixSocketPath = unixSocketPath;
    }
    return self;
}

- (void)start {
    Class listenerClass = NSClassFromString(@"VZVirtioSocketListener");
    if (!listenerClass || !self.socketDevice) {
        NSLog(@"[VFL vsock] no listener class or socket device");
        return;
    }
    id listener = [[listenerClass alloc] init];
    VFLVsockListenerDelegate *delegate = [[VFLVsockListenerDelegate alloc] init];
    delegate.bridge = self;
    objc_setAssociatedObject(listener, "vfl_delegate", delegate, OBJC_ASSOCIATION_RETAIN);
    // 用 NSInvocation 避免 -Warc-performSelector-leaks（CI -Werror）
    SEL setDelSel = NSSelectorFromString(@"setDelegate:");
    NSMethodSignature *delSig = [listener methodSignatureForSelector:setDelSel];
    if (delSig) {
        NSInvocation *delInv = [NSInvocation invocationWithMethodSignature:delSig];
        [delInv setSelector:setDelSel];
        [delInv setArgument:&delegate atIndex:2];
        [delInv invoke];
    }
    self.listener = listener;

    // setSocketListener:forPort: —— 用 objc_msgSend 直接调用（NSInvocation 对
    // 某些私有 API 的参数类型处理不可靠）。
    SEL setSel = NSSelectorFromString(@"setSocketListener:forPort:");
    if ([self.socketDevice respondsToSelector:setSel]) {
        ((void (*)(id, SEL, id, uint32_t))objc_msgSend)(self.socketDevice, setSel,
                                                       listener, kVFLGpuVsockPort);
        NSLog(@"[VFL vsock] setSocketListener(%u) called, device=%@, listener=%@",
              kVFLGpuVsockPort, self.socketDevice, listener);
    } else {
        NSLog(@"[VFL vsock] device does NOT respond to setSocketListener:forPort:");
    }
}

- (void)stop {
    SEL remSel = NSSelectorFromString(@"removeSocketListenerForPort:");
    if ([self.socketDevice respondsToSelector:remSel]) {
        NSMethodSignature *sig = [self.socketDevice methodSignatureForSelector:remSel];
        NSInvocation *inv = [NSInvocation invocationWithMethodSignature:sig];
        [inv setSelector:remSel];
        uint32_t port = kVFLGpuVsockPort;
        [inv setArgument:&port atIndex:2];
        [inv invoke];
    }
    self.listener = nil;
}

/* 把 vsock 连接桥接到 unix socket（VZVirtioSocketConnection 有 fileDescriptor） */
- (void)bridgeVsockConnection:(id)connection {
    if (!connection) return;
    int vsockFd = -1;
    /* VZVirtioSocketConnection 的 fileDescriptor 是私有 ivar/method，
     * respondsToSelector 可能返回 NO。用 KVC 读。 */
    @try {
        NSNumber *fdNum = [connection valueForKey:@"fileDescriptor"];
        if (fdNum) vsockFd = [fdNum intValue];
    } @catch (NSException *e) {
        NSLog(@"[VFL vsock] KVC fileDescriptor failed: %@", e);
    }
    if (vsockFd < 0) {
        /* fallback: 直接调 selector */
        SEL fdSel = NSSelectorFromString(@"fileDescriptor");
        if ([connection respondsToSelector:fdSel]) {
            NSMethodSignature *sig = [connection methodSignatureForSelector:fdSel];
            NSInvocation *inv = [NSInvocation invocationWithMethodSignature:sig];
            [inv setSelector:fdSel];
            [inv invoke];
            [inv getReturnValue:&vsockFd];
        }
    }
    NSLog(@"[VFL vsock] bridge fd=%d", vsockFd);
    if (vsockFd < 0) return;

    /* 连 unix socket */
    int unixFd = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strlcpy(addr.sun_path, self.unixSocketPath.UTF8String, sizeof(addr.sun_path));
    if (connect(unixFd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        close(vsockFd); close(unixFd); return;
    }
    /* 双向转发（简单 select 循环） */
    fd_set readfds;
    char buf[65536];
    int maxfd = (vsockFd > unixFd ? vsockFd : unixFd) + 1;
    while (1) {
        FD_ZERO(&readfds);
        FD_SET(vsockFd, &readfds);
        FD_SET(unixFd, &readfds);
        if (select(maxfd, &readfds, NULL, NULL, NULL) < 0) break;
        if (FD_ISSET(vsockFd, &readfds)) {
            ssize_t n = read(vsockFd, buf, sizeof(buf));
            if (n <= 0) break;
            ssize_t off = 0;
            while (off < n) off += write(unixFd, buf + off, n - off);
        }
        if (FD_ISSET(unixFd, &readfds)) {
            ssize_t n = read(unixFd, buf, sizeof(buf));
            if (n <= 0) break;
            ssize_t off = 0;
            while (off < n) off += write(vsockFd, buf + off, n - off);
        }
    }
    close(vsockFd);
    close(unixFd);
}
@end
