// SPDX-License-Identifier: Apache-2.0
#import "VFLSurfaceView.h"

#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#import <dlfcn.h>
#import <stdio.h>

typedef struct __IOSurface *IOSurfaceRef;
typedef uint32_t IOSurfaceID;
extern IOSurfaceRef IOSurfaceLookup(IOSurfaceID csid);

static NSString * const VFLDisplayJSON = @"/var/mobile/Media/VFL/run/display.json";

@interface VFLSurfaceView ()
@property (nonatomic, strong) id<MTLDevice> device;
@property (nonatomic, strong) id<MTLCommandQueue> queue;
@property (nonatomic, strong) id<MTLRenderPipelineState> pipeline;
@property (nonatomic, strong) id<MTLTexture> texture;
@property (nonatomic, assign) uint32_t lastSeq;
@property (nonatomic, assign) uint32_t texW, texH;
@property (nonatomic, strong) dispatch_source_t timer;
@end

@implementation VFLSurfaceView

+ (Class)layerClass { return CAMetalLayer.class; }

- (instancetype)initWithFrame:(CGRect)frame {
	self = [super initWithFrame:frame];
	if (self) {
		self.backgroundColor = UIColor.blackColor;
		self.opaque = YES;
		_device = MTLCreateSystemDefaultDevice();
		_queue = [self.device newCommandQueue];
		CAMetalLayer *layer = (CAMetalLayer *)self.layer;
		layer.device = self.device;
		layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
		layer.framebufferOnly = YES;
		layer.contentsScale = UIScreen.mainScreen.scale;
		[self buildPipeline];
	}
	return self;
}

- (void)buildPipeline {
	NSString *source =
		@"#include <metal_stdlib>\n"
		 "using namespace metal;\n"
		 "struct VOut { float4 pos [[position]]; float2 uv; };\n"
		 "vertex VOut vmain(uint vid [[vertex_id]], constant float4 &rect [[buffer(0)]]) {\n"
		 "  float2 p[4] = { float2(0,0), float2(1,0), float2(0,1), float2(1,1) };\n"
		 "  float2 t = p[vid];\n"
		 "  VOut o; o.pos = float4(rect.x + t.x * rect.z, rect.y + t.y * rect.w, 0, 1); o.uv = t; return o;\n"
		 "}\n"
		 "fragment float4 fmain(VOut in [[stage_in]], texture2d<float> tex [[texture(0)]]) {\n"
		 "  constexpr sampler s(coord::normalized, address::clamp_to_edge, filter::linear);\n"
		 "  return tex.sample(s, in.uv);\n"
		 "}\n";
	NSError *error = nil;
	id<MTLLibrary> library = [self.device newLibraryWithSource:source options:nil error:&error];
	if (library == nil) {
		NSLog(@"[VFL] surface shader 编译失败：%@", error);
		return;
	}
	MTLRenderPipelineDescriptor *desc = [MTLRenderPipelineDescriptor new];
	desc.vertexFunction = [library newFunctionWithName:@"vmain"];
	desc.fragmentFunction = [library newFunctionWithName:@"fmain"];
	desc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
	self.pipeline = [self.device newRenderPipelineStateWithDescriptor:desc error:&error];
	if (self.pipeline == nil) {
		NSLog(@"[VFL] surface pipeline 创建失败：%@", error);
	}
}

- (void)setRunning:(BOOL)running {
	if (_running == running) return;
	_running = running;
	if (!running) {
		if (_timer) { dispatch_source_cancel(_timer); _timer = nil; }
		return;
	}
	__weak typeof(self) weakSelf = self;
	_timer = dispatch_source_create(DISPATCH_SOURCE_TYPE_TIMER, 0, 0,
									dispatch_get_global_queue(QOS_CLASS_USER_INTERACTIVE, 0));
	dispatch_source_set_timer(_timer, DISPATCH_TIME_NOW, (uint64_t)(1.0 / 60.0 * NSEC_PER_SEC),
							  (uint64_t)(1.0 / 120.0 * NSEC_PER_SEC));
	dispatch_source_set_event_handler(_timer, ^{ [weakSelf tick]; });
	dispatch_resume(_timer);
}

