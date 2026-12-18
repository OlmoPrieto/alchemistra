#include <TargetConditionals.h>
#if defined(__APPLE__) && TARGET_OS_IPHONE

#import <QuartzCore/CADisplayLink.h>
#import <QuartzCore/CAMetalLayer.h>
#import <UIKit/UIKit.h>

#include "IOSPlatform.h"
#include "render/Window.h"

#include <cmath>

namespace
{
  alchemistra::ios::InitCallback s_pfncInit = nullptr;
  alchemistra::ios::StepCallback s_pfncStep = nullptr;
  alchemistra::ios::ShutdownCallback s_pfncShutdown = nullptr;
} // namespace

// Minimal UIView host backed by CAMetalLayer so MetalDevice.mm can render directly on iOS.
@interface AlchemistraIOSMetalView : UIView
- (void)updateDrawableSize;
@end

@implementation AlchemistraIOSMetalView

+ (Class)layerClass
{
  return [CAMetalLayer class];
}

- (instancetype)initWithFrame:(CGRect)oFrame
{
  self = [super initWithFrame:oFrame];
  if (self)
  {
    self.opaque = YES;
    self.backgroundColor = [UIColor blackColor];
    self.multipleTouchEnabled = YES;
    self.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    [self updateDrawableSize];
  }
  return self;
}

- (void)didMoveToWindow
{
  [super didMoveToWindow];
  [self updateDrawableSize];
}

- (void)layoutSubviews
{
  [super layoutSubviews];
  [self updateDrawableSize];
}

- (void)updateDrawableSize
{
  CAMetalLayer *pLayer = (CAMetalLayer *)self.layer;
  if (!pLayer)
    return;
  CGFloat fScale = self.window ? self.window.screen.nativeScale : [UIScreen mainScreen].nativeScale;
  if (fScale <= 0.0)
    fScale = 1.0;
  self.contentScaleFactor = fScale;
  pLayer.contentsScale = fScale;
  const CGSize oBounds = self.bounds.size;
  const CGSize oDrawableSize =
      CGSizeMake(std::floor(oBounds.width * fScale + 0.5), std::floor(oBounds.height * fScale + 0.5));
  if (pLayer.drawableSize.width != oDrawableSize.width || pLayer.drawableSize.height != oDrawableSize.height)
    pLayer.drawableSize = oDrawableSize;
}

@end

@interface AlchemistraIOSViewController : UIViewController
@end

@implementation AlchemistraIOSViewController

- (void)loadView
{
  self.view = [[AlchemistraIOSMetalView alloc] initWithFrame:[UIScreen mainScreen].bounds];
}

- (BOOL)prefersStatusBarHidden
{
  return YES;
}

- (UIInterfaceOrientationMask)supportedInterfaceOrientations
{
  return UIInterfaceOrientationMaskPortrait;
}

@end

@interface AlchemistraIOSAppDelegate : UIResponder <UIApplicationDelegate>
@property(nonatomic, strong) UIWindow *window;
@property(nonatomic, strong) CADisplayLink *displayLink;
@property(nonatomic, assign) BOOL initialized;
@property(nonatomic, assign) BOOL shutdownDone;
@end

@implementation AlchemistraIOSAppDelegate

- (void)stopAndShutdown
{
  if (self.displayLink)
  {
    [self.displayLink invalidate];
    self.displayLink = nil;
  }
  if (self.initialized && !self.shutdownDone)
  {
    self.shutdownDone = YES;
    if (s_pfncShutdown)
      s_pfncShutdown();
  }
  render::SetIOSMetalView(nullptr);
}

- (BOOL)application:(UIApplication *)pApplication didFinishLaunchingWithOptions:(NSDictionary *)pLaunchOptions
{
  (void)pApplication;
  (void)pLaunchOptions;

  self.window = [[UIWindow alloc] initWithFrame:[UIScreen mainScreen].bounds];
  AlchemistraIOSViewController *pController = [[AlchemistraIOSViewController alloc] init];
  self.window.rootViewController = pController;
  [self.window makeKeyAndVisible];

  UIView *pMetalView = pController.view;
  if ([pMetalView isKindOfClass:[AlchemistraIOSMetalView class]])
    [(AlchemistraIOSMetalView *)pMetalView updateDrawableSize];

  render::SetIOSMetalView((__bridge void *)pMetalView);

  if (s_pfncInit && s_pfncInit())
  {
    self.initialized = YES;
    self.displayLink = [CADisplayLink displayLinkWithTarget:self selector:@selector(onFrame:)];
    self.displayLink.preferredFramesPerSecond = 60;
    [self.displayLink addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
    return YES;
  }

  render::SetIOSMetalView(nullptr);
  return NO;
}

- (void)onFrame:(CADisplayLink *)pDisplayLink
{
  (void)pDisplayLink;
  if (!self.initialized || self.shutdownDone)
    return;
  if (s_pfncStep && !s_pfncStep())
    [self stopAndShutdown];
}

- (void)applicationWillResignActive:(UIApplication *)pApplication
{
  (void)pApplication;
  self.displayLink.paused = YES;
}

- (void)applicationDidEnterBackground:(UIApplication *)pApplication
{
  (void)pApplication;
  self.displayLink.paused = YES;
}

- (void)applicationDidBecomeActive:(UIApplication *)pApplication
{
  (void)pApplication;
  if (self.initialized && !self.shutdownDone)
    self.displayLink.paused = NO;
}

- (void)applicationWillTerminate:(UIApplication *)pApplication
{
  (void)pApplication;
  [self stopAndShutdown];
}

@end

namespace alchemistra
{
  namespace ios
  {
    int RunIOSApplication(int iArgc, char **ppArgv, InitCallback pfncInit, StepCallback pfncStep,
                          ShutdownCallback pfncShutdown)
    {
      s_pfncInit = pfncInit;
      s_pfncStep = pfncStep;
      s_pfncShutdown = pfncShutdown;
      @autoreleasepool
      {
        return UIApplicationMain(iArgc, ppArgv, nil, NSStringFromClass([AlchemistraIOSAppDelegate class]));
      }
    }
  } // namespace ios
} // namespace alchemistra

#endif // __APPLE__ && TARGET_OS_IPHONE
