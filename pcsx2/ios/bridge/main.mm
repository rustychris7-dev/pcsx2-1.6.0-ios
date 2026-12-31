#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <CoreGraphics/CoreGraphics.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include <stdint.h>
#include "pcsx2_ios_bridge.h"

static uint16_t g_ios_pad_mask = 0;
enum PS2PadBit : uint16_t { PAD_SELECT=1<<0, PAD_L3=1<<1, PAD_R3=1<<2, PAD_START=1<<3, PAD_UP=1<<4, PAD_RIGHT=1<<5, PAD_DOWN=1<<6, PAD_LEFT=1<<7, PAD_L2=1<<8, PAD_R2=1<<9, PAD_L1=1<<10, PAD_R1=1<<11, PAD_TRIANGLE=1<<12, PAD_CIRCLE=1<<13, PAD_CROSS=1<<14, PAD_SQUARE=1<<15 };

@interface PCSX2ViewController : UIViewController
@property (nonatomic, strong) UIImageView *screenView;
@property (nonatomic, strong) CADisplayLink *displayLink;
@property (nonatomic, strong) UILabel *statusLabel;
@property (nonatomic, strong) UIView *controlsOverlay;
@property (nonatomic, assign) BOOL pickingBIOS;
@property (nonatomic, copy) NSString *biosDir;
@property (nonatomic, copy) NSString *isoDir;
@end

