#import <Preferences/PSSpecifier.h>
#import <Preferences/PSListController.h>
#import <Foundation/Foundation.h>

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