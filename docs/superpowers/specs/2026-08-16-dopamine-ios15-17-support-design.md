# HalFiPad: Dopamine (Rootless) and iOS 15–17 Support Design

## Overview
This design outlines the modernization of **HalFiPad** to support **Dopamine** (and other modern rootless jailbreaks such as rootless Palera1n) alongside **iOS 15, 16, and 17**. It consolidates the codebase on version 3.8.2, introduces dynamic rootless path resolution without external dependencies, updates SpringBoard and UIKit hooks for iOS 15–17 system changes, and ensures seamless preference management.

---

## 1. Codebase Consolidation & Build System

### 1.1 Consolidation
- Promote all files from the `halfipad/` directory to the repository root, overwriting the older v3.6.1 files and removing the nested `halfipad/` directory.
- Update `control` package metadata:
  - Package: `com.hius.halfipad`
  - Version: `4.0.0`
  - Architecture: `iphoneos-arm64` (universal rootless target)
  - Depends: `mobilesubstrate, preferenceloader`

### 1.2 Build System (`Makefile`)
- Root `Makefile`:
  - `export TARGET = iphone:clang:latest:14.0`
  - `ARCHS = arm64 arm64e`
  - `THEOS_PACKAGE_SCHEME ?= rootless`
  - `ADDITIONAL_CFLAGS = -DTHEOS_LEAN_AND_MEAN -fobjc-arc -Wno-deprecated-declarations`
- `HalFiPadPrefs/Makefile`:
  - Ensure compatibility with rootless preference bundle paths.

---

## 2. Dynamic Rootless Path Resolution & Preference Management

### 2.1 Dynamic Rootless Resolution (`TweakCommon.h`)
Zero-dependency path translation macro:
```objc
static inline NSString *rootPath(NSString *path) {
    char *jbroot = getenv("JB_ROOT_PATH");
    if (jbroot && strlen(jbroot) > 0) {
        return [NSString stringWithFormat:@"%s%@", jbroot, path];
    }
    NSString *varJb = @"/var/jb";
    if ([[NSFileManager defaultManager] fileExistsAtPath:varJb]) {
        return [varJb stringByAppendingPathComponent:path];
    }
    return path;
}
#define ROOT_PATH_NS(p) rootPath(p)
#define ROOT_PATH_C(p) [rootPath([NSString stringWithUTF8String:p]) UTF8String]
```

### 2.2 Preference Reading & Writing
- Preferences file path resolved via `ROOT_PATH_NS(@"/var/mobile/Library/Preferences/com.hius.HalFiPadPrefs.plist")`.
- Default plist path resolved via `ROOT_PATH_NS(@"/Library/PreferenceBundles/HalFiPadPrefs.bundle/defaults.plist")`.
- Primary read mechanism uses `CFPreferencesCopyAppValue` / `[NSUserDefaults standardUserDefaults]` with fallback to direct plist reading.
- Settings changes broadcast `com.hius.HalFiPadPrefs.settingschanged` via Darwin Notification Center.

---

## 3. SpringBoard & UIKit Hook Adaptations (iOS 15–17)

### 3.1 Gestures & Device Simulation
- **Home Gestures**:
  - `BSPlatform` `- (NSInteger)homeButtonType`: Return modern home button type (2) for modern gestures.
  - `SBHomeGestureSettings` `- (BOOL)isHomeGestureEnabled`: Ensure active on modern iOS versions.
  - Guard gesture recognizers across iOS 15, 16, and 17.

### 3.2 LockScreen & Quick Actions (iOS 16+ PosterBoard Support)
- `CSQuickActionsView`:
  - Guard `[self flashlightButton]` and `[self cameraButton]` nullability before accessing or setting frames.
  - Compute button outsets adaptively for iOS 16–17 screen metrics.
- `CSQuickActionsViewController`:
  - Ensure `deviceSupportsButtons`, `hasCamera`, and `hasFlashlight` behave correctly across iOS 13–17.

### 3.3 Status Bar Visual Providers
- `_UIStatusBarVisualProvider_iOS`:
  - Verify class existence dynamically with `NSClassFromString(...)` prior to returning provider classes.
  - Fall back gracefully to `%orig` if an unknown or deprecated visual provider is requested.

### 3.4 Floating Dock & iPad Multitasking
- `SBFloatingDockController` and `SBAppSwitcherSettings`:
  - Guard iOS 15+ floating dock properties.
  - Ensure compatibility with iOS 16+ Stage Manager / Chamois without crashing SpringBoard.

### 3.5 SpringBoard Clean & Page Dots
- `MakeSBClean`:
  - Support `_UIPageControlIndicatorContentView` and `SBIconListPageControl` on iOS 14–17.

### 3.6 Inset & Safe Area Handling (`TweakUI.xm`)
- Guard `safeAreaInsets` top/bottom adjustments across iOS 15–17 devices.
- Keep per-app custom overrides functioning seamlessly in sandboxed app environments.

---

## 4. Verification & Testing Plan

1. **Static Analysis & Structure**:
   - Verify all duplicate `halfipad/` files are removed and consolidated cleanly in root.
   - Verify all hardcoded `/var/mobile` and `/Library/PreferenceBundles` paths use `ROOT_PATH_NS(...)`.
2. **Build Verification**:
   - Verify syntax, header declarations, and Makefile targets.
3. **Runtime & Compatibility Verification**:
   - Validate rootless plist resolution on rootless paths (`/var/jb`).
   - Validate iOS 15, 16, and 17 hook guards for PosterBoard, dynamic visual providers, and floating dock.
