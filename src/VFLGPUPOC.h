// SPDX-License-Identifier: Apache-2.0
// POC: host 侧 MoltenVK 加载验证（GPU 远程渲染地基）。
#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN
@interface VFLGPUPOC : NSObject
/// App 启动时调用：加载 MoltenVK，创建 Vulkan 实例，结果写日志。
+ (void)probeWithLabel:(nullable NSString *)label;
+ (void)probe;
@end
NS_ASSUME_NONNULL_END
