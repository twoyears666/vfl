// SPDX-License-Identifier: Apache-2.0
#import "VFLRendererImportViewController.h"
#import "VFLRendererManager.h"
#import "VFLUIKitFactory.h"
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

@interface VFLRendererImportViewController () <UIDocumentPickerDelegate>
@property (nonatomic, strong, nullable) NSURL *pickedURL;
@property (nonatomic, copy) NSString *sourceAPI;
@property (nonatomic, copy) NSString *converter;
@property (nonatomic, copy) NSString *rendererName;
@end

@implementation VFLRendererImportViewController

- (void)viewDidLoad {
	[super viewDidLoad];
	self.title = @"导入渲染器";
	self.tableView.rowHeight = 48.0;
	self.sourceAPI = VFLRendererSourceOpenGL;
	self.converter = VFLRendererConverterMoltenVK;
}

- (NSString *)sourceAPIName {
	if ([self.sourceAPI isEqualToString:VFLRendererSourceOpenGLES]) return @"OpenGL ES";
	if ([self.sourceAPI isEqualToString:VFLRendererSourceVulkan]) return @"Vulkan";
	return @"OpenGL";
}

- (NSString *)converterName {
	if ([self.converter isEqualToString:VFLRendererConverterNone]) return @"无";
	if ([self.converter isEqualToString:VFLRendererConverterANGLE]) return @"ANGLE";
	return @"MoltenVK";
}

- (NSArray<NSArray<NSArray<NSString *> *> *> *)rows {
	return @[
		@[
			@[ @"dylib 文件", self.pickedURL ? self.pickedURL.lastPathComponent : @"选择…" ],
			@[ @"名称", self.rendererName.length > 0 ? self.rendererName : @"（用文件名）" ],
		],
		@[
			@[ @"来源图形 API", [self sourceAPIName] ],
			@[ @"中间转换器", [self converterName] ],
			@[ @"结果 API", @"Metal（锁定）" ],
		],
		@[
			@[ @"导入", @"" ],
		],
	];
}

- (NSString *)tableView:(UITableView *)tableView titleForHeaderInSection:(NSInteger)section {
	switch (section) {
		case 0: return @"渲染器 dylib";
		case 1: return @"图形 API 管线";
		case 2: return @"";
		default: return @"";
	}
}

- (NSInteger)numberOfSectionsInTableView:(UITableView *)tableView {
	return 3;
}

- (NSInteger)tableView:(UITableView *)tableView numberOfRowsInSection:(NSInteger)section {
	return (NSInteger)[self rows][(NSUInteger)section].count;
}

- (UITableViewCell *)tableView:(UITableView *)tableView cellForRowAtIndexPath:(NSIndexPath *)indexPath {
	UITableViewCell *cell = [tableView dequeueReusableCellWithIdentifier:@"VFLRendererImportCell"];
	if (cell == nil) {
		cell = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleValue1
									  reuseIdentifier:@"VFLRendererImportCell"];
		cell.detailTextLabel.adjustsFontSizeToFitWidth = YES;
		cell.detailTextLabel.minimumScaleFactor = 0.7;
		cell.detailTextLabel.textColor = UIColor.secondaryLabelColor;
	}
	NSArray<NSString *> *row = [self rows][(NSUInteger)indexPath.section][(NSUInteger)indexPath.row];
	cell.textLabel.text = row[0];
	cell.detailTextLabel.text = row[1];
	BOOL selectable = ![row[0] isEqualToString:@"结果 API"];
	if ([row[0] isEqualToString:@"导入"]) {
		cell.textLabel.textColor = self.pickedURL ? UIColor.systemBlueColor : UIColor.tertiaryLabelColor;
	}
	cell.selectionStyle = selectable ? UITableViewCellSelectionStyleDefault : UITableViewCellSelectionStyleNone;
	return cell;
}

- (void)tableView:(UITableView *)tableView didSelectRowAtIndexPath:(NSIndexPath *)indexPath {
	[tableView deselectRowAtIndexPath:indexPath animated:YES];
	NSArray<NSString *> *row = [self rows][(NSUInteger)indexPath.section][(NSUInteger)indexPath.row];
	NSString *title = row[0];
	if ([title isEqualToString:@"dylib 文件"]) {
		[self chooseDylib];
	} else if ([title isEqualToString:@"名称"]) {
		[self editName];
	} else if ([title isEqualToString:@"来源图形 API"]) {
		[self chooseSourceAPI];
	} else if ([title isEqualToString:@"中间转换器"]) {
		[self chooseConverter];
	} else if ([title isEqualToString:@"导入"]) {
		[self doImport];
	}
}

