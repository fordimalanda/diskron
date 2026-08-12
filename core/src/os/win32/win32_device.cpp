/**
 * @file win32_device.cpp
 * @brief Win32 Direct Disk I/O & Storage Device Control Interface.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(_WIN32)

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <winioctl.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>

#include "diskron/errors.h"
#include "diskron/types.h"
#include "diskron/diskron.h"

namespace diskron::core::os::win32 {
bool is_running_as_admin();
}

extern "C" {

DISKRON_API diskron_error_t diskron_init(void) {
    if (!diskron::core::os::win32::is_running_as_admin()) {
        return DISKRON_ERR_ACCESS_DENIED;
    }
    return DISKRON_SUCCESS;
}

DISKRON_API void diskron_shutdown(void) {
    // Nettoyage des ressources Win32 si nécessaire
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

    uint32_t found_count = 0;
    for (uint32_t i = 0; i < 32 && found_count < max_devices; ++i) {
        char path[64];
        std::snprintf(path, sizeof(path), "\\\\.\\PhysicalDrive%u", i);

        HANDLE h_device = ::CreateFileA(
            path,
            GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            NULL,
            OPEN_EXISTING,
            0,
            NULL
        );

        if (h_device == INVALID_HANDLE_VALUE) {
            continue;
        }

        diskron_device_info_t& dev_info = devices[found_count];
        std::memset(&dev_info, 0, sizeof(diskron_device_info_t));

        std::strncpy(dev_info.device_path, path, DISKRON_MAX_PATH_LEN - 1);
        std::snprintf(dev_info.model, DISKRON_MAX_NAME_LEN, "Physical Drive %u", i);
        dev_info.sector_size = 512;

        DISK_GEOMETRY_EX geom{};
        DWORD bytes_returned = 0;
        if (::DeviceIoControl(h_device, IOCTL_DISK_GET_DRIVE_GEOMETRY_EX, NULL, 0, &geom, sizeof(geom), &bytes_returned, NULL)) {
            dev_info.size_in_bytes = geom.DiskSize.QuadPart;
            if (geom.Geometry.BytesPerSector > 0) {
                dev_info.sector_size = geom.Geometry.BytesPerSector;
            }
        }

        ::CloseHandle(h_device);
        found_count++;
    }

    *out_device_count = found_count;
    return DISKRON_SUCCESS;
}

} // extern "C"

namespace diskron::core::os::win32 {

class Win32Device {
private:
    HANDLE h_device_{ INVALID_HANDLE_VALUE };
    std::string device_path_;

public:
    explicit Win32Device(std::string device_path) 
        : device_path_(std::move(device_path)) {}

    ~Win32Device() {
        close();
    }

    // Interdire la copie pour éviter d'avoir plusieurs handles ouverts sur le même disque
    Win32Device(const Win32Device&) = delete;
    Win32Device& operator=(const Win32Device&) = delete;

    /**
     * @brief Ouvre le disque brut en mode Direct I/O (Bypassing Windows File Cache)
     */
    diskron_error_t open(bool read_only) {
        DWORD access = GENERIC_READ;
        if (!read_only) {
            access |= GENERIC_WRITE;
        }

        DWORD share_mode = FILE_SHARE_READ | FILE_SHARE_WRITE;
        
        h_device_ = ::CreateFileA(
            device_path_.c_str(),
            access,
            share_mode,
            NULL,
            OPEN_EXISTING,
            FILE_FLAG_NO_BUFFERING | FILE_FLAG_WRITE_THROUGH,
            NULL
        );

        if (h_device_ == INVALID_HANDLE_VALUE) {
            DWORD err = ::GetLastError();
            if (err == ERROR_ACCESS_DENIED) {
                return DISKRON_ERR_ACCESS_DENIED;
            }
            if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) {
                return DISKRON_ERR_DEVICE_NOT_FOUND;
            }
            return DISKRON_ERR_IO_FAILURE;
        }

        return DISKRON_SUCCESS;
    }

    /**
     * @brief Verrouille et démonte le volume pour autoriser l'écriture directe d'une table de partition.
     */
    diskron_error_t lock_and_dismount() {
        if (h_device_ == INVALID_HANDLE_VALUE) return DISKRON_ERR_DEVICE_NOT_FOUND;

        DWORD bytes_returned = 0;
        BOOL result = ::DeviceIoControl(
            h_device_,
            FSCTL_LOCK_VOLUME,
            NULL, 0,
            NULL, 0,
            &bytes_returned,
            NULL
        );

        if (!result) {
            return DISKRON_ERR_DEVICE_BUSY;
        }

        result = ::DeviceIoControl(
            h_device_,
            FSCTL_DISMOUNT_VOLUME,
            NULL, 0,
            NULL, 0,
            &bytes_returned,
            NULL
        );

        return result ? DISKRON_SUCCESS : DISKRON_ERR_IO_FAILURE;
    }

    /**
     * @brief Écrit un tampon de mémoire aligné sur un LBA spécifique.
     */
    diskron_error_t write_sectors(uint64_t start_lba, const uint8_t* buffer, size_t sector_count, uint32_t sector_size) {
        if (h_device_ == INVALID_HANDLE_VALUE) return DISKRON_ERR_DEVICE_NOT_FOUND;

        LARGE_INTEGER offset;
        offset.QuadPart = static_cast<LONGLONG>(start_lba) * sector_size;

        if (!::SetFilePointerEx(h_device_, offset, NULL, FILE_BEGIN)) {
            return DISKRON_ERR_IO_FAILURE;
        }

        DWORD bytes_to_write = static_cast<DWORD>(sector_count * sector_size);
        DWORD bytes_written = 0;

        BOOL result = ::WriteFile(
            h_device_,
            buffer,
            bytes_to_write,
            &bytes_written,
            NULL
        );

        if (!result || bytes_written != bytes_to_write) {
            return DISKRON_ERR_IO_FAILURE;
        }

        return DISKRON_SUCCESS;
    }

    void close() {
        if (h_device_ != INVALID_HANDLE_VALUE) {
            DWORD bytes_returned = 0;
            ::DeviceIoControl(h_device_, FSCTL_UNLOCK_VOLUME, NULL, 0, NULL, 0, &bytes_returned, NULL);
            ::CloseHandle(h_device_);
            h_device_ = INVALID_HANDLE_VALUE;
        }
    }
};

} // namespace diskron::core::os::win32

#endif // _WIN32