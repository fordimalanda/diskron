/**
 * @file macos_device.cpp
 * @brief macOS Implementation for Low-Level Storage Management using IOKit & DiskArbitration.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include "diskron/diskron.h"

#if defined(__APPLE__)

#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/storage/IOMedia.h>
#include <IOKit/storage/IOBlockStorageDevice.h>
#include <DiskArbitration/DiskArbitration.h>

#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/disk.h>
#include <fcntl.h>
#include <unistd.h>

#include <vector>
#include <string>
#include <format>
#include <cstring>

// Compatibilité macOS SDK (kIOMainPortDefault remplace kIOMasterPortDefault depuis macOS 12)
#ifndef kIOMainPortDefault
#define kIOMainPortDefault kIOMasterPortDefault
#endif

namespace diskron::os::macos_impl {

/**
 * @brief Verifies if the process is running with elevated (root/sudo) privileges.
 */
bool is_running_as_root() noexcept {
    return geteuid() == 0;
}

/**
 * @brief Opens a raw character device (/dev/rdiskX) with direct non-buffered access.
 */
int open_raw_device(const char* raw_device_path, bool read_write) noexcept {
    int flags = (read_write ? O_RDWR : O_RDONLY) | O_EXCL;
    return open(raw_device_path, flags);
}

} // namespace diskron::os::macos_impl

/* ========================================================================== */
/* C-API Exports Implementations for macOS                                     */
/* ========================================================================== */

extern "C" {

DISKRON_API diskron_error_t diskron_init(void) {
    if (!diskron::os::macos_impl::is_running_as_root()) {
        return DISKRON_ERR_ACCESS_DENIED; // Requiert sudo sur macOS
    }
    return DISKRON_SUCCESS;
}

DISKRON_API void diskron_shutdown(void) {
    // Nettoyage des sessions DiskArbitration le cas échéant
}

DISKRON_API diskron_error_t diskron_format_device(
    const char* device_path,
    diskron_erase_method_t method,
    diskron_progress_callback_t callback,
    void* user_data
) {
    (void)device_path;
    (void)method;
    (void)callback;
    (void)user_data;
    return DISKRON_ERR_UNKNOWN;
}

DISKRON_API diskron_error_t diskron_create_partition_table(
    const char* device_path,
    diskron_partition_style_t style
) {
    (void)device_path;
    (void)style;
    return DISKRON_ERR_UNKNOWN;
}

DISKRON_API diskron_error_t diskron_enumerate_devices(
    diskron_device_info_t* devices,
    uint32_t max_devices,
    uint32_t* out_device_count
) {
    if (!devices || !out_device_count || max_devices == 0) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    CFMutableDictionaryRef matching_dict = IOServiceMatching(kIOMediaClass);
    if (!matching_dict) {
        return DISKRON_ERR_UNKNOWN;
    }

    // Filtrer uniquement pour les médias de niveau Whole Disk (Disques physiques entiers, pas les partitions)
    CFDictionaryAddValue(matching_dict, CFSTR(kIOMediaWholeKey), kCFBooleanTrue);

    io_iterator_t drive_iterator;
    kern_return_t kr = IOServiceGetMatchingServices(kIOMainPortDefault, matching_dict, &drive_iterator);
    if (kr != KERN_SUCCESS) {
        return DISKRON_ERR_UNKNOWN;
    }

    io_object_t drive_obj;
    uint32_t found_count = 0;

    while ((drive_obj = IOIteratorNext(drive_iterator)) != 0 && found_count < max_devices) {
        diskron_device_info_t& dev_info = devices[found_count];
        std::memset(&dev_info, 0, sizeof(diskron_device_info_t));

        // 1. Récupération du chemin BSD (ex: "disk0", "disk1") -> On construit "/dev/rdiskX" pour du Raw I/O
        CFStringRef bsd_name = static_cast<CFStringRef>(
            IORegistryEntryCreateCFProperty(drive_obj, CFSTR(kIOBSDNameKey), kCFAllocatorDefault, 0)
        );

        if (bsd_name) {
            char bsd_buf[64] = {0};
            if (CFStringGetCString(bsd_name, bsd_buf, sizeof(bsd_buf), kCFStringEncodingUTF8)) {
                std::string full_path = std::format("/dev/r{}", bsd_buf);
                std::strncpy(dev_info.device_path, full_path.c_str(), DISKRON_MAX_PATH_LEN - 1);
            }
            CFRelease(bsd_name);
        }

        // 2. Taille totale du disque
        CFNumberRef size_ref = static_cast<CFNumberRef>(
            IORegistryEntryCreateCFProperty(drive_obj, CFSTR(kIOMediaSizeKey), kCFAllocatorDefault, 0)
        );
        if (size_ref) {
            uint64_t disk_size = 0;
            CFNumberGetValue(size_ref, kCFNumberSInt64Type, &disk_size);
            dev_info.size_in_bytes = disk_size;
            CFRelease(size_ref);
        }

        // 3. Taille des secteurs physiques/logiques
        CFNumberRef block_size_ref = static_cast<CFNumberRef>(
            IORegistryEntryCreateCFProperty(drive_obj, CFSTR(kIOMediaPreferredBlockSizeKey), kCFAllocatorDefault, 0)
        );
        if (block_size_ref) {
            uint32_t sector_sz = 0;
            CFNumberGetValue(block_size_ref, kCFNumberSInt32Type, &sector_sz);
            dev_info.sector_size = sector_sz;
            CFRelease(block_size_ref);
        }

        // 4. Extraction des métadonnées constructeur via IORegistry (Device Characteristics)
        io_object_t parent_obj;
        if (IORegistryEntryGetParentEntry(drive_obj, kIOServicePlane, &parent_obj) == KERN_SUCCESS) {
            CFDictionaryRef dev_characteristics = static_cast<CFDictionaryRef>(
                IORegistryEntrySearchCFProperty(
                    parent_obj, kIOServicePlane, CFSTR("Device Characteristics"), kCFAllocatorDefault, kIORegistryIterateRecursively
                )
            );

            if (dev_characteristics) {
                CFStringRef model_ref = static_cast<CFStringRef>(
                    CFDictionaryGetValue(dev_characteristics, CFSTR("Product Name"))
                );
                if (model_ref) {
                    char model_buf[128] = {0};
                    if (CFStringGetCString(model_ref, model_buf, sizeof(model_buf), kCFStringEncodingUTF8)) {
                        std::strncpy(dev_info.model, model_buf, DISKRON_MAX_NAME_LEN - 1);
                    }
                }

                CFStringRef serial_ref = static_cast<CFStringRef>(
                    CFDictionaryGetValue(dev_characteristics, CFSTR("Serial Number"))
                );
                if (serial_ref) {
                    char serial_buf[128] = {0};
                    if (CFStringGetCString(serial_ref, serial_buf, sizeof(serial_buf), kCFStringEncodingUTF8)) {
                        std::strncpy(dev_info.serial_number, serial_buf, DISKRON_MAX_SERIAL_LEN - 1);
                    }
                }

                CFRelease(dev_characteristics);
            }

            IOObjectRelease(parent_obj);
        }

        if (std::strlen(dev_info.model) == 0) {
            std::strncpy(dev_info.model, "macOS Storage Device", DISKRON_MAX_NAME_LEN - 1);
        }

        found_count++;
        IOObjectRelease(drive_obj);
    }

    IOObjectRelease(drive_iterator);
    *out_device_count = found_count;
    return DISKRON_SUCCESS;
}

} // extern "C"

#endif // __APPLE__