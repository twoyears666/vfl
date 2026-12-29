// SPDX-License-Identifier: Apache-2.0
#import "VFLRendererManager.h"
#import "VFLVMDefinition.h"

NSString * const VFLRendererSourceOpenGL   = @"opengl";
NSString * const VFLRendererSourceOpenGLES = @"opengles";
NSString * const VFLRendererSourceVulkan   = @"vulkan";

NSString * const VFLRendererConverterNone     = @"none";
NSString * const VFLRendererConverterMoltenVK = @"moltenvk";
NSString * const VFLRendererConverterANGLE    = @"angle";

@implementation VFLRendererManager

+ (instancetype)sharedManager {
	static VFLRendererManager *shared = nil;
	static dispatch_once_t once;
	dispatch_once(&once, ^{ shared = [[VFLRendererManager alloc] init]; });
	return shared;
}

- (NSString *)directory {
	return [VFLDataDirectory() stringByAppendingPathComponent:@"renderers"];
}

- (NSArray<NSDictionary<NSString *, NSString *> *> *)renderers {
	NSFileManager *fm = NSFileManager.defaultManager;
	NSMutableArray *out = [NSMutableArray array];
	NSString *dir = self.directory;
	NSArray<NSString *> *names = [fm contentsOfDirectoryAtPath:dir error:NULL];
	for (NSString *name in names) {
		NSString *manifest = [dir stringByAppendingPathComponent:name];
		manifest = [manifest stringByAppendingPathComponent:@"renderer.json"];
		NSData *data = [NSData dataWithContentsOfFile:manifest];
		if (data.length == 0) continue;
		NSDictionary *dict = [NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
		if (![dict isKindOfClass:NSDictionary.class]) continue;
		NSMutableDictionary *m = [dict mutableCopy];
		m[@"path"] = [dir stringByAppendingPathComponent:name];
		[out addObject:m];
	}
	return out;
}

- (NSString *)activeRendererName {
	NSString *file = [self.directory stringByAppendingPathComponent:@"active"];
	NSString *s = [NSString stringWithContentsOfFile:file encoding:NSUTF8StringEncoding error:NULL];
	return s.length > 0 ? [s stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet] : nil;
}

- (void)setActiveRendererName:(NSString *)name {
	NSString *file = [self.directory stringByAppendingPathComponent:@"active"];
	if (name.length == 0) {
		[NSFileManager.defaultManager removeItemAtPath:file error:NULL];
		return;
	}
	[NSFileManager.defaultManager createDirectoryAtPath:self.directory
							withIntermediateDirectories:YES attributes:nil error:NULL];
	[name writeToFile:file atomically:YES encoding:NSUTF8StringEncoding error:NULL];
}

- (BOOL)importDylibAtURL:(NSURL *)url name:(NSString *)name sourceAPI:(NSString *)sourceAPI
			   converter:(NSString *)converter error:(NSError **)error {
	NSFileManager *fm = NSFileManager.defaultManager;
	NSString *file = url.path;
	if (file.length == 0 || ![fm fileExistsAtPath:file]) {
		if (error) *error = [NSError errorWithDomain:@"VFLRenderer" code:1
											userInfo:@{ NSLocalizedDescriptionKey: @"找不到所选 dylib 文件" }];
		return NO;
	}
	if (name.length == 0) name = [file.lastPathComponent stringByDeletingPathExtension];
	// 目录名：去掉路径分隔符与空白
	NSString *slug = [[name componentsSeparatedByCharactersInSet:
		[NSCharacterSet characterSetWithCharactersInString:@"/\\: "]] componentsJoinedByString:@"_"];
	if (slug.length == 0) slug = @"renderer";
	NSString *dir = [self.directory stringByAppendingPathComponent:slug];
	if (![fm createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:error]) return NO;
	NSString *dest = [dir stringByAppendingPathComponent:file.lastPathComponent];
	[fm removeItemAtPath:dest error:NULL];
	if (![fm copyItemAtPath:file toPath:dest error:error]) return NO;
	NSDictionary *manifest = @{
		@"name": name,
		@"file": file.lastPathComponent,
		@"source_api": sourceAPI ?: VFLRendererSourceOpenGL,
		@"converter": converter ?: VFLRendererConverterNone,
		@"target_api": @"metal",
	};
	NSData *data = [NSJSONSerialization dataWithJSONObject:manifest
												   options:NSJSONWritingPrettyPrinted error:NULL];
	NSString *manifestPath = [dir stringByAppendingPathComponent:@"renderer.json"];
	if (![data writeToFile:manifestPath atomically:YES]) {
		if (error) *error = [NSError errorWithDomain:@"VFLRenderer" code:2
											userInfo:@{ NSLocalizedDescriptionKey: @"写入 renderer.json 失败" }];
		return NO;
	}
	return YES;
}

- (BOOL)removeRendererNamed:(NSString *)name error:(NSError **)error {
	NSString *dir = [self.directory stringByAppendingPathComponent:name];
	if ([self.activeRendererName isEqualToString:name]) self.activeRendererName = nil;
	return [NSFileManager.defaultManager removeItemAtPath:dir error:error];
}

@end
