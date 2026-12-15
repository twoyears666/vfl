// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 从 ISO9660 安装镜像里找内核与 initrd，抽到本地目录。
/// 支持常见 Linux 发行版的目录布局：casper / live / isolinux / boot / images/pxeboot。
@interface VFLISOExtractor : NSObject

/// 成功时 kernelPath / initrdPath 至少返回内核路径；initrd 可能没有。
/// commandLine 返回镜像启动配置里写的内核参数（已去掉 quiet 等静默项）；
/// 传 NULL 表示不需要。优先按镜像自带的 grub.cfg / isolinux.cfg 解析，
/// 解析不出再回退到按文件名扫描。
/// 同时抽出文本安装器与图形安装器的 initrd：镜像里两套都在，由调用方按
/// 运行环境（App 有画面视图 / CLI 只有串口）决定用哪一套。
/// initrd 是文本安装器，graphicalInitrd 是图形安装器（GTK）；没有就返回 nil。
+ (BOOL)extractBootFilesFromISOAtPath:(NSString *)isoPath
						intoDirectory:(NSString *)directory
							   kernel:(NSString *_Nullable *_Nullable)kernelPath
							   initrd:(NSString *_Nullable *_Nullable)initrdPath
					graphicalInitrd:(NSString *_Nullable *_Nullable)graphicalInitrdPath
						  commandLine:(NSString *_Nullable *_Nullable)commandLine
								error:(NSError **)error;

/// 把 ISO 的默认 EFI 启动项（/EFI/BOOT/BOOTAA64.EFI）的目录项改指向
/// GRUBAA64.EFI，生成一份新镜像。用于绕过 shim 的 MOK 变量处理。
/// 原镜像不动；找不到两个启动文件、越界或写入失败时返回 NO。
+ (BOOL)patchGRUBBootEntryInISOAtPath:(NSString *)isoPath
							   toPath:(NSString *)destinationPath
								error:(NSError **)error;

@end

NS_ASSUME_NONNULL_END
