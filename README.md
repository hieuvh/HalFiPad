# HalFiPad
Bring modern gestures and many unique features to your iPhone, lightweight and battery-friendly.<br>
Repo: [cypous.github.io](https://cypous.github.io)

## Compatibility
* **iOS Versions**: iOS 13.0 – 17.x
* **Jailbreaks**: Dopamine (Rootless), Palera1n (Rootless / Rootful), XinaA15, unc0ver, checkra1n, Taurine, Bootstrap
* **Architectures**: arm64, arm64e (`iphoneos-arm64`)

## Features:
* iPhone X gestures (including Left only, Right only).
* Miniature (similar iPhone X gestures): Reduce the ability to switch applications quickly when swiping left or right on the bottom edge.
* Edge Protect (double swipe to gesture).
* Status Bar: iPad, iPhone X, Calibrate, and Regular.
* Battery Percentage with rich customization options.
* Bottom Inset In-App, Round Dock/AppSwitcher, Round Screen Corner.
* Home Bar customization.
* CC Animation, CC Grabber, CC Status Bar.
* Screenshot button combinations like iPhone X.
* Quick Lockscreen Shortcuts (with iOS 16–17 PosterBoard support).
* No Breadcrumb.
* iPad features: Floating Dock, Split View/Slide Over, Landscape App Style, Grid Switcher, Picture in Picture.
* Dark Keyboard, Higher Keyboard (with customizable height), Non-Latin Keyboard, No Gesture When Keyboard Active.
* Camera UI, Zoom and Flip Control.
* FaceID + Padlock Animation.
* No Launch App Animation.
* Force Orientation Landscape Lock.
* Make SpringBoard Clean.
* More Icons Dock.
* No Dock Background.
* No Icons Fly While Unlock.
* Reduce Icon Row.
* Swipe To Screenshot: Two fingers swiped down together from status bar.
* Per-App Customization.

## Build
Install [Theos](https://github.com/theos/theos)

**Rootless Build (Dopamine / Palera1n):**
```bash
make package THEOS_PACKAGE_SCHEME=rootless
```

**Rootful Build:**
```bash
make package THEOS_PACKAGE_SCHEME=rootful
```

## Credits
* Ryannair05 [Little11](https://github.com/ryannair05/Little11)
* SniperGER [ProudLock2](https://github.com/SniperGER/ProudLock2)
* VitaTaf [HomeGesture](https://github.com/VitaTaf/HomeGesture)
* duraidabdul [Neptune](https://github.com/duraidabdul/Neptune)
* brian9206 [HomeDockX](https://github.com/brian9206/HomeDockX)
* Litten [Violet Preferences](https://github.com/Litteeen/Violet)
