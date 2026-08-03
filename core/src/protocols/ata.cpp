/**
 * @file ata.cpp
 * @brief ATA/SATA Command Generation & Pass-Through Parsing Engine.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <cstring>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::protocols::ata {

constexpr uint8_t ATA_CMD_IDENTIFY_DEVICE  = 0xEC;
constexpr uint8_t ATA_CMD_SMART            = 0xB0;
constexpr uint8_t ATA_SMART_READ_DATA      = 0xD0;

/**
 * @brief Nettoie et inverse les chaînes de caractères ATA (Byte-swapped ASCII).
 */
static void sanitize_ata_string(const uint8_t* src, char* dst, size_t length) noexcept {
    for (size_t i = 0; i < length; i += 2) {
        dst[i]     = static_cast<char>(src[i + 1]);
        dst[i + 1] = static_cast<char>(src[i]);
    }
    dst[length] = '\0';

    // Remplissage trim en fin de chaîne
    int p = static_cast<int>(length) - 1;
    while (p >= 0 && (dst[p] == ' ' || dst[p] == '\0')) {
        dst[p--] = '\0';
    }
}

/**
 * @brief Génère le descripteur CDB SCSI Pass-Through ATA16 (SAT) pour IDENTIFY DEVICE.
 */
diskron_error_t build_sat_identify_cdb(uint8_t* out_cdb, size_t cdb_size) noexcept {
    if (!out_cdb || cdb_size < 16) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    std::memset(out_cdb, 0, cdb_size);
    out_cdb[0] = 0x85; // ATA PASS-THROUGH (16)
    out_cdb[1] = (3 << 1) | 0; // Protocol: PIO Data-In
    out_cdb[2] = (1 << 3) | (1 << 2) | 2; // flags: t_dir=1, byte_block=1, length_in_cdb=2
    out_cdb[14] = ATA_CMD_IDENTIFY_DEVICE;

    return DISKRON_SUCCESS;
}

/**
 * @brief Extrait le modèle, numéro de série et révision du firmware depuis un secteur de 512B d'IDENTIFY ATA.
 */
diskron_error_t parse_identify_sector(
    const uint8_t* sector_512b,
    char* out_model, size_t model_len,
    char* out_serial, size_t serial_len,
    char* out_firmware, size_t fw_len
) noexcept {
    if (!sector_512b) return DISKRON_ERR_INVALID_ARGUMENT;

    if (out_serial && serial_len >= 21) {
        sanitize_ata_string(sector_512b + 20, out_serial, 20); // Mots 10-19
    }
    if (out_firmware && fw_len >= 9) {
        sanitize_ata_string(sector_512b + 46, out_firmware, 8); // Mots 23-26
    }
    if (out_model && model_len >= 41) {
        sanitize_ata_string(sector_512b + 54, out_model, 40);  // Mots 27-46
    }

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::protocols::ata