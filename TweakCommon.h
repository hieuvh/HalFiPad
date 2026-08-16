#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>

#define CGRectSetY(rect, y) CGRectMake(rect.origin.x, y, rect.size.width, rect.size.height)

// Dynamic Rootless Path Resolution (Dopamine, Palera1n, Xina, rootful)
static inline NSString *rootPath(NSString *path) {
    if (!path) return nil;
    char *jbroot = getenv("JB_ROOT_PATH");
    if (jbroot && strlen(jbroot) > 0) {
        NSString *jbPrefix = [NSString stringWithUTF8String:jbroot];
        if (![path hasPrefix:jbPrefix]) {
            return [jbPrefix stringByAppendingPathComponent:path];
        }
        return path;
    }
    NSString *varJb = @"/var/jb";
    if ([[NSFileManager defaultManager] fileExistsAtPath:varJb]) {
        if (![path hasPrefix:varJb]) {
            return [varJb stringByAppendingPathComponent:path];
        }
        return path;
    }
    return path;
}
#define ROOT_PATH_NS(...) rootPath(__VA_ARGS__)
#define ROOT_PATH_C(p) [rootPath([NSString stringWithUTF8String:p]) UTF8String]

#import <objc/runtime.h>
static inline id safeGetIvar(id object, const char *name) {
    if (!object) return nil;
    Ivar ivar = class_getInstanceVariable(object_getClass(object), name);
    if (!ivar) return nil;
    return object_getIvar(object, ivar);
}

static inline NSUInteger safeGetIvarInt(id object, const char *name) {
    if (!object) return 0;
    Ivar ivar = class_getInstanceVariable(object_getClass(object), name);
    if (!ivar) return 0;
    ptrdiff_t offset = ivar_getOffset(ivar);
    return *((NSUInteger *)((char *)(__bridge void *)object + offset));
}

#define SAFE_GET_IVAR_OBJ(obj, name) safeGetIvar(obj, name)
#define SAFE_GET_IVAR_INT(obj, name) safeGetIvarInt(obj, name)

NSInteger statusBarMode, screenMode;

// Handle Preferences:
static inline int intValueForKey(NSString *key, NSDictionary const *prefs) {
    if (!prefs) return 0;
    id val = [prefs objectForKey:key];
    return val ? [val intValue] : 0;
}

static inline bool boolValueForKey(NSString *key, NSDictionary const *prefs) {
    if (!prefs) return false;
    id val = [prefs objectForKey:key];
    return val ? [val boolValue] : false;
}

// Universal preference loader
static inline NSDictionary *loadHalFiPadPreferences() {
    NSString *userPrefsPath = ROOT_PATH_NS(@"/User/Library/Preferences/com.hius.HalFiPadPrefs.plist");
    NSString *mobilePrefsPath = ROOT_PATH_NS(@"/var/mobile/Library/Preferences/com.hius.HalFiPadPrefs.plist");
    NSString *defaultPrefsPath = ROOT_PATH_NS(@"/Library/PreferenceBundles/HalFiPadPrefs.bundle/defaults.plist");
    
    NSFileManager *fileManager = [NSFileManager defaultManager];
    if (![fileManager fileExistsAtPath:userPrefsPath] && ![fileManager fileExistsAtPath:mobilePrefsPath]) {
        if ([fileManager fileExistsAtPath:defaultPrefsPath]) {
            [fileManager copyItemAtPath:defaultPrefsPath toPath:mobilePrefsPath error:nil];
        }
    }
    
    NSDictionary *prefs = [NSDictionary dictionaryWithContentsOfFile:mobilePrefsPath];
    if (!prefs) {
        prefs = [NSDictionary dictionaryWithContentsOfFile:userPrefsPath];
    }
    return prefs;
}

// Enable Tweak
BOOL enabled;