/**
 * @file formatter.h
 * @brief Partition Formatting & Data Sanitization Engines for DISKRON.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_FORMATTER_H
#define DISKRON_FORMATTER_H

#include <stdint.h>
#include <stdbool.h>
#include "errors.h"
#include "diskron.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Options de formatage d'une partition
 */
typedef struct diskron_format_options_s {
    char filesystem[16];           // "FAT32", "NTFS", "exFAT", "ext4"
    char volume_label[64];
    uint32_t cluster_size_bytes;   // Ex: 4096, 65536, ou 0 pour taille par defaut
    bool quick_format;
} diskron_format_options_t;

/**
 * @brief Execute l'effacement physique d'une plage de secteurs LBA (Sanitize / Wipe)
 */
DISKRON_API diskron_error_t diskron_wipe_lba_range(
    const char* device_path,
    uint64_t start_lba,
    uint64_t sector_count,
    diskron_erase_method_t method,
    diskron_progress_callback_t callback,
    void* user_data
);

/**
 * @brief Formate une partition specifique avec le systeme de fichiers indique
 */
DISKRON_API diskron_error_t diskron_format_partition(
    const char* partition_path,
    const diskron_format_options_t* options,
    diskron_progress_callback_t callback,
    void* user_data
);

#ifdef __cplusplus
}
#endif

#endif // DISKRON_FORMATTER_H