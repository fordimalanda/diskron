/**
 * @file errors.h
 * @brief Unified Error Codes & Exception Definitions for DISKRON Engine.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#ifndef DISKRON_ERRORS_H
#define DISKRON_ERRORS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum diskron_error_e {
    DISKRON_SUCCESS                       =  0,
    DISKRON_ERR_UNKNOWN                   = -1,
    DISKRON_ERR_INVALID_ARGUMENT          = -2,
    DISKRON_ERR_DEVICE_NOT_FOUND          = -3,
    DISKRON_ERR_ACCESS_DENIED             = -4, // Permissions administrateur / root requises
    DISKRON_ERR_DEVICE_BUSY               = -5, // Disque verrouillé par un autre processus
    DISKRON_ERR_IO_FAILURE                = -6, // Erreur de lecture/écriture physique
    DISKRON_ERR_BUFFER_ALIGNMENT          = -7, // Tampon non aligné sur la limite de secteur
    DISKRON_ERR_UNSUPPORTED_FILESYSTEM    = -8,
    DISKRON_ERR_OUT_OF_MEMORY             = -9,
    DISKRON_ERR_INSUFFICIENT_PRIVILEGES   = -10,
    DISKRON_ERR_SMART_READ_FAILED         = -11,
    DISKRON_ERR_OPERATION_CANCELLED       = -12
} diskron_error_t;

/**
 * @brief Convertit un code d'erreur DISKRON en message textuel lisible.
 */
inline static const char* diskron_strerror(diskron_error_t error_code) {
    switch (error_code) {
        case DISKRON_SUCCESS:                   return "Opération réussie";
        case DISKRON_ERR_INVALID_ARGUMENT:      return "Argument invalide fourni";
        case DISKRON_ERR_DEVICE_NOT_FOUND:      return "Périphérique de stockage introuvable";
        case DISKRON_ERR_ACCESS_DENIED:         return "Accès refusé - Droits administrateur requis";
        case DISKRON_ERR_DEVICE_BUSY:           return "Le disque est actuellement utilisé ou verrouillé";
        case DISKRON_ERR_IO_FAILURE:            return "Erreur physique d'entrée/sortie (I/O)";
        case DISKRON_ERR_BUFFER_ALIGNMENT:      return "Alignement de mémoire invalide pour I/O directe";
        case DISKRON_ERR_UNSUPPORTED_FILESYSTEM: return "Système de fichiers non supporté";
        case DISKRON_ERR_OUT_OF_MEMORY:         return "Mémoire insuffisante pour l'allocation du tampon";
        case DISKRON_ERR_INSUFFICIENT_PRIVILEGES:return "Privilèges insuffisants pour accéder au disque brut";
        case DISKRON_ERR_SMART_READ_FAILED:     return "Échec de lecture des attributs S.M.A.R.T.";
        case DISKRON_ERR_OPERATION_CANCELLED:   return "Opération annulée par l'utilisateur";
        default:                                return "Erreur interne inconnue";
    }
}

#ifdef __cplusplus
}
#endif

#endif // DISKRON_ERRORS_H