// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 宿主机（iPad）性能数据，用于全屏控制台顶部状态栏。
@interface VFLHostStats : NSObject

/// 一行简洁状态：CPU 占用% · 内存 已用/总量 MB · 电池% · GPU · FPS。
/// gpu/fps 由画面层传入（VZ virtio-gpu 2D + framebuffer 刷新率）。
+ (NSString *)statusLineWithGPU:(nullable NSString *)gpu fps:(NSUInteger)fps;

@end

NS_ASSUME_NONNULL_END
