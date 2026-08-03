/**
 * @file win32_device.cpp
 * @brief Windows Implementation for Low-Level Raw Storage Device Management.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include "diskron/diskron.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winioctl.h>
#include <setupapi.h>
#include <cfgmgr32.h>

#include <vector>
#include <string>
#include <format>
#include <cstring>

namespace diskron::os::win32 {

/**
 * @brief Verifies if the current process running context has Administrator privileges.
 */
bool is_running_as_admin() noexcept {
    BOOL is_admin = FALSE;
    PSID admin_group = nullptr;
    SID_IDENTIFIER_AUTHORITY nt_authority = SECURITY_NT_AUTHORITY;

    if (AllocateAndInitializeSid(&nt_authority, 2, SECURITY_BUILTIN_DOMAIN_RID,
                                DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &admin_group)) {
        CheckTokenMembership(nullptr, admin_group, &is_admin);
        FreeSid(admin_group);
    }
    return is_admin == TRUE;
}

/**
 * @brief Opens a raw handle to a physical disk with Direct I/O permissions.
 */
HANDLE open_raw_disk_handle(const wchar_t* device_path, bool read_write) noexcept {
    DWORD access_flags = GENERIC_READ | (read_write ? GENERIC_WRITE : 0);
    DWORD share_flags = FILE_SHARE_READ | FILE_SHARE_WRITE;

    HANDLE handle = CreateFileW(
        device_path,
        access_flags,
        share_flags,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_NO_BUFFERING | FILE_FLAG_WRITE_THROUGH,
        nullptr
    );

    return handle;
}

} // namespace diskron::os::win32

/* ========================================================================== */
/* C-API Exports Implementations                                              */
/* ========================================================================== */

extern "C" {

DISKRON_API diskron_error_t diskron_init(void) {
    if (!diskron::os::win32::is_running_as_admin()) {
        return DISKRON_ERROR_ACCESS_DENIED; // Requiert "Exécuter en tant qu'administrateur"
    }
    return DISKRON_SUCCESS;
}

DISKRON_API void diskron_shutdown(void) {
    // Nettoyage des handles et structures globales Win32
}

DISKRON_API diskron_error_t diskron_enumerate_devices(
    diskron_device_info_t* devices,
    uint32_t max_devices,
    uint32_t* out_device_count
) {
    if (!devices || !out_device_count || max_devices == 0) {
        return DISKRON_ERROR_INVALID_PARAM;
    }

    uint32_t found_count = 0;

    // Énumération de \\.\PhysicalDrive0 jusqu'à PhysicalDrive31
    for (uint32_t drive_index = 0; drive_index < 32 && found_count < max_devices; ++drive_index) {
        std::wstring drive_path = std::format(L"\\\\.\\PhysicalDrive{}", drive_index);
        
        HANDLE h_disk = diskron::os::win32::open_raw_disk_handle(drive_path.c_str(), false);
        if (h_disk == INVALID_HANDLE_VALUE) {
            continue; // Le disque n'existe pas ou l'accès est refusé
        }

        diskron_device_info_t& dev = devices[found_count];
        std::memset(&dev, 0, sizeof(diskron_device_info_t));

        // Formater le chemin système ANSI
        std::string path_ansi = std::format("\\\\.\\PhysicalDrive{}", drive_index);
        std::strncpy(dev.device_path, path_ansi.c_str(), DISKRON_MAX_PATH_LEN - 1);

        // 1. Récupération des dimensions matérielles (Taille globale, taille de secteur)
        DISK_GEOMETRY_EX geometry_ex{};
        DWORD bytes_returned = 0;
        
        if (DeviceIoControl(h_disk, IOCTL_DISK_GET_DRIVE_GEOMETRY_EX, nullptr, 0,
                            &geometry_ex, sizeof(geometry_ex), &bytes_returned, nullptr)) {
            dev.size_in_bytes = static_cast<uint64_t>(geometry_ex.DiskSize.QuadPart);
            dev.sector_size = geometry_ex.Geometry.BytesPerSector;
        }

        // 2. Identification du type de Bus (NVMe, SATA, USB) et Modèle via Storage Query
        STORAGE_PROPERTY_QUERY query{};
        query.PropertyId = StorageDeviceProperty;
        query.QueryType = PropertyStandardQuery;

        BYTE buffer[1024] = {0};
        if (DeviceIoControl(h_disk, IOCTL_STORAGE_QUERY_PROPERTY, &query, sizeof(query),
                            buffer, sizeof(buffer), &bytes_returned, nullptr)) {
            auto* dev_desc = reinterpret_cast<STORAGE_DEVICE_DESCRIPTOR*>(buffer);

            // Type de bus
            switch (dev_desc->BusType) {
                case BusTypeNvme: dev.bus_type = DISKRON_BUS_NVME; break;
                case BusTypeSata: dev.bus_type = DISKRON_BUS_SATA; break;
                case BusTypeUsb:  dev.bus_type = DISKRON_BUS_USB; break;
                case BusTypeSas:  dev.bus_type = DISKRON_BUS_SCSI; break;
                case BusTypeSd:   dev.bus_type = DISKRON_BUS_SD_CARD; break;
                default:          dev.bus_type = DISKRON_BUS_UNKNOWN; break;
            }

            // Nom du Modèle
            if (dev_desc->ProductIdOffset > 0 && dev_desc->ProductIdOffset < bytes_returned) {
                const char* vendor = (dev_desc->VendorIdOffset > 0) ? reinterpret_cast<char*>(buffer + dev_desc->VendorIdOffset) : "";
                const char* product = reinterpret_cast<char*>(buffer + dev_desc->ProductIdOffset);
                std::string full_model = std::format("{} {}", vendor, product);
                std::strncpy(dev.model, full_model.c_str(), DISKRON_MAX_NAME_LEN - 1);
            }

            // Numéro de série
            if (dev_desc->SerialNumberOffset > 0 && dev_desc->SerialNumberOffset < bytes_returned) {
                const char* serial = reinterpret_cast<char*>(buffer + dev_desc->SerialNumberOffset);
                std::strncpy(dev.serial_number, serial, DISKRON_MAX_SERIAL_LEN - 1);
            }

            dev.is_removable = (dev_desc->RemovableMedia == TRUE);
        }

        CloseHandle(h_disk);
        found_count++;
    }

    *out_device_count = found_count;
    return DISKRON_SUCCESS;
}

} // extern "C"