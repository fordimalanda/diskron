/**
 * @file fat32_builder.cpp
 * @brief Raw FAT32 Filesystem Layout Generator & Formatter.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::fs {

#pragma pack(push, 1)
// cppcheck-suppress unusedStructMember
struct FAT32_BootSector {
    // cppcheck-suppress unusedStructMember
    uint8_t  jmp_boot[3]{ 0xEB, 0x58, 0x90 };
    // cppcheck-suppress unusedStructMember
    char     oem_name[8]{ 'M', 'S', 'W', 'I', 'N', '4', '.', '1' };
    uint16_t bytes_per_sector;
    uint8_t  sectors_per_cluster;
    uint16_t reserved_sector_count{ 32 };
    // cppcheck-suppress unusedStructMember
    uint8_t  num_fats{ 2 };
    // cppcheck-suppress unusedStructMember
    uint16_t root_entry_count{ 0 };
    // cppcheck-suppress unusedStructMember
    uint16_t total_sectors_16{ 0 };
    // cppcheck-suppress unusedStructMember
    uint8_t  media_type{ 0xF8 };
    // cppcheck-suppress unusedStructMember
    uint16_t fat_size_16{ 0 };
    // cppcheck-suppress unusedStructMember
    uint16_t sectors_per_track{ 63 };
    // cppcheck-suppress unusedStructMember
    uint16_t num_heads{ 255 };
    // cppcheck-suppress unusedStructMember
    uint32_t hidden_sectors{ 0 };
    uint32_t total_sectors_32;
    
    // Structure étendue FAT32 (EBPB)
    uint32_t fat_size_32;
    // cppcheck-suppress unusedStructMember
    uint16_t ext_flags{ 0 };
    // cppcheck-suppress unusedStructMember
    uint16_t fs_version{ 0 };
    // cppcheck-suppress unusedStructMember
    uint32_t root_cluster{ 2 };
    // cppcheck-suppress unusedStructMember
    uint16_t fs_info_sector{ 1 };
    // cppcheck-suppress unusedStructMember
    uint16_t backup_boot_sector{ 6 };
    // cppcheck-suppress unusedStructMember
    uint8_t  reserved[12]{ 0 };
    // cppcheck-suppress unusedStructMember
    uint8_t  drive_number{ 0x80 };
    // cppcheck-suppress unusedStructMember
    uint8_t  reserved1{ 0 };
    // cppcheck-suppress unusedStructMember
    uint8_t  boot_signature{ 0x29 };
    // cppcheck-suppress unusedStructMember
    uint32_t volume_id{ 0x12345678 };
    char     volume_label[11];
    // cppcheck-suppress unusedStructMember
    char     fs_type[8]{ 'F', 'A', 'T', '3', '2', ' ', ' ', ' ' };
    // cppcheck-suppress unusedStructMember
    uint8_t  boot_code[420]{ 0 };
    // cppcheck-suppress unusedStructMember
    uint16_t signature{ 0xAA55 };
};
#pragma pack(pop)

/**
 * @brief Génère l'image binaire du secteur de démarrage FAT32.
 */
diskron_error_t build_fat32_boot_sector(
    uint64_t total_sectors,
    uint32_t sector_size,
    const char* volume_label,
    uint8_t* out_buffer,
    size_t buffer_size
) {
    if (!out_buffer || buffer_size < sector_size) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    std::memset(out_buffer, 0, buffer_size);
    auto* bs = reinterpret_cast<FAT32_BootSector*>(out_buffer);

    bs->bytes_per_sector = static_cast<uint16_t>(sector_size);
    bs->sectors_per_cluster = 8; // 4 KB clusters pour des secteurs de 512B
    bs->total_sectors_32 = static_cast<uint32_t>(total_sectors);

    // Calcul simplifiée de la taille de la table FAT (FAT Size 32)
    uint64_t data_sectors = total_sectors - bs->reserved_sector_count;
    uint32_t fat_entries = static_cast<uint32_t>(data_sectors / bs->sectors_per_cluster);
    bs->fat_size_32 = (fat_entries * 4 + sector_size - 1) / sector_size;

    // Nom du volume (remplissage à 11 caractères par des espaces)
    std::memset(bs->volume_label, ' ', 11);
    if (volume_label) {
        size_t len = std::min(std::strlen(volume_label), static_cast<size_t>(11));
        std::memcpy(bs->volume_label, volume_label, len);
    }

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::fs