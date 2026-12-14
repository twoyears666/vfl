// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// VFL 在 Media 下的根目录，CLI 与 GUI 共用。
static NSString * const VFLDataRootPath = @"/var/mobile/Media/VFL";

/// hook 写死在 /tmp 的日志路径；VFLVirtualizationPrepare 会把它们符号链接到 Media 下。
static NSString * const VFLHookLogTmpPath = @"/tmp/vzxpchook.log";
static NSString * const VFLVMMHookLogTmpPath = @"/tmp/vmmhook.log";
static NSString * const VFLVMMStderrLogName = @"vmm.stderr.log";

/// 取 VFLDataRootPath 下的子目录。传 nil 返回根目录本身。
static inline NSString *VFLDataSubpath(NSString *_Nullable subdirectory) {
	return subdirectory.length > 0
		? [VFLDataRootPath stringByAppendingPathComponent:subdirectory]
		: VFLDataRootPath;
}

NS_ASSUME_NONNULL_END
