/**
 * @file linux_device.cpp
 * @brief Linux Implementation for Low-Level Raw Storage Device Management.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include "diskron/diskron.h"

#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <linux/fs.h>
#include <libudev.h>

#include <vector>
#include <string>
#include <format>
#include <cstring>

namespace diskron::os::linux_impl {

/**
 * @brief Verifies if the process is executing with root / superuser privileges.
 */
bool is_running_as_root() noexcept {
    return geteuid() == 0;
}

/**
 * @brief Opens a raw file descriptor to a physical Linux block device.
 * @details Uses O_DIRECT to bypass Linux page cache for raw I/O.
 */
int open_raw_block_device(const char* device_path, bool read_write) noexcept {
    int flags = (read_write ? O_RDWR : O_RDONLY) | O_DIRECT | O_EXCL;
    return open(device_path, flags);
}

} // namespace diskron::os::linux_impl

/* ========================================================================== */
/* C-API Exports Implementations for Linux                                     */
/* ========================================================================== */

#if defined(__linux__) && !defined(__ANDROID__)

extern "C" {

DISKRON_API diskron_error_t diskron_init(void) {
    if (!diskron::os::linux_impl::is_running_as_root()) {
        return DISKRON_ERR_ACCESS_DENIED; // Droits root (sudo) requis
    }
    return DISKRON_SUCCESS;
}

DISKRON_API void diskron_shutdown(void) {
    // Nettoyage des sous-systèmes Linux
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

    struct udev* udev_ctx = udev_new();
    if (!udev_ctx) {
        return DISKRON_ERR_UNKNOWN;
    }

    struct udev_enumerate* enumerate = udev_enumerate_new(udev_ctx);
    udev_enumerate_add_match_subsystem(enumerate, "block");
    udev_enumerate_add_match_property(enumerate, "DEVTYPE", "disk");
    udev_enumerate_scan_devices(enumerate);

    struct udev_list_entry* devices_list = udev_enumerate_get_list_entry(enumerate);
    struct udev_list_entry* dev_list_entry = nullptr;

    uint32_t found_count = 0;

    udev_list_entry_foreach(dev_list_entry, devices_list) {
        if (found_count >= max_devices) break;

        const char* path = udev_list_entry_get_name(dev_list_entry);
        struct udev_device* dev = udev_device_new_from_syspath(udev_ctx, path);
        if (!dev) continue;

        const char* devnode = udev_device_get_devnode(dev);
        if (!devnode) {
            udev_device_unref(dev);
            continue;
        }

        // Ignorer les périphériques de boucle (loopback) et les ramdisks
        std::string dev_path_str(devnode);
        if (dev_path_str.find("/dev/loop") != std::string::npos ||
            dev_path_str.find("/dev/ram") != std::string::npos) {
            udev_device_unref(dev);
            continue;
        }

        diskron_device_info_t& target_info = devices[found_count];
        std::memset(&target_info, 0, sizeof(diskron_device_info_t));

        std::strncpy(target_info.device_path, devnode, DISKRON_MAX_PATH_LEN - 1);

        // Récupération des propriétés du modèle / fabriquant via Udev
        const char* model = udev_device_get_property_value(dev, "ID_MODEL");
        const char* vendor = udev_device_get_property_value(dev, "ID_VENDOR");
        const char* serial = udev_device_get_property_value(dev, "ID_SERIAL_SHORT");
        const char* bus = udev_device_get_property_value(dev, "ID_BUS");

        char model_buf[DISKRON_MAX_NAME_LEN];
        std::snprintf(model_buf, sizeof(model_buf), "%s %s",
            vendor ? vendor : "", model ? model : "Generic Storage");
        std::string full_model(model_buf);
        std::strncpy(target_info.model, full_model.c_str(), DISKRON_MAX_NAME_LEN - 1);

        if (serial) {
            std::strncpy(target_info.serial_number, serial, DISKRON_MAX_SERIAL_LEN - 1);
        }

        // Détection du type de bus
        if (dev_path_str.find("/dev/nvme") != std::string::npos) {
            target_info.bus_type = DISKRON_BUS_NVME;
        } else if (bus) {
            std::string bus_str(bus);
            if (bus_str == "usb") target_info.bus_type = DISKRON_BUS_USB;
            else if (bus_str == "ata" || bus_str == "scsi") target_info.bus_type = DISKRON_BUS_SATA;
        }

        // Lecture des dimensions physiques réelles via IOCTL
        int fd = open(devnode, O_RDONLY | O_NONBLOCK);
        if (fd >= 0) {
            uint64_t disk_bytes = 0;
            uint32_t sector_sz = 0;

            if (ioctl(fd, BLKGETSIZE64, &disk_bytes) == 0) {
                target_info.size_in_bytes = disk_bytes;
            }

            if (ioctl(fd, BLKSSZGET, &sector_sz) == 0) {
                target_info.sector_size = sector_sz;
            } else {
                target_info.sector_size = 512; // Valeur par défaut si non disponible
            }

            close(fd);
        }

        found_count++;
        udev_device_unref(dev);
    }

    udev_enumerate_unref(enumerate);
    udev_unref(udev_ctx);

    *out_device_count = found_count;
    return DISKRON_SUCCESS;
}

} // extern "C"

#endif // __linux__