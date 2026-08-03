/**
 * @file macos_sysctl.cpp
 * @brief macOS Low-Level IOCTL & Sysctl Hardware Geometry Interface.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(__APPLE__)

#include <sys/ioctl.h>
#include <sys/disk.h>
#include <unistd.h>
#include <cstdint>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::os::macos_impl {

/**
 * @brief Reçoit les métadonnées de secteur via les ioctls BSD DKIOCGETBLOCKSIZE et DKIOCGETBLOCKCOUNT.
 */
diskron_error_t query_macos_disk_geometry(int fd, diskron_block_geometry_t* out_geometry) {
    if (fd < 0 || !out_geometry) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    uint32_t block_size = 0;
    uint64_t block_count = 0;

    if (::ioctl(fd, DKIOCGETBLOCKSIZE, &block_size) != 0) {
        return DISKRON_ERR_IO_FAILURE;
    }

    if (::ioctl(fd, DKIOCGETBLOCKCOUNT, &block_count) != 0) {
        return DISKRON_ERR_IO_FAILURE;
    }

    out_geometry->logical_sector_size = block_size;
    out_geometry->physical_sector_size = block_size;
    out_geometry->total_sectors = block_count;
    out_geometry->alignment_offset = 0;

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::os::macos_impl

#endif // __APPLE__