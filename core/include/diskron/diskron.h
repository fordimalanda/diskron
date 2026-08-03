#ifndef DISKRON_H
#define DISKRON_H

#include <stdint.h>
#include <stdbool.h>
#include "errors.h"
#include "types.h"

#if defined(_WIN32) || defined(__CYGWIN__)
    #ifdef DISKRON_CORE_EXPORTS
        #define DISKRON_API __declspec(dllexport)
    #else
        #define DISKRON_API __declspec(dllimport)
    #endif
#else
    #define DISKRON_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Constants & Limits */
#define DISKRON_MAX_PATH_LEN      256
#define DISKRON_MAX_NAME_LEN      128
#define DISKRON_MAX_SERIAL_LEN    64
#define DISKRON_MAX_PARTITIONS    128

/* Enumerations */
typedef enum diskron_bus_type_e {
    DISKRON_BUS_UNKNOWN = 0,
    DISKRON_BUS_NVME,
    DISKRON_BUS_SATA,
    DISKRON_BUS_USB,
    DISKRON_BUS_SCSI,
    DISKRON_BUS_SD_CARD,
    DISKRON_BUS_VIRTUAL
} diskron_bus_type_t;

typedef enum diskron_partition_style_e {
    DISKRON_PARTITION_STYLE_RAW = 0,
    DISKRON_PARTITION_STYLE_MBR,
    DISKRON_PARTITION_STYLE_GPT,
    DISKRON_PARTITION_STYLE_UNKNOWN
} diskron_partition_style_t;

typedef enum diskron_erase_method_e {
    DISKRON_ERASE_QUICK_ZERO = 0,
    DISKRON_ERASE_FULL_ZERO,
    DISKRON_ERASE_DOD_5220_22_M,
    DISKRON_ERASE_NVME_SANITIZE,
    DISKRON_ERASE_ATA_SECURE_ERASE
} diskron_erase_method_t;

/* Data Structures */
typedef struct diskron_partition_info_s {
    uint32_t index;
    uint64_t start_lba;
    uint64_t total_sectors;
    uint64_t size_in_bytes;
    char filesystem[32];
    char label[DISKRON_MAX_NAME_LEN];
    bool is_bootable;
    bool is_system;
} diskron_partition_info_t;

typedef struct diskron_device_info_s {
    char device_path[DISKRON_MAX_PATH_LEN];
    char model[DISKRON_MAX_NAME_LEN];
    char serial_number[DISKRON_MAX_SERIAL_LEN];
    uint64_t size_in_bytes;
    uint32_t sector_size;
    diskron_bus_type_t bus_type;
    diskron_partition_style_t partition_style;
    bool is_read_only;
    bool is_system_drive;
    bool is_removable;
    uint32_t partition_count;
    diskron_partition_info_t partitions[DISKRON_MAX_PARTITIONS];
} diskron_device_info_t;

typedef void (*diskron_progress_callback_t)(
    uint64_t bytes_processed,
    uint64_t total_bytes,
    uint64_t speed_bytes_per_sec,
    void* user_data
);

/* API Declarations */
DISKRON_API diskron_error_t diskron_init(void);
DISKRON_API void diskron_shutdown(void);
DISKRON_API diskron_error_t diskron_enumerate_devices(
    diskron_device_info_t* devices,
    uint32_t max_devices,
    uint32_t* out_device_count
);
DISKRON_API diskron_error_t diskron_format_device(
    const char* device_path,
    diskron_erase_method_t method,
    diskron_progress_callback_t callback,
    void* user_data
);
DISKRON_API diskron_error_t diskron_create_partition_table(
    const char* device_path,
    diskron_partition_style_t style
);

#ifdef __cplusplus
}
#endif

#endif // DISKRON_H