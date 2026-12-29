// SPDX-License-Identifier: Apache-2.0
// 渲染器包管理：用户在 App 里手动导入 dylib，声明它的图形 API 管线
// （来源 API → 中间转换器 → Metal）。包放在 /var/mobile/Media/VFL/renderers/。
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

extern NSString * const VFLRendererSourceOpenGL;
extern NSString * const VFLRendererSourceOpenGLES;
extern NSString * const VFLRendererSourceVulkan;

extern NSString * const VFLRendererConverterNone;
extern NSString * const VFLRendererConverterMoltenVK;
extern NSString * const VFLRendererConverterANGLE;

@interface VFLRendererManager : NSObject

+ (instancetype)sharedManager;

/// 渲染器包目录：/var/mobile/Media/VFL/renderers
@property (nonatomic, readonly, copy) NSString *directory;

/// 已导入的渲染器（每个是 renderer.json 的内容 + "path" 键）
- (NSArray<NSDictionary<NSString *, NSString *> *> *)renderers;

/// 当前激活的渲染器名（空 = 用 VFL 内置 ANGLE）
@property (nonatomic, copy, nullable) NSString *activeRendererName;

/// 导入一个 dylib 为渲染器包。name 为空时用文件名去扩展名。
- (BOOL)importDylibAtURL:(NSURL *)url
                    name:(nullable NSString *)name
               sourceAPI:(NSString *)sourceAPI
               converter:(NSString *)converter
                   error:(NSError **)error;

/// 删除一个渲染器包
- (BOOL)removeRendererNamed:(NSString *)name error:(NSError **)error;

@end

NS_ASSUME_NONNULL_END
