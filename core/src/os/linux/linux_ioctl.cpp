/**
 * @file linux_ioctl.cpp
 * @brief Low-level Linux IOCTL Operations for Block Devices.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(__linux__) && !defined(__ANDROID__)

#include <sys/ioctl.h>
#include <linux/fs.h>
#include <unistd.h>
#include <cstdint>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::os::linux_impl {

/**
 * @brief Interroge le descripteur de fichier d'un bloc Linux pour récupérer sa géométrie.
 */
diskron_error_t query_block_geometry(int fd, diskron_block_geometry_t* out_geometry) {
    if (fd < 0 || !out_geometry) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    uint64_t size_bytes = 0;
    uint32_t logical_sector_sz = 0;
    uint32_t physical_sector_sz = 0;

    if (::ioctl(fd, BLKGETSIZE64, &size_bytes) != 0) {
        return DISKRON_ERR_IO_FAILURE;
    }

    if (::ioctl(fd, BLKSSZGET, &logical_sector_sz) != 0) {
        logical_sector_sz = 512;
    }

    if (::ioctl(fd, BLKPBSZGET, &physical_sector_sz) != 0) {
        physical_sector_sz = logical_sector_sz;
    }

    out_geometry->logical_sector_size = logical_sector_sz;
    out_geometry->physical_sector_size = physical_sector_sz;
    out_geometry->total_sectors = size_bytes / logical_sector_sz;
    out_geometry->alignment_offset = 0;

    return DISKRON_SUCCESS;
}

/**
 * @brief Purge le cache de blocs du noyau Linux pour s'assurer que les écritures directes sont effectives.
 */
diskron_error_t flush_block_device_cache(int fd) {
    if (fd < 0) return DISKRON_ERR_INVALID_ARGUMENT;

    if (::ioctl(fd, BLKFLSBUF, 0) != 0) {
        return DISKRON_ERR_IO_FAILURE;
    }

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::os::linux_impl

#endif // __linux__