/**
 * @file ext4_builder.cpp
 * @brief Raw EXT4 Filesystem Superblock & Group Descriptor Generator.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <cstring>
#include <algorithm>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::fs {

#pragma pack(push, 1)
struct EXT4_SuperBlock {
    uint32_t s_inodes_count;
    uint32_t s_blocks_count_lo;
    uint32_t s_r_blocks_count_lo;
    uint32_t s_free_blocks_count_lo;
    uint32_t s_free_inodes_count;
    uint32_t s_first_data_block{ 0 };
    uint32_t s_log_block_size{ 2 }; // 1024 << 2 = 4096 octets par bloc
    uint32_t s_log_cluster_size{ 2 };
    uint32_t s_blocks_per_group{ 32768 };
    uint32_t s_clusters_per_group{ 32768 };
    uint32_t s_inodes_per_group{ 8192 };
    uint32_t s_mtime{ 0 };
    uint32_t s_wtime{ 0 };
    uint16_t s_mnt_count{ 0 };
    uint16_t s_max_mnt_count{ 65535 };
    uint16_t s_magic{ 0xEF53 }; // Signature EXT2/3/4 Magic Number
    uint16_t s_state{ 1 };      // 1 = Cleanly unmounted
    uint16_t s_errors{ 1 };     // 1 = Continue execution on errors
    uint16_t s_minor_rev_level{ 0 };
    uint32_t s_lastcheck{ 0 };
    uint32_t s_checkinterval{ 0 };
    uint32_t s_creator_os{ 0 };  // 0 = Linux
    uint32_t s_rev_level{ 1 };   // 1 = Dynamic Inode sizes
    uint16_t s_def_resuid{ 0 };
    uint16_t s_def_resgid{ 0 };
    
    // Champs spécifiques EXT4 (Extent Tree, 64-bit support)
    uint32_t s_first_ino{ 11 };
    uint16_t s_inode_size{ 256 };
    uint16_t s_block_group_nr{ 0 };
    uint32_t s_feature_compat{ 0x3C };   // HAS_JOURNAL | RESIZE_INODE | DIR_INDEX
    uint32_t s_feature_incompat{ 0x240 }; // FILETYPE | EXTENTS
    uint32_t s_feature_ro_compat{ 0x77 }; // SPARSE_SUPER | LARGE_FILE | HUGE_FILE | EXTRA_ISIZE
    uint8_t  s_uuid[16]{ 0x44, 0x49, 0x53, 0x4B, 0x52, 0x4F, 0x4E, 0x2D, 0x45, 0x58, 0x54, 0x34, 0x00, 0x00, 0x00, 0x01 };
    char     s_volume_name[16];
    uint8_t  padding[788]{ 0 };
};
#pragma pack(pop)

/**
 * @brief Génère le Superbloc EXT4 situé à l'offset 1024 octets de la partition.
 */
diskron_error_t build_ext4_superblock(
    uint64_t total_bytes,
    const char* volume_name,
    uint8_t* out_buffer,
    size_t buffer_size
) {
    if (!out_buffer || buffer_size < sizeof(EXT4_SuperBlock)) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    std::memset(out_buffer, 0, buffer_size);
    auto* sb = reinterpret_cast<EXT4_SuperBlock*>(out_buffer);

    uint64_t block_size = 4096;
    uint32_t total_blocks = static_cast<uint32_t>(total_bytes / block_size);
    
    sb->s_blocks_count_lo = total_blocks;
    sb->s_free_blocks_count_lo = total_blocks - 100; // Espace réservé initial
    sb->s_inodes_count = (total_blocks / 4);
    sb->s_free_inodes_count = sb->s_inodes_count - 11; // 11 premiers inodes système réservés

    std::memset(sb->s_volume_name, 0, 16);
    if (volume_name) {
        size_t len = std::min(std::strlen(volume_name), static_cast<size_t>(15));
        std::memcpy(sb->s_volume_name, volume_name, len);
    }

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::fs