// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLHostStats.h"

#import <mach/mach.h>
#import <mach/mach_host.h>
#import <sys/sysctl.h>
#import <objc/message.h>
#import <UIKit/UIKit.h>

@implementation VFLHostStats

/// CPU 占用：两次 host_statistics 采样的差值。
+ (double)cpuUsage {
	static mach_msg_type_number_t lastCount = 0;
	static natural_t lastUser = 0, lastSystem = 0, lastIdle = 0;
	host_cpu_load_info_data_t info;
	mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;
	if (host_statistics(mach_host_self(), HOST_CPU_LOAD_INFO,
						(host_info_t)&info, &count) != KERN_SUCCESS) {
		return -1;
	}
	natural_t user = info.cpu_ticks[CPU_STATE_USER] + info.cpu_ticks[CPU_STATE_NICE];
	natural_t system = info.cpu_ticks[CPU_STATE_SYSTEM];
	natural_t idle = info.cpu_ticks[CPU_STATE_IDLE];
	double usage = -1;
	if (lastCount > 0) {
		natural_t totalDelta = (user - lastUser) + (system - lastSystem) + (idle - lastIdle);
		if (totalDelta > 0) {
			usage = 100.0 * (double)((user - lastUser) + (system - lastSystem)) / totalDelta;
		}
	}
	lastUser = user; lastSystem = system; lastIdle = idle; lastCount = count;
	return usage;
}

+ (NSString *)statusLineWithGPU:(NSString *)gpu fps:(NSUInteger)fps {
	NSMutableArray<NSString *> *parts = [NSMutableArray array];
	double cpu = [self cpuUsage];
	if (cpu >= 0) {
		[parts addObject:[NSString stringWithFormat:@"CPU %.0f%%", cpu]];
	}
	// 内存：已用物理页（页大小 16KB on iOS）
	vm_statistics_data_t vm;
	mach_msg_type_number_t count = HOST_VM_INFO_COUNT;
	if (host_statistics(mach_host_self(), HOST_VM_INFO, (host_info_t)&vm, &count) == KERN_SUCCESS) {
		vm_size_t pageSize = vm_page_size;
		unsigned long long used = (unsigned long long)(vm.active_count + vm.inactive_count
			+ vm.wire_count) * pageSize / (1024ULL * 1024ULL);
		unsigned long long total = NSProcessInfo.processInfo.physicalMemory / (1024ULL * 1024ULL);
		[parts addObject:[NSString stringWithFormat:@"MEM %llu/%lluM", used, total]];
	}
	// 电池
	UIDevice *device = UIDevice.currentDevice;
	device.batteryMonitoringEnabled = YES;
	float battery = device.batteryLevel;
	if (battery >= 0) {
		[parts addObject:[NSString stringWithFormat:@"BAT %.0f%%", battery * 100.0f]];
	}
	// 温度（iOS 私有 API，取不到就跳过）
	NSString *thermal = nil;
	if ([device respondsToSelector:NSSelectorFromString(@"thermalState")]) {
		NSInteger state = (NSInteger)((NSInteger (*)(id, SEL))objc_msgSend)(
			device, NSSelectorFromString(@"thermalState"));
		thermal = @[ @"正常", @"轻度", @"中度", @"严重" ][(NSUInteger)MIN(MAX(state, 0), 3)];
	}
	if (gpu.length > 0) {
		[parts addObject:[NSString stringWithFormat:@"GPU %@", gpu]];
	}
	if (fps > 0) {
		[parts addObject:[NSString stringWithFormat:@"FPS %lu", (unsigned long)fps]];
	}
	if (thermal.length > 0) {
		[parts addObject:[NSString stringWithFormat:@"温度 %@", thermal]];
	}
	return [parts componentsJoinedByString:@"  ·  "];
}

@end
