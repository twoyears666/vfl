// SPDX-License-Identifier: Apache-2.0
// POC: 验证 VFL App 能加载 MoltenVK 并创建 Vulkan 实例（host Metal 渲染地基）。
#import "VFLGPUPOC.h"
#import <dlfcn.h>

typedef int VkResult;
typedef void *VkInstance;
typedef struct { int sType; const void *pNext; const char *pApplicationName; int applicationVersion; const char *pEngineName; int engineVersion; int apiVersion; } VkApplicationInfo;
typedef struct { int sType; const void *pNext; const VkApplicationInfo *pApplicationInfo; unsigned enabledLayerCount; const char *const*ppEnabledLayerNames; unsigned enabledExtensionCount; const char *const*ppEnabledExtensionNames; } VkInstanceCreateInfo;

@implementation VFLGPUPOC

+ (void)probe {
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
	VkApplicationInfo app = {0};
	app.sType = 0; // VK_STRUCTURE_TYPE_APPLICATION_INFO
	app.pApplicationName = "VFL-GPU-POC";
	app.apiVersion = (1 << 22); // Vulkan 1.0
	VkInstanceCreateInfo info = {0};
	info.sType = 1; // VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO
	info.pApplicationInfo = &app;
	VkInstance instance = NULL;
	VkResult result = createInstance(&info, NULL, &instance);
	NSLog(@"[VFL GPU-POC] vkCreateInstance result=%d instance=%p (0=success)", result, instance);
}

@end
