/**
 * @file types.h
 * @brief Core Data Types & Memory Layout Definitions for DISKRON.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_TYPES_H
#define DISKRON_TYPES_H

#include <stdint.h>
#include <stdbool.h>

#pragma pack(push, 8)

/**
 * @brief Configuration d'alignement mémoire pour les tampons d'E/S directes (O_DIRECT / FILE_FLAG_NO_BUFFERING)
 */
#define DISKRON_SECTOR_SIZE_DEFAULT 512
#define DISKRON_SECTOR_SIZE_4K      4096
#define DISKRON_BUFFER_ALIGNMENT    4096

/**
 * @brief Drapeaux d'état d'un périphérique physique
 */
typedef enum diskron_device_flags_e {
    DISKRON_DEV_FLAG_NONE          = 0x00,
    DISKRON_DEV_FLAG_READ_ONLY     = 0x01,
    DISKRON_DEV_FLAG_REMOVABLE     = 0x02,
    DISKRON_DEV_FLAG_SYSTEM_DRIVE  = 0x04,
    DISKRON_DEV_FLAG_VIRTUAL       = 0x08,
    DISKRON_DEV_FLAG_TRIM_SUPPORT  = 0x10,
    DISKRON_DEV_FLAG_SMART_CAPABLE = 0x20
} diskron_device_flags_t;

/**
 * @brief Représentation d'un bloc physique/logique sur le disque
 */
typedef struct diskron_block_geometry_s {
    uint64_t total_sectors;
    uint32_t logical_sector_size;
    uint32_t physical_sector_size;
    uint32_t alignment_offset;
} diskron_block_geometry_t;

/**
 * @brief Metadonnées détaillées d'une partition
 */
typedef struct diskron_partition_entry_s {
    uint32_t partition_number;
    uint64_t start_offset_bytes;
    uint64_t length_bytes;
    uint64_t start_lba;
    uint64_t end_lba;
    uint8_t  type_uuid[16];        // UUID pour tables GPT (128 bits)
    uint8_t  partition_uuid[16];   // Unique Partition GUID
    char     filesystem_type[16];  // "NTFS", "ext4", "FAT32", "APFS", etc.
    char     volume_name[64];
    bool     is_bootable;
    bool     is_read_only;
} diskron_partition_entry_t;

#pragma pack(pop)

#endif // DISKRON_TYPES_H