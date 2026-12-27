// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 统一错误域；历史值保持 @"vfl"，兼容已有调用方。
FOUNDATION_EXPORT NSString *const VFLErrorDomain;

/// 全部错误码。按命名空间分组，数值沿用历史定义。
/// 不同命名空间存在历史数值碰撞（20、21），C enum 允许重复值；
/// 仅按 code 判断时必须同时结合 domain / 上下文，不能只看数字。
typedef NS_ERROR_ENUM(VFLErrorDomain, VFLErrorCode) {
	// VMDefinition / ISO 域（1～4）
	VFLErrorCodeInvalidVMName      = 1,
	VFLErrorCodeDefinitionNotFound = 2,
	VFLErrorCodeSaveFailed         = 3,
	VFLErrorCodeISOParseFailed     = 4,

	// VFLMachineSession 域（10～21）
	VFLErrorCodeVirtualizationUnavailable = 10,
	VFLErrorCodeKernelMissing             = 11,
	VFLErrorCodeSerialPipeFailed          = 12,
	VFLErrorCodeEFIClassesMissing         = 13,
	VFLErrorCodeEFIVariableStoreFailed    = 14,
	VFLErrorCodeInvalidResourceLimit      = 15,
	VFLErrorCodePlatformConfigFailed       = 16,
	VFLErrorCodeMachineIdentifierFailed   = 17,
	VFLErrorCodeROMFailed                 = 18,
	VFLErrorCodeDiskOpenFailed            = 19,
	VFLErrorCodeValidationFailed          = 20,
	VFLErrorCodeVMStartFailed             = 21,

	// VFLServer 域（20～23）。20/21 与 MachineSession 域历史碰撞，
	// 保留原数值以兼容；使用不同枚举名区分。
	VFLErrorCodeServerDefinitionNotFound = 20,  // 历史与 ValidationFailed 同值。
	VFLErrorCodeServerSocketCreateFailed = 21,  // 历史与 VMStartFailed 同值。
	VFLErrorCodeServerBindFailed         = 22,
	VFLErrorCodeServerListenFailed       = 23,
	VFLErrorCodeServerAlreadyRunning     = 24,  // 另一个 VFL 服务已持有 socket 锁。

	// VFLClient 域（30～37）
	VFLErrorCodeConnectFailed      = 30,  // 创建 socket 失败。
	VFLErrorCodeConnectFailedAlt   = 31,  // connect() 失败。
	VFLErrorCodeConnectionClosed   = 32,  // 服务端关闭连接。
	VFLErrorCodeSendFailed         = 33,
	VFLErrorCodeControlFailed      = 34,
	VFLErrorCodeSocketOptionFailed = 35,  // 设置 SO_RCVTIMEO 失败。
	VFLErrorCodeReadTimeout        = 36,
	VFLErrorCodeWriteFailed        = 37,  // 设置 SO_SNDTIMEO 失败。
};

/// 便捷构造：userInfo 只放 NSLocalizedDescriptionKey。
/// 实现放在头文件里（static inline），避免新增 .m 与改动 Makefile。
NS_FORMAT_FUNCTION(2, 3)
static inline NSError *VFLError(VFLErrorCode code, NSString *format, ...) {
	va_list arguments;
	va_start(arguments, format);
	NSString *description = [[NSString alloc] initWithFormat:format arguments:arguments];
	va_end(arguments);
	return [NSError errorWithDomain:VFLErrorDomain code:code
	                          userInfo:@{ NSLocalizedDescriptionKey: description }];
}

NS_ASSUME_NONNULL_END
