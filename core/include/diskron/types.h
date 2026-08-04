/**
 * @file types.h
 * @brief Core Data Types & Memory Layout Definitions for DISKRON.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_TYPES_H
#define DISKRON_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Configuration d'alignement memoire pour les tampons d'E/S directes (O_DIRECT / FILE_FLAG_NO_BUFFERING)
 */
#define DISKRON_SECTOR_SIZE_DEFAULT 512
#define DISKRON_SECTOR_SIZE_4K      4096
#define DISKRON_BUFFER_ALIGNMENT    4096

/**
 * @brief Drapeaux d'etat d'un peripherique physique
 */
typedef enum diskron_device_flags_e {
    DISKRON_DEV_FLAG_NONE          = 0x00,
    DISKRON_DEV_FLAG_READ_ONLY     = 0x01,
    DISKRON_DEV_FLAG_REMOVABLE    = 0x02,
    DISKRON_DEV_FLAG_SYSTEM_DRIVE  = 0x04,
    DISKRON_DEV_FLAG_VIRTUAL       = 0x08,
    DISKRON_DEV_FLAG_TRIM_SUPPORT  = 0x10,
    DISKRON_DEV_FLAG_SMART_CAPABLE = 0x20
} diskron_device_flags_t;

/**
 * @brief Representation de la geometrie d'un disque
 */
typedef struct diskron_block_geometry_s {
    uint64_t total_sectors;
    uint32_t logical_sector_size;
    uint32_t physical_sector_size;
    uint32_t alignment_offset;
} diskron_block_geometry_t;

/**
 * @brief Metadonnees detaillees d'une partition (bas-niveau)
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

/**
 * @brief Telemetrie S.M.A.R.T. / NVMe Health Information Log Page
 */
typedef struct diskron_smart_health_s {
    uint8_t  critical_warning;      // Bits d'avertissement critique (bit 0 = spare space, etc.)
    int16_t  temperature_celsius;   // Temperature en Celsius (converti depuis Kelvin)
    uint8_t  wear_percentage;       // Pourcentage d'usure du medium (0-100)
    uint64_t unsafe_shutdowns;      // Nombre d'arrets non propres
    uint64_t media_errors;          // Erreurs de lecture/ecriture irreparables
    uint64_t power_on_hours;        // Heures totales sous tension
} diskron_smart_health_t;

#endif // DISKRON_TYPES_H