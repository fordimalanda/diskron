/**
 * @file usb_vsc.cpp
 * @brief USB Bridge Vendor-Specific Command (VSC) Handler (JMicron, ASMedia, Realtek).
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <cstring>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::protocols::usb {

enum class USBBridgeVendor {
    UNKNOWN = 0,
    JMICRON,
    ASMEDIA,
    REALTEK
};

/**
 * @brief Génère un CDB SCSI de type JMicron VSC Pass-Through (Opcode 0xDF) pour contourner le blocage SMART.
 */
diskron_error_t build_jmicron_vsc_cdb(uint8_t register_addr, uint8_t* out_cdb, size_t cdb_len) noexcept {
    if (!out_cdb || cdb_len < 12) return DISKRON_ERR_INVALID_ARGUMENT;

    std::memset(out_cdb, 0, cdb_len);
    out_cdb[0] = 0xDF;             // Vendor Specific Opcode JMicron
    out_cdb[1] = 0x10;             // Command Read Register
    out_cdb[2] = register_addr;
    out_cdb[6] = 0x01;             // Transfer length

    return DISKRON_SUCCESS;
}

/**
 * @brief Génère un CDB SCSI de type Realtek RTL9210 VSC Pass-Through (Opcode 0xF5) pour lire la télémétrie NVMe.
 */
diskron_error_t build_realtek_vsc_cdb(uint8_t nvme_admin_opcode, uint8_t* out_cdb, size_t cdb_len) noexcept {
    if (!out_cdb || cdb_len < 16) return DISKRON_ERR_INVALID_ARGUMENT;

    std::memset(out_cdb, 0, cdb_len);
    out_cdb[0] = 0xF5;             // Realtek Custom SCSI Opcode
    out_cdb[1] = 0x80;             // Sub-command Pass-through
    out_cdb[2] = nvme_admin_opcode;
    out_cdb[14] = 0x01;

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::protocols::usb