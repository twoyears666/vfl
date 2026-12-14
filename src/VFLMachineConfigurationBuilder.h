// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

#import "VFLError.h"
#import "VFLVMDefinition.h"
#import "VFLVirtualization.h"

NS_ASSUME_NONNULL_BEGIN

/// VFLMachineSession 与 builder 之间内部传递“底层的那个 NSError”用的 userInfo key。
/// 只有需要 detail 的失败路径（EFI 变量存储、磁盘打开）才会带；不会暴露给 startWithError 的调用方。
FOUNDATION_EXPORT NSString *const VFLConfigurationBuilderUnderlyingErrorKey;

/// 只做纯配置构造：CPU/内存、平台与机器标识、bootLoader、磁盘、网络、熵、显卡。
/// 串口管道与 attachment 由 session 创建（fd 归 session 所有），通过 serialPorts 传进来。
/// 失败时返回 nil 并通过 error 回填 VFLError.h 里的错误码与原文案。
@interface VFLMachineConfigurationBuilder : NSObject

+ (nullable VZVirtualMachineConfiguration *)configurationWithDefinition:(VFLVMDefinition *)definition
                                                           serialPorts:(NSArray *)serialPorts
                                                                 error:(NSError **)error;

@end

NS_ASSUME_NONNULL_END