- (void)tick {
	NSData *data = [NSData dataWithContentsOfFile:VFLDisplayJSON options:0 error:NULL];
	if (data.length == 0) return;
	NSString *text = [[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding];
	if (text == nil) return;
	unsigned int sid = 0, w = 0, h = 0, seq = 0;
	if (sscanf(text.UTF8String, "{\"id\":%u,\"w\":%u,\"h\":%u,\"seq\":%u}", &sid, &w, &h, &seq) != 4) return;
	if (seq == self.lastSeq || sid == 0 || w == 0 || h == 0) return;
	self.lastSeq = seq;
	IOSurfaceRef surface = IOSurfaceLookup((IOSurfaceID)sid);
	if (surface == NULL) return;
	MTLTextureDescriptor *td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
																				  width:w height:h mipmapped:NO];
	td.usage = MTLTextureUsageShaderRead;
	id<MTLTexture> texture = [self.device newTextureWithDescriptor:td iosurface:surface plane:0];
	CFRelease(surface);
	if (texture == nil) return;
	self.texture = texture;
	self.texW = w;
	self.texH = h;
	BOOL first = !_hasReceivedFrame;
	_hasReceivedFrame = YES;
	[self draw];
	if (first) {
		void (^cb)(void) = self.onFirstFrame;
		if (cb != nil) dispatch_async(dispatch_get_main_queue(), cb);
	}
}

- (void)layoutSubviews {
	[super layoutSubviews];
	CAMetalLayer *layer = (CAMetalLayer *)self.layer;
	CGFloat scale = self.window.screen.nativeScale > 0 ? self.window.screen.nativeScale : UIScreen.mainScreen.scale;
	layer.contentsScale = scale;
	layer.drawableSize = CGSizeMake(self.bounds.size.width * scale, self.bounds.size.height * scale);
}

- (void)draw {
	if (self.pipeline == nil || self.texture == nil) return;
	CAMetalLayer *layer = (CAMetalLayer *)self.layer;
	id<CAMetalDrawable> drawable = [layer nextDrawable];
	if (drawable == nil) return;
	CGSize ds = layer.drawableSize;
	if (ds.width < 1 || ds.height < 1) return;
	// 等比适配：计算内容在 drawable 中的像素矩形，再转成 NDC。
	CGFloat tw = self.texW, th = self.texH;
	CGFloat scale = MIN(ds.width / tw, ds.height / th);
	CGFloat cw = tw * scale, ch = th * scale;
	CGFloat ox = (ds.width - cw) / 2.0, oy = (ds.height - ch) / 2.0;
	float rect[4] = {
		(float)(ox / ds.width * 2.0 - 1.0),
		(float)(1.0 - oy / ds.height * 2.0),
		(float)(cw / ds.width * 2.0),
		(float)(-ch / ds.height * 2.0)
	};
	MTLRenderPassDescriptor *pass = [MTLRenderPassDescriptor renderPassDescriptor];
	pass.colorAttachments[0].texture = drawable.texture;
	pass.colorAttachments[0].loadAction = MTLLoadActionClear;
	pass.colorAttachments[0].clearColor = MTLClearColorMake(0, 0, 0, 1);
	pass.colorAttachments[0].storeAction = MTLStoreActionStore;
	id<MTLCommandBuffer> buffer = [self.queue commandBuffer];
	id<MTLRenderCommandEncoder> encoder = [buffer renderCommandEncoderWithDescriptor:pass];
	[encoder setRenderPipelineState:self.pipeline];
	[encoder setVertexBytes:rect length:sizeof(rect) atIndex:0];
	[encoder setFragmentTexture:self.texture atIndex:0];
	[encoder drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
	[encoder endEncoding];
	[buffer presentDrawable:drawable];
	[buffer commit];
}

- (void)dealloc {
	if (_timer) { dispatch_source_cancel(_timer); _timer = nil; }
}

@end
