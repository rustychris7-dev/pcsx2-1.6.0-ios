#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <CoreGraphics/CoreGraphics.h>
#include "pcsx2_ios_bridge.h"

@interface PCSX2ViewController : UIViewController
@property (nonatomic, strong) UIImageView *screenView;
@property (nonatomic, strong) CADisplayLink *displayLink;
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
NSString *biosDir = [docs stringByAppendingPathComponent:@"bios"];
NSString *cfgDir = [docs stringByAppendingPathComponent:@"inis"];
[[NSFileManager defaultManager] createDirectoryAtPath:biosDir withIntermediateDirectories:YES attributes:nil error:nil];
[[NSFileManager defaultManager] createDirectoryAtPath:cfgDir withIntermediateDirectories:YES attributes:nil error:nil];

pcsx2_ios_init(biosDir.UTF8String, cfgDir.UTF8String);
pcsx2_ios_boot_iso("boot.iso");

self.displayLink = [CADisplayLink displayLinkWithTarget:self selector:@selector(stepFrame)];
[self.displayLink addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
}

- (void)stepFrame {
pcsx2_ios_run_frame();
pcsx2_ios_framebuffer fb{};
if (pcsx2_ios_get_framebuffer(&fb) == 0 && fb.data && fb.width > 0 && fb.height > 0) {
CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
CGContextRef ctx = CGBitmapContextCreate((void *)fb.data, fb.width, fb.height, 8, fb.pitch, cs,
kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big);
if (ctx) {
CGImageRef imgRef = CGBitmapContextCreateImage(ctx);
if (imgRef) {
self.screenView.image = [UIImage imageWithCGImage:imgRef];
CGImageRelease(imgRef);
}
CGContextRelease(ctx);
}
CGColorSpaceRelease(cs);
}
}

@end

@interface PCSX2AppDelegate : UIResponder <UIApplicationDelegate>
@property (nonatomic, strong) UIWindow *window;
@end

@implementation PCSX2AppDelegate

- (BOOL)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)launchOptions {
self.window = [[UIWindow alloc] initWithFrame:[UIScreen mainScreen].bounds];
self.window.rootViewController = [[PCSX2ViewController alloc] init];
[self.window makeKeyAndVisible];
return YES;
}

@end

int main(int argc, char *argv[]) {
@autoreleasepool {
return UIApplicationMain(argc, argv, nil, NSStringFromClass([PCSX2AppDelegate class]));
}
}
