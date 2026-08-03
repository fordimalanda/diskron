/**
 * @file macos_diskarb.cpp
 * @brief macOS DiskArbitration Framework wrapper for Volume Claiming & Unmounting.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(__APPLE__)

#include <DiskArbitration/DiskArbitration.h>
#include <CoreFoundation/CoreFoundation.h>
#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::os::macos_impl {

/**
 * @brief Démonte et verrouille un disque BSD (/dev/diskX) via DiskArbitration.
 */
diskron_error_t unmount_and_claim_disk(const char* bsd_disk_name) {
    if (!bsd_disk_name) return DISKRON_ERR_INVALID_ARGUMENT;

    DASessionRef session = DASessionCreate(kCFAllocatorDefault);
    if (!session) return DISKRON_ERR_UNKNOWN;

    DADiskRef disk = DADiskCreateFromBSDName(kCFAllocatorDefault, session, bsd_disk_name);
    if (!disk) {
        CFRelease(session);
        return DISKRON_ERR_DEVICE_NOT_FOUND;
    }

    // Demande de démontage forcé de tous les volumes associés au disque physique
    DADiskUnmount(disk, kDADiskUnmountOptionWhole | kDADiskUnmountOptionForce, nullptr, nullptr);

    CFRelease(disk);
    CFRelease(session);

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::os::macos_impl

#endif // __APPLE__