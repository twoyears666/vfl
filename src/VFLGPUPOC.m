// SPDX-License-Identifier: Apache-2.0
// POC: 验证 VFL App 能加载 MoltenVK 并创建 Vulkan 实例（host Metal 渲染地基）。
#import "VFLGPUPOC.h"
#import <dlfcn.h>
#import <stdlib.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

typedef int VkResult;
typedef void *VkInstance;
typedef struct { int sType; const void *pNext; const char *pApplicationName; int applicationVersion; const char *pEngineName; int engineVersion; int apiVersion; } VkApplicationInfo;
typedef struct { int sType; const void *pNext; unsigned flags; const VkApplicationInfo *pApplicationInfo; unsigned enabledLayerCount; const char *const*ppEnabledLayerNames; unsigned enabledExtensionCount; const char *const*ppEnabledExtensionNames; } VkInstanceCreateInfo;
typedef struct { char extensionName[256]; unsigned specVersion; } VkExtensionProperties;

@implementation VFLGPUPOC

+ (void)probe {
	[self probeWithLabel:@"default"];
}

+ (void)probeWithLabel:(NSString *)label {
	NSLog(@"[VFL GPU-POC] === probe label=%@ ===", label);
	// 把 MoltenVK 日志拉到最详细（开发者要的日志导出）。
	setenv("MVK_CONFIG_LOG_LEVEL", "6", 1);
	setenv("MVK_CONFIG_DEBUG", "1", 1);
	// VMOI 启动 VM 前设置的 Metal/PVG 环境变量——可能是 deb App 拿到 Metal 的关键。
	setenv("PVG_METALLIB_FALLBACK", "1", 1);
	setenv("VZ_METAL_BC_SUPPORT", "1", 1);
	setenv("VZ_GUEST_RUNTIME_POLICY", "1", 1);
	// 诊断 Metal 设备：两种取法都试。
	id<MTLDevice> device = MTLCreateSystemDefaultDevice();
	NSLog(@"[VFL GPU-POC] Metal default device(link)=%@", device ? device.name : @"(nil)");
	// 对照：运行时 dlopen 系统 Metal，直接 dlsym 调用（绕过链接期旧 stub）。
	void *metalHandle = dlopen("/System/Library/Frameworks/Metal.framework/Metal", RTLD_NOW);
	NSLog(@"[VFL GPU-POC] dlopen system Metal=%p err=%s", metalHandle, dlerror());
	if (metalHandle != NULL) {
		id<MTLDevice> (*createDev)(void) = (id<MTLDevice> (*)(void))dlsym(metalHandle, "MTLCreateSystemDefaultDevice");
		if (createDev != NULL) {
			id<MTLDevice> d2 = createDev();
			NSLog(@"[VFL GPU-POC] Metal default device(dlsym)=%@", d2 ? d2.name : @"(nil)");
			if (device == nil && d2 != nil) device = d2;
		} else {
			NSLog(@"[VFL GPU-POC] dlsym MTLCreateSystemDefaultDevice FAILED: %s", dlerror());
		}
	}
	NSArray<id<MTLDevice>> * (*copyAllDevices)(void) =
		(NSArray<id<MTLDevice>> * (*)(void))dlsym(RTLD_DEFAULT, "MTLCopyAllDevices");
	NSArray<id<MTLDevice>> *allDevices = copyAllDevices != NULL ? copyAllDevices() : @[];
	NSLog(@"[VFL GPU-POC] Metal all devices count=%lu", (unsigned long)allDevices.count);
	// CAMetalLayer 间接验证：它初始化时会内部拿 Metal 设备。
	CAMetalLayer *testLayer = [CAMetalLayer layer];
	id<MTLDevice> layerDevice = testLayer.device;
	NSLog(@"[VFL GPU-POC] CAMetalLayer device=%@", layerDevice ? layerDevice.name : @"(nil)");
	for (id<MTLDevice> dev in allDevices) {
		NSLog(@"[VFL GPU-POC] Metal device=%@", dev.name);
	}
	// 尝试用私有 API 拿设备（Air2 可能用了这种方式）。
	if (device == nil && allDevices.count > 0) {
		device = allDevices.firstObject;
		NSLog(@"[VFL GPU-POC] fallback to first device=%@", device.name);
	}
	// dylib 由 CI 下载放进 App bundle 的 Frameworks/MoltenVK.framework/MoltenVK。
	NSString *path = [NSBundle.mainBundle pathForResource:@"MoltenVK"
											   ofType:nil
										  inDirectory:@"Frameworks/MoltenVK.framework"];
	if (path.length == 0) {
		path = [NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:@"Frameworks/MoltenVK.framework/MoltenVK"];
	}
	NSLog(@"[VFL GPU-POC] MoltenVK path=%@", path);
	void *handle = dlopen(path.UTF8String, RTLD_NOW);
	if (handle == NULL) {
		NSLog(@"[VFL GPU-POC] dlopen FAILED: %s", dlerror());
		return;
	}
	NSLog(@"[VFL GPU-POC] dlopen OK handle=%p", handle);
	VkResult (*createInstance)(const VkInstanceCreateInfo *, void *, VkInstance *) =
		(VkResult (*)(const VkInstanceCreateInfo *, void *, VkInstance *))dlsym(handle, "vkCreateInstance");
	if (createInstance == NULL) {
		NSLog(@"[VFL GPU-POC] dlsym vkCreateInstance FAILED: %s", dlerror());
		return;
	}
	// 诊断：列出 MoltenVK 支持的 instance 扩展。
	VkResult (*enumExt)(const char *, unsigned *, void *) =
		(VkResult (*)(const char *, unsigned *, void *))dlsym(handle, "vkEnumerateInstanceExtensionProperties");
	if (enumExt != NULL) {
		unsigned count = 0;
		enumExt(NULL, &count, NULL);
		NSLog(@"[VFL GPU-POC] instance extensions count=%u", count);
		VkExtensionProperties props[64] = {0};
		if (count > 64) count = 64;
		enumExt(NULL, &count, props);
		for (unsigned i = 0; i < count; i++) {
			NSLog(@"[VFL GPU-POC] ext[%u]=%s", i, props[i].extensionName);
		}
	}
	// iOS 上 MoltenVK 必须启用 surface 扩展，否则 -9 (incompatible driver)。
	// 依次尝试多种配置，找出 MoltenVK 能接受的组合。
	const char *extSets[][4] = {
		{ "VK_KHR_surface", "VK_MVK_ios_surface", NULL, NULL },
		{ "VK_KHR_surface", "VK_EXT_metal_surface", NULL, NULL },
		{ "VK_MVK_ios_surface", NULL, NULL, NULL },
		{ "VK_KHR_surface", NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL },
	};
	unsigned apiVersions[] = { 0, (1 << 22) };
	for (unsigned v = 0; v < 2; v++) {
		for (unsigned e = 0; e < 5; e++) {
			unsigned extCount = 0;
			while (extSets[e][extCount] != NULL) extCount++;
			VkApplicationInfo app = {0};
			app.sType = 0;
			app.pApplicationName = "VFL-GPU-POC";
			app.apiVersion = apiVersions[v];
			VkInstanceCreateInfo info = {0};
			info.sType = 1;
			info.pApplicationInfo = &app;
			info.enabledExtensionCount = extCount;
			info.ppEnabledExtensionNames = extCount > 0 ? extSets[e] : NULL;
			VkInstance instance = NULL;
			VkResult result = createInstance(&info, NULL, &instance);
			NSLog(@"[VFL GPU-POC] try api=%u ext=%u result=%d instance=%p",
				  apiVersions[v], e, result, instance);
			if (result == 0) {
				NSLog(@"[VFL GPU-POC] SUCCESS api=%u ext=%u", apiVersions[v], e);
				return;
			}
		}
	}
}

@end
