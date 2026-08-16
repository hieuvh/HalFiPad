# Dopamine (Rootless) and iOS 15–17 Support Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Modernize HalFiPad to support Dopamine (rootless jailbreak) and iOS 15–17 by consolidating the codebase, implementing dynamic rootless path resolution without external dependencies, updating SpringBoard and UIKit hooks for iOS 15–17 system changes, and ensuring robust preference management.

**Architecture:** Consolidate on v3.8.2; introduce dynamic rootless path resolution (`ROOT_PATH_NS` / `ROOT_PATH_C`) in `TweakCommon.h` that detects `$JB_ROOT_PATH` and `/var/jb`; update SpringBoard hooks in `TweakSB.xm` for iOS 15–17 gestures, PosterBoard LockScreen, status bar visual providers, and floating dock; update `TweakUI.xm` for safe area and app hooks; update `HalFiPadPrefs` preference bundle for rootless paths and `THEOS_PACKAGE_SCHEME=rootless`.

**Tech Stack:** Objective-C / Logos (`.xm`), Theos build system (`arm64`, `arm64e`, `iphoneos-arm64`), MobileSubstrate / libhooker / ElleKit / PreferenceLoader.

## Global Constraints
- Target iOS: 13.0 to 17.x
- Supported Jailbreaks: Dopamine, Palera1n (rootless & rootful), XinaA15, unc0ver, checkra1n, Taurine, Bootstrap
- Dependencies: Zero third-party dependencies (no Cephei required; uses native CFPreferences / NSUserDefaults and dynamic path resolution)
- Architecture: `arm64 arm64e` with `THEOS_PACKAGE_SCHEME ?= rootless`

---

### Task 1: Codebase Consolidation & Build Configuration

**Files:**
- Modify: `Makefile`
- Modify: `control`
- Modify: `HalFiPadPrefs/Makefile`
- Delete: `halfipad/` directory contents

- [ ] **Step 1: Promote `halfipad/` directory to root and remove redundant folder**
Move all updated files from `halfipad/` to the root workspace directory, replacing the older v3.6.1 files, and remove the `halfipad` directory.

- [ ] **Step 2: Update `control` file for rootless and v4.0.0**
Update `control` with `Version: 4.0.0` and `Architecture: iphoneos-arm64`.

- [ ] **Step 3: Update `Makefile` and `HalFiPadPrefs/Makefile`**
Configure `THEOS_PACKAGE_SCHEME ?= rootless`, `TARGET = iphone:clang:latest:14.0`, `ARCHS = arm64 arm64e`, and compilation flags.

- [ ] **Step 4: Commit consolidation and build configuration**
```bash
git add -A
git commit -m "chore: consolidate codebase on v3.8.2 and configure rootless build"
```

---

### Task 2: Dynamic Rootless Path Resolution & Preference Engine

**Files:**
- Modify: `TweakCommon.h`

- [ ] **Step 1: Implement dynamic rootless path resolution in `TweakCommon.h`**
Add `rootPath(NSString *path)`, `ROOT_PATH_NS(p)`, `ROOT_PATH_C(p)` helper functions.

- [ ] **Step 2: Implement unified preference reading with CFPreferences and rootless fallback**
Update `updatePrefs()`, `boolValueForKey()`, and `intValueForKey()` in `TweakCommon.h` to use `ROOT_PATH_NS` and synchronize correctly.

- [ ] **Step 3: Commit preference engine updates**
```bash
git add TweakCommon.h
git commit -m "feat: add dynamic rootless path resolution and unified preference engine"
```

---

### Task 3: Update SpringBoard Hooks for iOS 15–17 (`TweakSB.xm`)

**Files:**
- Modify: `TweakSB.xm`

- [ ] **Step 1: Update gestures and home button hooks for iOS 15–17**
Ensure `BSPlatform` `- (NSInteger)homeButtonType` and `SBHomeGestureSettings` `- (BOOL)isHomeGestureEnabled` function safely across iOS 15–17.

