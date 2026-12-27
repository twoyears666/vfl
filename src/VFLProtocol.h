// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

// 协议字符串集中定义。全部用 static NSString * const，每个 TU 一份，
// 不需要新增 .m，也不改 Makefile。

#pragma mark - 命令名

static NSString * const VFLCommandList     = @"list";
static NSString * const VFLCommandStart    = @"start";
static NSString * const VFLCommandControl  = @"control";
static NSString * const VFLCommandShutdown = @"shutdown";
static NSString * const VFLCommandKill     = @"kill";
static NSString * const VFLCommandInput    = @"input";
static NSString * const VFLCommandDetach   = @"detach";
static NSString * const VFLCommandQuit      = @"quit";

#pragma mark - 事件名

static NSString * const VFLEventConsole = @"console";
static NSString * const VFLEventState   = @"state";
static NSString * const VFLEventStdin   = @"stdin";

#pragma mark - 状态字符串

static NSString * const VFLStateRunning  = @"running";
static NSString * const VFLStateStarting = @"starting";
static NSString * const VFLStateStopping = @"stopping";
static NSString * const VFLStateStopped  = @"stopped";
static NSString * const VFLStateError    = @"error";

#pragma mark - 响应 key

static NSString * const VFLKeyOk      = @"ok";
static NSString * const VFLKeyError   = @"error";
static NSString * const VFLKeyState   = @"state";
static NSString * const VFLKeyMessage = @"message";
static NSString * const VFLKeyData    = @"data";
static NSString * const VFLKeyVms     = @"vms";
static NSString * const VFLKeyBytes   = @"bytes";

#pragma mark - 请求 key

static NSString * const VFLKeyCmd = @"cmd";
static NSString * const VFLKeyVM  = @"vm";
/// 启动时按窗口像素尺寸设 scanout（GUI start 请求带过来，仅本次生效）。
static NSString * const VFLKeyDisplayWidth  = @"displayWidth";
static NSString * const VFLKeyDisplayHeight = @"displayHeight";
