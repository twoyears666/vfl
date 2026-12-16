// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

#import "VFLMachineSession.h"

NS_ASSUME_NONNULL_BEGIN

/// App 内的 VFLServer。VZ 的画面视图必须和 VZVirtualMachine 同进程，
/// 所以 GUI 启动时把服务端拉进 App；CLI 仍然通过同一个 socket 连进来。
/// 如果 socket 被独立 daemon 占用，这里的启动会失败，GUI 自动退回串口模式。
@interface VFLHostService : NSObject

@property (class, nonatomic, readonly) VFLHostService *shared;

@property (nonatomic, readonly) BOOL hosting;
/// 启动失败的原因（成功时为 nil）。
@property (nonatomic, copy, readonly, nullable) NSString *diagnostic;

- (void)start;
- (nullable VFLMachineSession *)sessionNamed:(NSString *)name;

/// 画面视图必须在 VZVirtualMachine start 之前建好并 setFramebuffer:
/// （VMM 的帧更新处理器在那时安装），所以这里在机器创建时先建一份，
/// 控制台页面打开时直接复用。
- (nullable id)displayViewForVMNamed:(NSString *)name;

/// 图形安装器用的 HID 输入（键盘/鼠标），与画面视图一起提前建好。
- (nullable id)hidInputForVMNamed:(NSString *)name;

@end

NS_ASSUME_NONNULL_END
