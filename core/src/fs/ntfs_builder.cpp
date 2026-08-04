/**
 * @file ntfs_builder.cpp
 * @brief Raw NTFS Boot Sector (VBR) & Master File Table (MFT) Header Generator.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <cstring>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::fs {

#pragma pack(push, 1)
// cppcheck-suppress unusedStructMember
struct NTFS_BootSector {
    // cppcheck-suppress unusedStructMember
    uint8_t  jmp_instruction[3]{ 0xEB, 0x52, 0x90 };
    // cppcheck-suppress unusedStructMember
    char     oem_id[8]{ 'N', 'T', 'F', 'S', ' ', ' ', ' ', ' ' };
    uint16_t bytes_per_sector;
    uint8_t  sectors_per_cluster;
    // cppcheck-suppress unusedStructMember
    uint16_t reserved_sectors{ 0 };
    // cppcheck-suppress unusedStructMember
    uint8_t  always_zero1{ 0 };
    // cppcheck-suppress unusedStructMember
    uint16_t always_zero2{ 0 };
    // cppcheck-suppress unusedStructMember
    uint16_t always_zero3{ 0 };
    // cppcheck-suppress unusedStructMember
    uint8_t  media_descriptor{ 0xF8 };
    // cppcheck-suppress unusedStructMember
    uint16_t always_zero4{ 0 };
    // cppcheck-suppress unusedStructMember
    uint16_t sectors_per_track{ 63 };
    // cppcheck-suppress unusedStructMember
    uint16_t number_of_heads{ 255 };
    // cppcheck-suppress unusedStructMember
    uint32_t hidden_sectors{ 0 };
    // cppcheck-suppress unusedStructMember
    uint32_t total_sectors_32{ 0 };
    // cppcheck-suppress unusedStructMember
    uint32_t unknown1{ 0x80000000 };
    uint64_t total_sectors_64;
    uint64_t mft_lcn;        // Logical Cluster Number de la $MFT
    uint64_t mft_mirr_lcn;   // LCN du miroir $MFTMirr
    // cppcheck-suppress unusedStructMember
    int8_t   clusters_per_mft_record{ -10 }; // 2^-(-10) = 1024 bytes par enregistrement MFT
    // cppcheck-suppress unusedStructMember
    uint8_t  clusters_per_index_buffer{ 1 };
    // cppcheck-suppress unusedStructMember
    uint8_t  unknown2[3]{ 0 };
    // cppcheck-suppress unusedStructMember
    uint64_t volume_serial_number{ 0x0123456789ABCDEF };
    // cppcheck-suppress unusedStructMember
    uint32_t checksum{ 0 };
    // cppcheck-suppress unusedStructMember
    uint8_t  boot_code[426]{ 0 };
    // cppcheck-suppress unusedStructMember
    uint16_t boot_signature{ 0xAA55 };
};
#pragma pack(pop)

/**
 * @brief Génère le secteur de démarrage VBR d'un volume NTFS.
 */
diskron_error_t build_ntfs_boot_sector(
    uint64_t total_sectors,
    uint32_t sector_size,
    uint8_t* out_buffer,
    size_t buffer_size
) {
    if (!out_buffer || buffer_size < sector_size) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    std::memset(out_buffer, 0, buffer_size);
    auto* bs = reinterpret_cast<NTFS_BootSector*>(out_buffer);

    bs->bytes_per_sector = static_cast<uint16_t>(sector_size);
    bs->sectors_per_cluster = 8; // 4096-byte clusters pour secteurs 512B
    bs->total_sectors_64 = total_sectors;

    // Emplacement de la Master File Table ($MFT) par défaut au milieu du volume
    uint64_t total_clusters = total_sectors / bs->sectors_per_cluster;
    bs->mft_lcn = total_clusters / 16;       // LCN pour $MFT
    bs->mft_mirr_lcn = total_clusters / 2;  // LCN pour $MFTMirr

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::fs