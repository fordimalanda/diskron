/**
 * @file device_manager.h
 * @brief Physical Device Enumeration & Volume Management for DISKRON.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_DEVICE_MANAGER_H
#define DISKRON_DEVICE_MANAGER_H

#include <stdint.h>
#include <stdbool.h>
#include "errors.h"
#include "diskron.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Recupere la geometrie detaillee d'un disque brut
 */
DISKRON_API diskron_error_t diskron_get_geometry(
    const char* device_path,
    diskron_block_geometry_t* out_geometry
);

/**
 * @brief Verrouille un volume et le demonte du systeme de fichiers de l'OS
 */
DISKRON_API diskron_error_t diskron_lock_and_dismount_volume(const char* volume_path);

/**
 * @brief Deverrouille un volume prealablement bloque
 */
DISKRON_API diskron_error_t diskron_unlock_volume(const char* volume_path);

/**
 * @brief Actualise la table de partition au niveau du noyau de l'OS (ex: IOCTL_DISK_UPDATE_PROPERTIES / REREADPT)
 */
DISKRON_API diskron_error_t diskron_rescan_partition_table(const char* device_path);

#ifdef __cplusplus
}
#endif

#endif // DISKRON_DEVICE_MANAGER_H