THEOS_PACKAGE_SCHEME ?= rootless
export TARGET = iphone:clang:latest:14.0
export ADDITIONAL_CFLAGS = -DTHEOS_LEAN_AND_MEAN -fobjc-arc -Wno-deprecated-declarations

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = HalFiPadSB HalFiPadUI

HalFiPadSB_FILES = TweakSB.xm
HalFiPadUI_FILES = TweakUI.xm
HalFiPadUI_LIBRARIES = MobileGestalt

ARCHS = arm64 arm64e

include $(THEOS_MAKE_PATH)/tweak.mk
SUBPROJECTS += HalFiPadPrefs
include $(THEOS_MAKE_PATH)/aggregate.mk

after-install::
	install.exec "sbreload"