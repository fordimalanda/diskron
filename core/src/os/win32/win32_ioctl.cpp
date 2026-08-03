/**
 * @file win32_ioctl.cpp
 * @brief Win32 DeviceIoControl Wrapper for Hardware Query Operations.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(_WIN32)

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <winioctl.h>
#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::os::win32 {

/**
 * @brief Extrait la géométrie physique (taille de secteur, nombre total de secteurs) via IOCTL.
 */
diskron_error_t query_disk_geometry(HANDLE h_device, diskron_block_geometry_t* out_geometry) {
    if (h_device == INVALID_HANDLE_VALUE || !out_geometry) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    DISK_GEOMETRY_EX disk_geo{};
    DWORD bytes_returned = 0;

    BOOL result = ::DeviceIoControl(
        h_device,
        IOCTL_DISK_GET_DRIVE_GEOMETRY_EX,
        NULL, 0,
        &disk_geo, sizeof(disk_geo),
        &bytes_returned,
        NULL
    );

    if (!result) {
        return DISKRON_ERR_IO_FAILURE;
    }

    out_geometry->logical_sector_size = disk_geo.Geometry.BytesPerSector;
    out_geometry->total_sectors = disk_geo.DiskSize.QuadPart / disk_geo.Geometry.BytesPerSector;
    out_geometry->physical_sector_size = disk_geo.Geometry.BytesPerSector; // Par défaut, affiné avec STORAGE_ACCESS_ALIGNMENT_DESCRIPTOR si nécessaire
    out_geometry->alignment_offset = 0;

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::os::win32

#endif // _WIN32