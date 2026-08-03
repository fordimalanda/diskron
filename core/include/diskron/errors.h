/**
 * @file errors.h
 * @brief Unified Error Codes & Exception Definitions for DISKRON Engine.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_ERRORS_H
#define DISKRON_ERRORS_H

#include <stdint.h>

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

typedef enum diskron_error_e {
    DISKRON_SUCCESS                         =  0,
    DISKRON_ERR_UNKNOWN                    = -1,
    DISKRON_ERR_INVALID_ARGUMENT           = -2,
    DISKRON_ERR_DEVICE_NOT_FOUND           = -3,
    DISKRON_ERR_ACCESS_DENIED             = -4, // Permissions administrateur / root requises
    DISKRON_ERR_DEVICE_BUSY                = -5, // Disque verrouille par un autre processus
    DISKRON_ERR_IO_FAILURE                 = -6, // Erreur de lecture/ecriture physique
    DISKRON_ERR_BUFFER_ALIGNMENT           = -7, // Tampon non memoire aligne pour I/O directe
    DISKRON_ERR_UNSUPPORTED_FILESYSTEM     = -8,
    DISKRON_ERR_OUT_OF_MEMORY              = -9,
    DISKRON_ERR_INSUFFICIENT_PRIVILEGES    = -10,
    DISKRON_ERR_SMART_READ_FAILED          = -11,
    DISKRON_ERR_OPERATION_CANCELLED        = -12
} diskron_error_t;

/**
 * @brief Convertit un code d'erreur DISKRON en message textuel lisible.
 */
DISKRON_API const char* diskron_strerror(diskron_error_t error_code);

#ifdef __cplusplus
}
#endif

#endif // DISKRON_ERRORS_H