- [ ] **Step 2: Update LockScreen and Quick Actions for iOS 16–17 PosterBoard**
Guard `[self flashlightButton]` and `[self cameraButton]` in `CSQuickActionsView` to avoid crashes on iOS 16+ LockScreen architecture.

- [ ] **Step 3: Update status bar visual providers (`_UIStatusBarVisualProvider_iOS`)**
Add safety checks with `NSClassFromString` to gracefully fallback to `%orig` on unknown visual provider variants in iOS 15–17.

- [ ] **Step 4: Update Floating Dock and Multitasking for iOS 15–17**
Ensure `SBFloatingDockController` and `SBAppSwitcherSettings` hooks check iOS versions and don't conflict with iPadOS 16+ Stage Manager.

- [ ] **Step 5: Update Page Dots & SpringBoard Clean (`MakeSBClean`)**
Support `_UIPageControlIndicatorContentView` and `SBIconListPageControl` on iOS 14–17.

- [ ] **Step 6: Commit SpringBoard hook updates**
```bash
git add TweakSB.xm
git commit -m "feat: add iOS 15-17 compatibility to SpringBoard hooks"
```

---

### Task 4: Update UIKit & Inset Hooks (`TweakUI.xm`)

**Files:**
- Modify: `TweakUI.xm`

- [ ] **Step 1: Update safeAreaInsets and bottom insets for iOS 15–17**
Ensure `UIWindow` `safeAreaInsets` adjusts top and bottom insets safely across modern iPhone screen metrics (iPhone 12/13/14/15 screen sizes).

- [ ] **Step 2: Update per-app custom preferences reading in sandboxed apps**
Ensure `TweakUI.xm` loads preferences using `ROOT_PATH_NS` and `NSUserDefaults` suite.

- [ ] **Step 3: Commit UIKit hook updates**
```bash
git add TweakUI.xm
git commit -m "feat: update UIKit and inset hooks for iOS 15-17"
```

---

### Task 5: Update Preference Bundle (`HalFiPadPrefs`)

**Files:**
- Modify: `HalFiPadPrefs/HalFiPadRootListController.m`
- Modify: `HalFiPadPrefs/BatteryListPrefs.m`
- Modify: `HalFiPadPrefs/HomeBarListPrefs.m`
- Modify: `HalFiPadPrefs/iPadFeaturesListPrefs.m`
- Modify: `HalFiPadPrefs/KeyboardListPrefs.m`
- Modify: `HalFiPadPrefs/HalFiPadAppCustomizationController.m`

- [ ] **Step 1: Replace hardcoded paths in all preference controllers with `ROOT_PATH_NS`**
Update all occurrences of `/var/mobile/Library/Preferences/com.hius.HalFiPadPrefs.plist` and `/Library/PreferenceBundles/HalFiPadPrefs.bundle/...` to use `ROOT_PATH_NS(...)`.

- [ ] **Step 2: Update respring logic for rootless and rootful**
Use `posix_spawn` or `sbreload` / `killall -9 SpringBoard` compatible with rootless `/var/jb/usr/bin/sbreload`.

- [ ] **Step 3: Commit preference bundle updates**
```bash
git add HalFiPadPrefs/
git commit -m "feat: update preference bundle for rootless Dopamine support"
```

---

### Task 6: Final Verification & Code Review

**Files:**
- Review: all modified files

- [ ] **Step 1: Verify all paths and symbols across codebase**
Run grep to verify no unshielded `/var/mobile/Library/Preferences` or `/Library/PreferenceBundles` remain.

- [ ] **Step 2: Verify syntax and build configuration consistency**
Check headers, macros, and makefile targets.

- [ ] **Step 3: Update documentation (README.md)**
Document support for iOS 15–17 and Dopamine rootless jailbreak.

- [ ] **Step 4: Commit final verification and documentation**
```bash
git add README.md
git commit -m "docs: update README for iOS 15-17 and Dopamine support"
```
