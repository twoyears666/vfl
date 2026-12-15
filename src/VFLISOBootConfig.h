// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 一个可引导的安装器条目（grub.cfg 里的一个 menuentry，或 isolinux.cfg 的一组配置）。
@interface VFLISOBootEntry : NSObject

/// 菜单标题，例如 “Graphical install” / “Install”。
@property (nonatomic, copy, readonly) NSString *title;
/// ISO 内的内核路径。
@property (nonatomic, copy, readonly) NSString *kernelPath;
/// ISO 内的 initrd 路径，可能为 nil。
@property (nonatomic, copy, readonly, nullable) NSString *initrdPath;
/// 内核参数（已去掉 quiet 等静默项）。
@property (nonatomic, copy, readonly) NSString *commandLine;
/// 图形安装器：标题带 graphical，或 initrd 走 gtk 目录。
@property (nonatomic, assign, readonly) BOOL graphical;

@end

/// 从 Linux 安装镜像的启动配置里解析出来的引导信息。
///
/// GRUB 的 grub.cfg、isolinux/syslinux 的 isolinux.cfg 都用同一套指令描述
/// “加载哪个内核、哪个 initrd、带什么参数”。按配置解析比按文件名猜可靠得多：
/// 同一个 ISO 里可能同时存在文本安装器（install.a64/initrd.gz）和图形安装器
/// （install.a64/gtk/initrd.gz），文件名扫描分不清哪个是配套的。
@interface VFLISOBootConfig : NSObject

/// 解析出的所有条目，按配置文件里的顺序排列。
@property (nonatomic, copy, readonly) NSArray<VFLISOBootEntry *> *entries;

/// 第一个条目（向后兼容旧调用方）。
@property (nonatomic, copy, readonly, nullable) VFLISOBootEntry *primary;

/// 解析一份 grub.cfg / isolinux.cfg / syslinux.cfg 的内容。
+ (nullable instancetype)configWithData:(NSData *)data;

/// 解析一个配置文件；内核路径相对配置所在目录解析（isolinux 常写相对路径）。
/// basePrefix 形如 `/install.a64`，为空表示按 ISO 根目录解析。
+ (nullable instancetype)configWithData:(NSData *)data basePrefix:(nullable NSString *)basePrefix;

/// 在解析出的条目里挑一个：graphical 为 YES 优先图形安装器，否则优先文本安装器。
/// 找不到对应类型时回退到第一个条目。
- (nullable VFLISOBootEntry *)entryForGraphical:(BOOL)graphical;

@end

NS_ASSUME_NONNULL_END
