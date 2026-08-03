/**
 * @file smart.h
 * @brief S.M.A.R.T. & NVMe Health Monitoring Interface for DISKRON.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_SMART_H
#define DISKRON_SMART_H

#include <stdint.h>
#include <stdbool.h>
#include "errors.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DISKRON_MAX_SMART_ATTRIBUTES 30

/**
 * @brief Attribut individuel S.M.A.R.T. (ATA/SATA)
 */
typedef struct diskron_smart_attribute_s {
    uint8_t  id;
    char     name[64];
    uint8_t  current_value;
    uint8_t  worst_value;
    uint8_t  threshold;
    uint64_t raw_value;
    bool     is_critical;
} diskron_smart_attribute_t;

/**
 * @brief Rapport de sante global du stockage
 */
typedef struct diskron_health_info_s {
    int32_t  temperature_celsius;
    uint32_t power_on_hours;
    uint32_t power_cycles;
    uint8_t  health_percentage;       // Usure estimee (0-100%)
    uint64_t total_bytes_written;     // TBW (Total Bytes Written)
    uint32_t unsafe_shutdowns;
    bool     is_failing_predicted;
    uint32_t attribute_count;
    diskron_smart_attribute_t attributes[DISKRON_MAX_SMART_ATTRIBUTES];
} diskron_health_info_t;

/**
 * @brief Interroge le disque et remplit les attributs S.M.A.R.T. / NVMe Health Log
 */
DISKRON_API diskron_error_t diskron_read_health_info(
    const char* device_path,
    diskron_health_info_t* out_health
);

#ifdef __cplusplus
}
#endif

#endif // DISKRON_SMART_H