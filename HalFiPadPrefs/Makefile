THEOS_PACKAGE_SCHEME ?= rootless

include $(THEOS)/makefiles/common.mk

ARCHS = arm64 arm64e
ADDITIONAL_CFLAGS = -fobjc-arc -Wno-deprecated-declarations

BUNDLE_NAME = HalFiPadPrefs

HalFiPadPrefs_FILES = $(wildcard *.m)
HalFiPadPrefs_INSTALL_PATH = /Library/PreferenceBundles
HalFiPadPrefs_FRAMEWORKS = UIKit CoreGraphics
HalFiPadPrefs_PRIVATE_FRAMEWORKS = Preferences SpringBoardServices OnBoardingKit
HalFiPadPrefs_LDFLAGS = -F$(TARGET_SYSROOT)/System/Library/PrivateFrameworks -F$(THEOS)/sdks/iPhoneOS16.5.sdk/System/Library/PrivateFrameworks

include $(THEOS_MAKE_PATH)/bundle.mk

internal-stage::
	$(ECHO_NOTHING)mkdir -p $(THEOS_STAGING_DIR)/Library/PreferenceLoader/Preferences$(ECHO_END)
	$(ECHO_NOTHING)cp entry.plist $(THEOS_STAGING_DIR)/Library/PreferenceLoader/Preferences/HalFiPadPrefs.plist$(ECHO_END)