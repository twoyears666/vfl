// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 twoyears666

#import "VFLCustomButtonsViewController.h"
#import "VFLCustomButtons.h"

@implementation VFLCustomButtonsViewController

- (void)viewDidLoad {
	[super viewDidLoad];
	self.title = @"自定义虚拟按钮";
	self.navigationItem.rightBarButtonItem = [[UIBarButtonItem alloc]
		initWithBarButtonSystemItem:UIBarButtonSystemItemAdd
		target:self action:@selector(addTapped)];
	self.tableView.editing = YES;
}

- (void)addTapped {
	NSArray<NSDictionary<NSString *, id> *> *presets = [VFLCustomButtons presets];
	UIAlertController *sheet = [UIAlertController alertControllerWithTitle:@"选择按键"
		message:nil preferredStyle:UIAlertControllerStyleActionSheet];
	for (NSDictionary<NSString *, id> *preset in presets) {
		[sheet addAction:[UIAlertAction actionWithTitle:preset[@"title"]
			style:UIAlertActionStyleDefault handler:^(UIAlertAction *action) {
				NSMutableArray *buttons = [[VFLCustomButtons buttons] mutableCopy];
				[buttons addObject:preset];
				[VFLCustomButtons setButtons:buttons];
				[self.tableView reloadData];
			}]];
	}
	[sheet addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
	sheet.popoverPresentationController.sourceView = self.view;
	sheet.popoverPresentationController.sourceRect = self.view.bounds;
	[self presentViewController:sheet animated:YES completion:nil];
}

#pragma mark - Table

- (NSInteger)numberOfSectionsInTableView:(UITableView *)tableView {
	return 1;
}

- (NSInteger)tableView:(UITableView *)tableView numberOfRowsInSection:(NSInteger)section {
	return (NSInteger)[VFLCustomButtons buttons].count;
}

- (UITableViewCell *)tableView:(UITableView *)tableView cellForRowAtIndexPath:(NSIndexPath *)indexPath {
	UITableViewCell *cell = [tableView dequeueReusableCellWithIdentifier:@"VFLUserButtonCell"];
	if (cell == nil) {
		cell = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleValue1
									  reuseIdentifier:@"VFLUserButtonCell"];
	}
	NSDictionary<NSString *, id> *button = [VFLCustomButtons buttons][(NSUInteger)indexPath.row];
	cell.textLabel.text = button[@"title"];
	cell.detailTextLabel.text = [NSString stringWithFormat:@"HID 0x%lx",
		(unsigned long)[button[@"usage"] unsignedIntegerValue]];
	return cell;
}

- (void)tableView:(UITableView *)tableView
	commitEditingStyle:(UITableViewCellEditingStyle)editingStyle
	 forRowAtIndexPath:(NSIndexPath *)indexPath {
	if (editingStyle != UITableViewCellEditingStyleDelete) return;
	NSMutableArray *buttons = [[VFLCustomButtons buttons] mutableCopy];
	[buttons removeObjectAtIndex:(NSUInteger)indexPath.row];
	[VFLCustomButtons setButtons:buttons];
	[tableView deleteRowsAtIndexPaths:@[ indexPath ] withRowAnimation:UITableViewRowAnimationAutomatic];
}

@end
