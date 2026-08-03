/**
 * @file diskron.h
 * @brief Public C-Compatible API Header for DISKRON Core Engine.
 * @details Exposed for Dart FFI, C++ CLI, and native bindings.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_H
#define DISKRON_H

#include <stdint.h>
#include <stdbool.h>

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

/* ========================================================================== */
/* Constants & Limits                                                         */
/* ========================================================================== */

#define DISKRON_MAX_PATH_LEN      256
#define DISKRON_MAX_NAME_LEN      128
#define DISKRON_MAX_SERIAL_LEN    64
#define DISKRON_MAX_PARTITIONS    128

/* ========================================================================== */
/* Enumerations                                                               */
/* ========================================================================== */

/**
 * @brief Error codes returned by DISKRON API operations.
 */
typedef enum diskron_error_e {
    DISKRON_SUCCESS                 = 0,
    DISKRON_ERROR_INVALID_PARAM     = -1,
    DISKRON_ERROR_ACCESS_DENIED     = -2, // Droits Administrateur / Root requis
    DISKRON_ERROR_DEVICE_NOT_FOUND  = -3,
    DISKRON_ERROR_DEVICE_BUSY       = -4, // Disque verrouillé par le système
    DISKRON_ERROR_IO_FAILED         = -5, // Échec de lecture/écriture bloc
    DISKRON_ERROR_WRITE_PROTECTED   = -6, // Disque protégé en écriture
    DISKRON_ERROR_OUT_OF_MEMORY     = -7,
    DISKRON_ERROR_UNSUPPORTED       = -8,
    DISKRON_ERROR_UNKNOWN           = -99
} diskron_error_t;

/**
 * @brief Physical Storage Device Types.
 */
typedef enum diskron_bus_type_e {
    DISKRON_BUS_UNKNOWN = 0,
    DISKRON_BUS_NVME,
    DISKRON_BUS_SATA,
    DISKRON_BUS_USB,
    DISKRON_BUS_SCSI,
    DISKRON_BUS_SD_CARD,
    DISKRON_BUS_VIRTUAL
} diskron_bus_type_t;

/**
 * @brief Partition Table Types.
 */
typedef enum diskron_partition_style_e {
    DISKRON_PARTITION_STYLE_RAW = 0,
    DISKRON_PARTITION_STYLE_MBR,
    DISKRON_PARTITION_STYLE_GPT,
    DISKRON_PARTITION_STYLE_UNKNOWN
} diskron_partition_style_t;

/**
 * @brief Zero-Fill and Erase Methods.
 */
typedef enum diskron_erase_method_e {
    DISKRON_ERASE_QUICK_ZERO = 0,    // Remplit les premiers/derniers secteurs de 0x00
    DISKRON_ERASE_FULL_ZERO,         // Remplit 100% du disque en 0x00 (AVX / NEON)
    DISKRON_ERASE_DOD_5220_22_M,     // Norme DoD 3 passes
    DISKRON_ERASE_NVME_SANITIZE,     // Commande NVMe Admin Format NVM
    DISKRON_ERASE_ATA_SECURE_ERASE   // Commande matérielle ATA Security Erase
} diskron_erase_method_t;

/* ========================================================================== */
/* Data Structures                                                            */
/* ========================================================================== */

/**
 * @brief Partition metadata.
 */
typedef struct diskron_partition_info_s {
    uint32_t index;
    uint64_t start_lba;
    uint64_t total_sectors;
    uint64_t size_in_bytes;
    char filesystem[32]; // "NTFS", "FAT32", "ext4", "APFS", etc.
    char label[DISKRON_MAX_NAME_LEN];
    bool is_bootable;
    bool is_system;
} diskron_partition_info_t;

/**
 * @brief Physical Disk Information structure.
 */
typedef struct diskron_device_info_s {
    char device_path[DISKRON_MAX_PATH_LEN]; // Ex: "\\.\PhysicalDrive1" ou "/dev/sdb"
    char model[DISKRON_MAX_NAME_LEN];        // Ex: "Samsung SSD 980 PRO 1TB"
    char serial_number[DISKRON_MAX_SERIAL_LEN];
    uint64_t size_in_bytes;
    uint32_t sector_size;                   // Ex: 512, 4096 (4K native)
    diskron_bus_type_t bus_type;
    diskron_partition_style_t partition_style;
    bool is_read_only;
    bool is_system_drive;                   // Alerte de sécurité pour l'UI
    bool is_removable;
    uint32_t partition_count;
    diskron_partition_info_t partitions[DISKRON_MAX_PARTITIONS];
} diskron_device_info_t;

/**
 * @brief Callback function type for real-time operation progress.
 * @param bytes_processed Number of bytes processed so far.
 * @param total_bytes Total size to process.
 * @param speed_bytes_per_sec Instantaneous speed in bytes/sec.
 * @param user_data Pointer to user context (Dart object / State manager).
 */
typedef void (*diskron_progress_callback_t)(
    uint64_t bytes_processed,
    uint64_t total_bytes,
    uint64_t speed_bytes_per_sec,
    void* user_data
);

/* ========================================================================== */
/* API Function Declarations                                                  */
/* ========================================================================== */

/**
 * @brief Initializes the DISKRON core system and checks administrative rights.
 * @return DISKRON_SUCCESS on success, or DISKRON_ERROR_ACCESS_DENIED.
 */
DISKRON_API diskron_error_t diskron_init(void);

/**
 * @brief Cleans up internal buffers and handles.
 */
DISKRON_API void diskron_shutdown(void);

/**
 * @brief Enumerates all physical storage devices connected to the host.
 * @param devices Pointer to an array where device info will be written.
 * @param max_devices Capacity of the array.
 * @param out_device_count Pointer to store the number of discovered devices.
 */
DISKRON_API diskron_error_t diskron_enumerate_devices(
    diskron_device_info_t* devices,
    uint32_t max_devices,
    uint32_t* out_device_count
);

/**
 * @brief Performs low-level formatting or secure erasure on a target device.
 * @param device_path Path to the physical disk.
 * @param method Erase routine to execute.
 * @param callback Progress callback function pointer (can be NULL).
 * @param user_data Context pointer passed to the callback.
 */
DISKRON_API diskron_error_t diskron_format_device(
    const char* device_path,
    diskron_erase_method_t method,
    diskron_progress_callback_t callback,
    void* user_data
);

/**
 * @brief Creates a raw partition table (MBR or GPT) on the specified disk.
 * @param device_path Path to the physical disk.
 * @param style Desired table layout (GPT or MBR).
 */
DISKRON_API diskron_error_t diskron_create_partition_table(
    const char* device_path,
    diskron_partition_style_t style
);

#ifdef __cplusplus
}
#endif

#endif // DISKRON_H