- (void)chooseDylib {
	UIDocumentPickerViewController *picker = nil;
	if (@available(iOS 14.0, *)) {
		UTType *t = [UTType typeWithFilenameExtension:@"dylib"] ?: UTTypeData;
		picker = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ t ] asCopy:YES];
	}
	picker.delegate = self;
	picker.allowsMultipleSelection = NO;
	picker.modalPresentationStyle = UIModalPresentationFormSheet;
	[self presentViewController:picker animated:YES completion:nil];
}

- (void)documentPicker:(UIDocumentPickerViewController *)controller
	didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
	self.pickedURL = urls.firstObject;
	[self.tableView reloadData];
}

- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)controller {
}

- (void)editName {
	UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"渲染器名称"
		message:nil preferredStyle:UIAlertControllerStyleAlert];
	[alert addTextFieldWithConfigurationHandler:^(UITextField *tf) {
		tf.text = self.rendererName;
		tf.placeholder = @"例如 Mesa Zink";
	}];
	[alert addAction:[UIAlertAction actionWithTitle:@"确定" style:UIAlertActionStyleDefault
		handler:^(UIAlertAction *a) {
			self.rendererName = alert.textFields.firstObject.text ?: @"";
			[self.tableView reloadData];
		}]];
	[alert addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	[self presentViewController:alert animated:YES completion:nil];
}

- (void)chooseSourceAPI {
	NSArray<NSString *> *values = @[ VFLRendererSourceOpenGL, VFLRendererSourceOpenGLES, VFLRendererSourceVulkan ];
	NSArray<NSString *> *names = @[ @"OpenGL（桌面 GL）", @"OpenGL ES", @"Vulkan" ];
	UIAlertController *sheet = [UIAlertController alertControllerWithTitle:@"来源图形 API"
		message:@"这个 dylib 接收的图形 API（guest 发过来的调用类型）"
		preferredStyle:UIAlertControllerStyleActionSheet];
	for (NSUInteger i = 0; i < values.count; i++) {
		[sheet addAction:[UIAlertAction actionWithTitle:names[i] style:UIAlertActionStyleDefault
			handler:^(UIAlertAction *a) {
				self.sourceAPI = values[i];
				[self.tableView reloadData];
			}]];
	}
	[sheet addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	sheet.popoverPresentationController.sourceView = self.view;
	sheet.popoverPresentationController.sourceRect = self.view.bounds;
	[self presentViewController:sheet animated:YES completion:nil];
}

- (void)chooseConverter {
	NSArray<NSString *> *values = @[ VFLRendererConverterNone, VFLRendererConverterMoltenVK, VFLRendererConverterANGLE ];
	NSArray<NSString *> *names = @[ @"无（直接 Metal）", @"MoltenVK（Vulkan → Metal）", @"ANGLE（GLES → Metal）" ];
	UIAlertController *sheet = [UIAlertController alertControllerWithTitle:@"中间转换器"
		message:@"dylib 内部还要经过哪一层转换才能到 Metal"
		preferredStyle:UIAlertControllerStyleActionSheet];
	for (NSUInteger i = 0; i < values.count; i++) {
		[sheet addAction:[UIAlertAction actionWithTitle:names[i] style:UIAlertActionStyleDefault
			handler:^(UIAlertAction *a) {
				self.converter = values[i];
				[self.tableView reloadData];
			}]];
	}
	[sheet addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	sheet.popoverPresentationController.sourceView = self.view;
	sheet.popoverPresentationController.sourceRect = self.view.bounds;
	[self presentViewController:sheet animated:YES completion:nil];
}

- (void)doImport {
	if (self.pickedURL == nil) {
		[VFLUIKitFactory presentAlertOn:self title:@"还没有选 dylib" detail:@"请先选择渲染器 dylib 文件。"];
		return;
	}
	NSError *error = nil;
	NSString *name = self.rendererName.length > 0 ? self.rendererName : self.pickedURL.lastPathComponent;
	BOOL ok = [[VFLRendererManager sharedManager] importDylibAtURL:self.pickedURL
															 name:name
														sourceAPI:self.sourceAPI
														converter:self.converter
															error:&error];
	if (!ok) {
		[VFLUIKitFactory presentAlertOn:self title:@"导入失败" detail:error.localizedDescription ?: @"未知错误"];
		return;
	}
	[[VFLRendererManager sharedManager] setActiveRendererName:name];
	[VFLUIKitFactory presentAlertOn:self title:@"已导入"
		detail:[NSString stringWithFormat:@"%@ → %@ → Metal\n已设为当前渲染器。", [self sourceAPIName], [self converterName]]];
	[self.navigationController popViewControllerAnimated:YES];
}

@end