@implementation PCSX2ViewController
- (void)viewDidLoad {
[super viewDidLoad];
self.view.backgroundColor = [UIColor blackColor];
self.screenView = [[UIImageView alloc] initWithFrame:self.view.bounds];
self.screenView.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
self.screenView.contentMode = UIViewContentModeScaleAspectFit;
[self.view addSubview:self.screenView];
NSString *docs = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
self.biosDir = [docs stringByAppendingPathComponent:@"bios"];
self.isoDir = [docs stringByAppendingPathComponent:@"isos"];
NSString *cfgDir = [docs stringByAppendingPathComponent:@"inis"];
NSFileManager *fm = [NSFileManager defaultManager];
[fm createDirectoryAtPath:self.biosDir withIntermediateDirectories:YES attributes:nil error:nil];
[fm createDirectoryAtPath:self.isoDir withIntermediateDirectories:YES attributes:nil error:nil];
[fm createDirectoryAtPath:cfgDir withIntermediateDirectories:YES attributes:nil error:nil];
pcsx2_ios_init(self.biosDir.UTF8String, cfgDir.UTF8String);
[self setupTopBar]; [self setupTouchControls];
self.displayLink = [CADisplayLink displayLinkWithTarget:self selector:@selector(stepFrame)];
[self.displayLink addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
}
- (void)setupTopBar {
UIView *bar = [[UIView alloc] init]; bar.translatesAutoresizingMaskIntoConstraints = NO; bar.backgroundColor = [[UIColor blackColor] colorWithAlphaComponent:0.55]; [self.view addSubview:bar];
UIButton *b1 = [self makeBtn:@"Import BIOS" sel:@selector(onTapBIOS)], *b2 = [self makeBtn:@"Load ISO" sel:@selector(onTapISO)];
self.statusLabel = [[UILabel alloc] init]; self.statusLabel.translatesAutoresizingMaskIntoConstraints = NO; self.statusLabel.textColor = [UIColor whiteColor]; self.statusLabel.font = [UIFont monospacedSystemFontOfSize:11 weight:UIFontWeightMedium]; self.statusLabel.text = @"No BIOS imported";
[bar addSubview:b1]; [bar addSubview:b2]; [bar addSubview:self.statusLabel];
UILayoutGuide *s = self.view.safeAreaLayoutGuide;
[NSLayoutConstraint activateConstraints:@[[bar.topAnchor constraintEqualToAnchor:s.topAnchor],[bar.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],[bar.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],[bar.heightAnchor constraintEqualToConstant:44],[b1.leadingAnchor constraintEqualToAnchor:s.leadingAnchor constant:12],[b1.centerYAnchor constraintEqualToAnchor:bar.centerYAnchor],[b2.leadingAnchor constraintEqualToAnchor:b1.trailingAnchor constant:8],[b2.centerYAnchor constraintEqualToAnchor:bar.centerYAnchor],[self.statusLabel.leadingAnchor constraintEqualToAnchor:b2.trailingAnchor constant:10],[self.statusLabel.trailingAnchor constraintEqualToAnchor:s.trailingAnchor constant:-12],[self.statusLabel.centerYAnchor constraintEqualToAnchor:bar.centerYAnchor]]];
}
- (UIButton *)makeBtn:(NSString *)t sel:(SEL)sel {
UIButton *b = [UIButton buttonWithType:UIButtonTypeSystem]; b.translatesAutoresizingMaskIntoConstraints = NO; [b setTitle:[NSString stringWithFormat:@" %@ ",t] forState:UIControlStateNormal]; [b setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal]; b.titleLabel.font = [UIFont systemFontOfSize:12 weight:UIFontWeightSemibold]; b.backgroundColor = [UIColor colorWithRed:0.15 green:0.45 blue:0.95 alpha:0.85]; b.layer.cornerRadius = 8; [b addTarget:self action:sel forControlEvents:UIControlEventTouchUpInside]; return b;
}
- (void)setupTouchControls {
self.controlsOverlay = [[UIView alloc] initWithFrame:self.view.bounds]; self.controlsOverlay.autoresizingMask = UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight; [self.view addSubview:self.controlsOverlay];
[self addBtn:@"\u25B2" tag:PAD_UP left:YES x:54 y:155 w:42 h:42 r:21]; [self addBtn:@"\u25BC" tag:PAD_DOWN left:YES x:54 y:69 w:42 h:42 r:21]; [self addBtn:@"\u25C0" tag:PAD_LEFT left:YES x:12 y:112 w:42 h:42 r:21]; [self addBtn:@"\u25B6" tag:PAD_RIGHT left:YES x:96 y:112 w:42 h:42 r:21];
[self addBtn:@"L1" tag:PAD_L1 left:YES x:12 y:210 w:50 h:30 r:9]; [self addBtn:@"L2" tag:PAD_L2 left:YES x:68 y:210 w:50 h:30 r:9]; [self addBtn:@"R1" tag:PAD_R1 left:NO x:12 y:210 w:50 h:30 r:9]; [self addBtn:@"R2" tag:PAD_R2 left:NO x:68 y:210 w:50 h:30 r:9];
[self addBtn:@"\u25B3" tag:PAD_TRIANGLE left:NO x:54 y:155 w:42 h:42 r:21]; [self addBtn:@"\u2715" tag:PAD_CROSS left:NO x:54 y:69 w:42 h:42 r:21]; [self addBtn:@"\u25A1" tag:PAD_SQUARE left:NO x:96 y:112 w:42 h:42 r:21]; [self addBtn:@"\u25CB" tag:PAD_CIRCLE left:NO x:12 y:112 w:42 h:42 r:21];
[self addBtn:@"SEL" tag:PAD_SELECT left:YES x:115 y:24 w:48 h:26 r:8]; [self addBtn:@"START" tag:PAD_START left:NO x:115 y:24 w:54 h:26 r:8];
}
- (void)addBtn:(NSString *)t tag:(uint16_t)b left:(BOOL)L x:(CGFloat)x y:(CGFloat)y w:(CGFloat)w h:(CGFloat)h r:(CGFloat)r {
UIButton *btn = [UIButton buttonWithType:UIButtonTypeCustom]; btn.translatesAutoresizingMaskIntoConstraints = NO; btn.tag = b; [btn setTitle:t forState:UIControlStateNormal]; [btn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal]; btn.titleLabel.font = [UIFont systemFontOfSize:13 weight:UIFontWeightBold]; btn.backgroundColor = [[UIColor whiteColor] colorWithAlphaComponent:0.18]; btn.layer.cornerRadius = r; btn.layer.borderWidth = 1; btn.layer.borderColor = [[UIColor whiteColor] colorWithAlphaComponent:0.3].CGColor;
[btn addTarget:self action:@selector(onDown:) forControlEvents:UIControlEventTouchDown]; [btn addTarget:self action:@selector(onUp:) forControlEvents:UIControlEventTouchUpInside|UIControlEventTouchUpOutside|UIControlEventTouchCancel]; [self.controlsOverlay addSubview:btn];
UILayoutGuide *s = self.view.safeAreaLayoutGuide; NSLayoutConstraint *xc = L ? [btn.leadingAnchor constraintEqualToAnchor:s.leadingAnchor constant:x] : [btn.trailingAnchor constraintEqualToAnchor:s.trailingAnchor constant:-x];
[NSLayoutConstraint activateConstraints:@[xc,[btn.bottomAnchor constraintEqualToAnchor:s.bottomAnchor constant:-y],[btn.widthAnchor constraintEqualToConstant:w],[btn.heightAnchor constraintEqualToConstant:h]]];
}
- (void)onDown:(UIButton *)s { g_ios_pad_mask |= (uint16_t)s.tag; s.backgroundColor = [[UIColor whiteColor] colorWithAlphaComponent:0.45]; }
- (void)onUp:(UIButton *)s { g_ios_pad_mask &= ~(uint16_t)s.tag; s.backgroundColor = [[UIColor whiteColor] colorWithAlphaComponent:0.18]; }
- (void)onTapBIOS { self.pickingBIOS = YES; UIDocumentPickerViewController *p = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[UTTypeData,UTTypeItem] asCopy:YES]; p.delegate = (id)self; [self presentViewController:p animated:YES completion:nil]; }
- (void)onTapISO { self.pickingBIOS = NO; UIDocumentPickerViewController *p = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[UTTypeData,UTTypeItem] asCopy:YES]; p.delegate = (id)self; [self presentViewController:p animated:YES completion:nil]; }
- (void)documentPicker:(UIDocumentPickerViewController *)c didPickDocumentsAtURLs:(NSArray *)urls {
NSURL *src = urls.firstObject; if (!src) return;
NSString *dest = [(self.pickingBIOS ? self.biosDir : self.isoDir) stringByAppendingPathComponent:src.lastPathComponent];
[[NSFileManager defaultManager] removeItemAtPath:dest error:nil];
if ([[NSFileManager defaultManager] copyItemAtPath:src.path toPath:dest error:nil]) {
if (self.pickingBIOS) self.statusLabel.text = [NSString stringWithFormat:@"BIOS: %@", src.lastPathComponent];
else { pcsx2_ios_boot_iso(dest.UTF8String); self.statusLabel.text = [NSString stringWithFormat:@"ISO: %@", src.lastPathComponent]; }
}
}
- (void)stepFrame {
pcsx2_ios_run_frame(); pcsx2_ios_framebuffer fb{};
if (pcsx2_ios_get_framebuffer(&fb) == 0 && fb.data && fb.width > 0 && fb.height > 0) {
CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB(); CGContextRef ctx = CGBitmapContextCreate((void *)fb.data, fb.width, fb.height, 8, fb.pitch, cs, kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
if (ctx) { CGImageRef img = CGBitmapContextCreateImage(ctx); if (img) { self.screenView.image = [UIImage imageWithCGImage:img]; CGImageRelease(img); } CGContextRelease(ctx); }
CGColorSpaceRelease(cs);
}
}
@end
@interface PCSX2AppDelegate : UIResponder
@property (nonatomic, strong) UIWindow *window;
@end
@implementation PCSX2AppDelegate
- (BOOL)application:(UIApplication *)a didFinishLaunchingWithOptions:(NSDictionary *)o { self.window = [[UIWindow alloc] initWithFrame:[UIScreen mainScreen].bounds]; self.window.rootViewController = [[PCSX2ViewController alloc] init]; [self.window makeKeyAndVisible]; return YES; }
@end
int main(int argc, char *argv[]) { @autoreleasepool { return UIApplicationMain(argc, argv, nil, NSStringFromClass([PCSX2AppDelegate class])); } }
- (void)setupTopBar {
UIView *bar = [[UIView alloc] init]; bar.translatesAutoresizingMaskIntoConstraints = NO; bar.backgroundColor = [[UIColor blackColor] colorWithAlphaComponent:0.55]; [self.view addSubview:bar];
UIButton *b1 = [self makeBtn:@"Import BIOS" sel:@selector(onTapBIOS)], *b2 = [self makeBtn:@"Load ISO" sel:@selector(onTapISO)];
self.statusLabel = [[UILabel alloc] init]; self.statusLabel.translatesAutoresizingMaskIntoConstraints = NO; self.statusLabel.textColor = [UIColor whiteColor]; self.statusLabel.font = [UIFont monospacedSystemFontOfSize:11 weight:UIFontWeightMedium]; self.statusLabel.text = @"No BIOS imported";
[bar addSubview:b1]; [bar addSubview:b2]; [bar addSubview:self.statusLabel];
UILayoutGuide *s = self.view.safeAreaLayoutGuide;
[NSLayoutConstraint activateConstraints:@[[bar.topAnchor constraintEqualToAnchor:s.topAnchor],[bar.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],[bar.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],[bar.heightAnchor constraintEqualToConstant:44],[b1.leadingAnchor constraintEqualToAnchor:s.leadingAnchor constant:12],[b1.centerYAnchor constraintEqualToAnchor:bar.centerYAnchor],[b2.leadingAnchor constraintEqualToAnchor:b1.trailingAnchor constant:8],[b2.centerYAnchor constraintEqualToAnchor:bar.centerYAnchor],[self.statusLabel.leadingAnchor constraintEqualToAnchor:b2.trailingAnchor constant:10],[self.statusLabel.trailingAnchor constraintEqualToAnchor:s.trailingAnchor constant:-12],[self.statusLabel.centerYAnchor constraintEqualToAnchor:bar.centerYAnchor]]];
}
- (UIButton *)makeBtn:(NSString *)t sel:(SEL)sel {
UIButton *b = [UIButton buttonWithType:UIButtonTypeSystem]; b.translatesAutoresizingMaskIntoConstraints = NO; [b setTitle:[NSString stringWithFormat:@" %@ ",t] forState:UIControlStateNormal]; [b setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal]; b.titleLabel.font = [UIFont systemFontOfSize:12 weight:UIFontWeightSemibold]; b.backgroundColor = [UIColor colorWithRed:0.15 green:0.45 blue:0.95 alpha:0.85]; b.layer.cornerRadius = 8; [b addTarget:self action:sel forControlEvents:UIControlEventTouchUpInside]; return b;
}
- (void)setupTouchControls {
self.controlsOverlay = [[UIView alloc] initWithFrame:self.view.bounds]; self.controlsOverlay.autoresizingMask = UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight; [self.view addSubview:self.controlsOverlay];
[self addBtn:@"" tag:PAD_UP left:YES x:68 y:165 w:48 h:48 r:24]; [self addBtn:@"" tag:PAD_DOWN left:YES x:68 y:65 w:48 h:48 r:24]; [self addBtn:@"" tag:PAD_LEFT left:YES x:18 y:115 w:48 h:48 r:24]; [self addBtn:@"" tag:PAD_RIGHT left:YES x:118 y:115 w:48 h:48 r:24];
[self addBtn:@"L1" tag:PAD_L1 left:YES x:18 y:225 w:54 h:32 r:10]; [self addBtn:@"L2" tag:PAD_L2 left:YES x:80 y:225 w:54 h:32 r:10]; [self addBtn:@"R1" tag:PAD_R1 left:NO x:18 y:225 w:54 h:32 r:10]; [self addBtn:@"R2" tag:PAD_R2 left:NO x:80 y:225 w:54 h:32 r:10];
[self addBtn:@"" tag:PAD_TRIANGLE left:NO x:68 y:165 w:48 h:48 r:24]; [self addBtn:@"" tag:PAD_CROSS left:NO x:68 y:65 w:48 h:48 r:24]; [self addBtn:@"" tag:PAD_SQUARE left:NO x:118 y:115 w:48 h:48 r:24]; [self addBtn:@"" tag:PAD_CIRCLE left:NO x:18 y:115 w:48 h:48 r:24];
[self addBtn:@"SEL" tag:PAD_SELECT left:YES x:155 y:32 w:52 h:28 r:8]; [self addBtn:@"START" tag:PAD_START left:NO x:155 y:32 w:58 h:28 r:8];
}
- (void)addBtn:(NSString *)t tag:(uint16_t)b left:(BOOL)L x:(CGFloat)x y:(CGFloat)y w:(CGFloat)w h:(CGFloat)h r:(CGFloat)r {
UIButton *btn = [UIButton buttonWithType:UIButtonTypeCustom]; btn.translatesAutoresizingMaskIntoConstraints = NO; btn.tag = b; [btn setTitle:t forState:UIControlStateNormal]; [btn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal]; btn.titleLabel.font = [UIFont systemFontOfSize:13 weight:UIFontWeightBold]; btn.backgroundColor = [[UIColor whiteColor] colorWithAlphaComponent:0.18]; btn.layer.cornerRadius = r; btn.layer.borderWidth = 1; btn.layer.borderColor = [[UIColor whiteColor] colorWithAlphaComponent:0.3].CGColor;
[btn addTarget:self action:@selector(onDown:) forControlEvents:UIControlEventTouchDown]; [btn addTarget:self action:@selector(onUp:) forControlEvents:UIControlEventTouchUpInside|UIControlEventTouchUpOutside|UIControlEventTouchCancel]; [self.controlsOverlay addSubview:btn];
UILayoutGuide *s = self.view.safeAreaLayoutGuide; NSLayoutConstraint *xc = L ? [btn.leadingAnchor constraintEqualToAnchor:s.leadingAnchor constant:x] : [btn.trailingAnchor constraintEqualToAnchor:s.trailingAnchor constant:-x];
[NSLayoutConstraint activateConstraints:@[xc,[btn.bottomAnchor constraintEqualToAnchor:s.bottomAnchor constant:-y],[btn.widthAnchor constraintEqualToConstant:w],[btn.heightAnchor constraintEqualToConstant:h]]];
}
- (void)onDown:(UIButton *)s { g_ios_pad_mask |= (uint16_t)s.tag; s.backgroundColor = [[UIColor whiteColor] colorWithAlphaComponent:0.45]; }
- (void)onUp:(UIButton *)s { g_ios_pad_mask &= ~(uint16_t)s.tag; s.backgroundColor = [[UIColor whiteColor] colorWithAlphaComponent:0.18]; }
- (void)onTapBIOS { self.pickingBIOS = YES; UIDocumentPickerViewController *p = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[UTTypeData,UTTypeItem] asCopy:YES]; p.delegate = (id)self; [self presentViewController:p animated:YES completion:nil]; }
- (void)onTapISO { self.pickingBIOS = NO; UIDocumentPickerViewController *p = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[UTTypeData,UTTypeItem] asCopy:YES]; p.delegate = (id)self; [self presentViewController:p animated:YES completion:nil]; }
- (void)documentPicker:(UIDocumentPickerViewController *)c didPickDocumentsAtURLs:(NSArray *)urls {
NSURL *src = urls.firstObject; if (!src) return;
NSString *dest = [(self.pickingBIOS ? self.biosDir : self.isoDir) stringByAppendingPathComponent:src.lastPathComponent];
[[NSFileManager defaultManager] removeItemAtPath:dest error:nil];
if ([[NSFileManager defaultManager] copyItemAtPath:src.path toPath:dest error:nil]) {
if (self.pickingBIOS) self.statusLabel.text = [NSString stringWithFormat:@"BIOS: %@", src.lastPathComponent];
else { pcsx2_ios_boot_iso(dest.UTF8String); self.statusLabel.text = [NSString stringWithFormat:@"ISO: %@", src.lastPathComponent]; }
}
}
- (void)stepFrame {
pcsx2_ios_run_frame(); pcsx2_ios_framebuffer fb{};
if (pcsx2_ios_get_framebuffer(&fb) == 0 && fb.data && fb.width > 0 && fb.height > 0) {
CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB(); CGContextRef ctx = CGBitmapContextCreate((void *)fb.data, fb.width, fb.height, 8, fb.pitch, cs, kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
if (ctx) { CGImageRef img = CGBitmapContextCreateImage(ctx); if (img) { self.screenView.image = [UIImage imageWithCGImage:img]; CGImageRelease(img); } CGContextRelease(ctx); }
CGColorSpaceRelease(cs);
}
}
@end
@interface PCSX2AppDelegate : UIResponder
@property (nonatomic, strong) UIWindow *window;
@end
@implementation PCSX2AppDelegate
- (BOOL)application:(UIApplication *)a didFinishLaunchingWithOptions:(NSDictionary *)o { self.window = [[UIWindow alloc] initWithFrame:[UIScreen mainScreen].bounds]; self.window.rootViewController = [[PCSX2ViewController alloc] init]; [self.window makeKeyAndVisible]; return YES; }
@end
int main(int argc, char *argv[]) { @autoreleasepool { return UIApplicationMain(argc, argv, nil, NSStringFromClass([PCSX2AppDelegate class])); } }

