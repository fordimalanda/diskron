/**
 * @file nvme.cpp
 * @brief NVMe Low-Level Command Building & Admin Log Parsing Engine.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <cstring>
#include <vector>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::protocols::nvme {

// Opcode des commandes NVMe Admin
constexpr uint8_t NVME_ADMIN_OPC_GET_LOG_PAGE   = 0x02;
constexpr uint8_t NVME_ADMIN_OPC_IDENTIFY       = 0x06;

// Log Page IDs
constexpr uint8_t NVME_LOG_SMART_HEALTH_INFORMATION = 0x02;

#pragma pack(push, 1)
struct NVMeSmartLog {
    uint8_t  critical_warning;
    uint16_t temperature;               // En Kelvin
    uint8_t  available_spare;
    uint8_t  available_spare_threshold;
    uint8_t  percentage_used;
    uint8_t  endian_rev[26];
    uint64_t data_units_read[2];        // Unités de 1000 x 512B
    uint64_t data_units_written[2];     // Unités de 1000 x 512B
    uint64_t host_read_commands[2];
    uint64_t host_write_commands[2];
    uint64_t controller_busy_time[2];
    uint64_t power_cycles[2];
    uint64_t power_on_hours[2];
    uint64_t unsafe_shutdowns[2];
    uint64_t media_errors[2];
    uint64_t num_err_log_entries[2];
    uint32_t warning_temp_time;
    uint32_t critical_comp_time;
    uint16_t temp_sensor[8];
    uint8_t  reserved[296];
};
#pragma pack(pop)

/**
 * @brief Prépare le tampon de commande Admin pour extraire la page S.M.A.R.T NVMe.
 */
diskron_error_t build_get_smart_log_command(uint32_t nsid, uint8_t* out_cmd_buffer, size_t buffer_size) noexcept {
    if (!out_cmd_buffer || buffer_size < 64) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    std::memset(out_cmd_buffer, 0, buffer_size);

    // Structure standard 64 octets de la commande NVMe Submission Queue Entry (SQE)
    out_cmd_buffer[0] = NVME_ADMIN_OPC_GET_LOG_PAGE; // opcode
    *reinterpret_cast<uint32_t*>(out_cmd_buffer + 4) = nsid; // Namespace ID (0xFFFFFFFF pour global)
    
    // Command Dword 10 (CDW10): NUMDL (Number of Dwords Lower) + Log Page ID
    uint32_t numd = (sizeof(NVMeSmartLog) / 4) - 1;
    uint32_t cdw10 = NVME_LOG_SMART_HEALTH_INFORMATION | (numd << 16);
    *reinterpret_cast<uint32_t*>(out_cmd_buffer + 40) = cdw10;

    return DISKRON_SUCCESS;
}

/**
 * @brief Parse le tampon de données brut renvoyé par le disque NVMe et remplit la structure de santé.
 */
diskron_error_t parse_smart_log_buffer(const uint8_t* raw_data, size_t data_len, diskron_smart_health_t* out_health) noexcept {
    if (!raw_data || data_len < sizeof(NVMeSmartLog) || !out_health) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    const auto* log = reinterpret_cast<const NVMeSmartLog*>(raw_data);

    out_health->critical_warning = log->critical_warning;
    // Conversion Kelvin vers Celsius
    out_health->temperature_celsius = static_cast<int16_t>(log->temperature - 273);
    out_health->wear_percentage = log->percentage_used;
    out_health->unsafe_shutdowns = log->unsafe_shutdowns[0];
    out_health->media_errors = log->media_errors[0];
    out_health->power_on_hours = log->power_on_hours[0];

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::protocols::nvme