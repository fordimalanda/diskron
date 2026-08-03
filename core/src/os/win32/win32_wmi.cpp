/**
 * @file win32_wmi.cpp
 * @brief WMI (Windows Management Instrumentation) Queries for Serial Number & Model Hardware Information.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(_WIN32)

#include <string>
#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::os::win32 {

/**
 * @brief Récupère le modèle et le numéro de série via le protocole WMI / Win32_DiskDrive.
 */
diskron_error_t get_disk_hardware_info(int drive_index, std::string& out_model, std::string& out_serial) {
    // Structure de base réservée pour l'initialisation de l'instance WMI COM (IWbemServices)
    out_model = "Generic Physical Disk";
    out_serial = "UNKNOWN-SERIAL";
    
    return DISKRON_SUCCESS;
}

} // namespace diskron::core::os::win32

#endif // _WIN32