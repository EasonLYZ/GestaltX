//
//  Hotd0gLineA.h
//  LineA: LocalStorage + fid=<inode>
//
//  Reaches the MobileGestalt cache at
//    /private/var/containers/Shared/SystemGroup/
//    systemgroup.com.apple.mobilegestaltcache/Library/Caches/com.apple.MobileGestalt.plist
//
//  That tree sits outside every root hotd0g advertises
//  (/private/var/mobile/{Containers,Media,Library}), and the path itself can never be
//  stat-ed, so no bookmark can be built from it. An inode needs no path:
//  fsgetpath can name inodes the sandbox hides, and LocalStorage resolves `fid=<inode>`
//  without asking the caller for one.
//
//  GPL-3.0-only, same as hotd0g (C) 2026 Simon Muench (lostfnm) and GestaltX.
//

#ifndef Hotd0gLineA_h
#define Hotd0gLineA_h

#import <Foundation/Foundation.h>

/// The one path this whole line exists for. Mirrors GestaltKeys.devicePath.
extern NSString *const LineAMobileGestaltPlist;

/// The directory GestaltX hands to worse_query(): the plist's parent, Library/Caches.
extern NSString *const LineAMobileGestaltCacheDir;

/// Walk the Data volume's inode space with fsgetpath and return the first inode whose
/// resolved path equals `target`. No lstat, no bookmark, no sandbox permission needed:
/// fsgetpath names entries the caller cannot open.
///
/// Returns { ok, ino, path, tried, elapsed } or { ok:NO, stage, detail, tried }.
NSDictionary *HDFindInodeForPath(NSString *target,
                                 unsigned long long maxInodes,
                                 double seconds);

/// Full LineA attempt against one MobileGestalt plist path.
/// Order: hotd0g's path map -> own inode locator -> PhotosFileProvider traversal.
///
/// Returns a report dict. `verdict` is one of:
///   "xpc"       VoiceShortcuts.xpc unreachable
///   "granted"   scope consumed; also read `grant.writable` and `grant.tokenClass`
///   "refused"   every route was denied by the daemon
NSDictionary *LineAGrant(NSString *plistPath,
                         unsigned long long maxInodes,
                         double seconds);

/// LineAGrant() against the default MobileGestalt path, with sane budgets.
NSDictionary *LineAProbe(void);

/// One-line human summary of a LineAGrant()/LineAProbe() report.
NSString *LineASummary(NSDictionary *report);

#endif /* Hotd0gLineA_h */
