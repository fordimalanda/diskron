/**
 * @file raw_io.h
 * @brief Low-level Direct I/O and Aligned Buffer Management for DISKRON.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_RAW_IO_H
#define DISKRON_RAW_IO_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "errors.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Handle opaque vers un peripherique de stockage ouvert en mode Direct I/O
 */
typedef struct diskron_handle_s* diskron_handle_t;

/**
 * @brief Modes d'acces au peripherique
 */
typedef enum diskron_access_mode_e {
    DISKRON_ACCESS_READ_ONLY = 0,
    DISKRON_ACCESS_READ_WRITE,
    DISKRON_ACCESS_EXCLUSIVE  // Verrouillage exclusif (Windows IOCTL / Linux flock)
} diskron_access_mode_t;

/* --- Allocation de Memoire Alignee --- */

/**
 * @brief Alloue un tampon memoire aligne sur la taille de secteur (necessaire pour O_DIRECT)
 */
DISKRON_API void* diskron_aligned_alloc(size_t alignment, size_t size);

/**
 * @brief Libere un tampon memoire aligne
 */
DISKRON_API void diskron_aligned_free(void* ptr);

/* --- Operations Direct I/O --- */

/**
 * @brief Ouvre un disque physique ou logique en mode Direct I/O
 */
DISKRON_API diskron_error_t diskron_raw_open(
    const char* device_path,
    diskron_access_mode_t mode,
    diskron_handle_t* out_handle
);

/**
 * @brief Ferme un handle de disque et libere les verrous
 */
DISKRON_API void diskron_raw_close(diskron_handle_t handle);

/**
 * @brief Lit des secteurs bruts depuis un LBA specifique
 */
DISKRON_API diskron_error_t diskron_raw_read(
    diskron_handle_t handle,
    uint64_t start_lba,
    uint32_t sector_count,
    void* buffer,
    uint64_t* bytes_read
);

/**
 * @brief Ecrit des secteurs bruts vers un LBA specifique
 */
DISKRON_API diskron_error_t diskron_raw_write(
    diskron_handle_t handle,
    uint64_t start_lba,
    uint32_t sector_count,
    const void* buffer,
    uint64_t* bytes_written
);

/**
 * @brief Force la synchronisation du cache physique du disque (Flush)
 */
DISKRON_API diskron_error_t diskron_raw_flush(diskron_handle_t handle);

#ifdef __cplusplus
}
#endif

#endif // DISKRON_RAW_IO_H