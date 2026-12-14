// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 从 Linux 安装镜像的启动配置里解析出来的引导信息。
///
/// GRUB 的 grub.cfg、isolinux/syslinux 的 isolinux.cfg 都用同一套指令描述
/// “加载哪个内核、哪个 initrd、带什么参数”。按配置解析比按文件名猜可靠得多：
/// 同一个 ISO 里可能同时存在文本安装器（install.a64/initrd.gz）和图形安装器
/// （install.a64/gtk/initrd.gz），文件名扫描分不清哪个是配套的。
@interface VFLISOBootConfig : NSObject

/// ISO 内的内核路径，例如 /install.a64/vmlinuz。
@property (nonatomic, copy, readonly) NSString *kernelPath;
/// ISO 内的 initrd 路径，可能为 nil（有些镜像把 initramfs 编进内核）。
@property (nonatomic, copy, readonly, nullable) NSString *initrdPath;
/// 内核参数，已去掉 `quiet` 这类会抑制串口输出的项。
@property (nonatomic, copy, readonly) NSString *commandLine;

/// 解析一份 grub.cfg / isolinux.cfg / syslinux.cfg 的内容。
/// 解析不出内核时返回 nil。
+ (nullable instancetype)configWithData:(NSData *)data;

/// 解析一个配置文件；内核路径相对配置所在目录解析（isolinux 常写相对路径）。
/// basePrefix 形如 `/install.a64`，为空表示按 ISO 根目录解析。
+ (nullable instancetype)configWithData:(NSData *)data basePrefix:(nullable NSString *)basePrefix;

@end

NS_ASSUME_NONNULL_END
