/**
 * @file scsi.cpp
 * @brief Standard SCSI Command Descriptor Block (CDB) Generator.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <cstring>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::protocols::scsi {

constexpr uint8_t SCSI_OP_INQUIRY          = 0x12;
constexpr uint8_t SCSI_OP_READ_CAPACITY_16 = 0x9E;
constexpr uint8_t SCSI_OP_MODE_SENSE_10    = 0x5A;

/**
 * @brief Construit un bloc CDB pour la commande SCSI INQUIRY (6 octets).
 */
diskron_error_t build_inquiry_cdb(uint8_t evpd, uint8_t page_code, uint8_t* out_cdb, size_t cdb_size) noexcept {
    if (!out_cdb || cdb_size < 6) return DISKRON_ERR_INVALID_ARGUMENT;

    std::memset(out_cdb, 0, cdb_size);
    out_cdb[0] = SCSI_OP_INQUIRY;
    out_cdb[1] = evpd & 0x01;
    out_cdb[2] = page_code;
    out_cdb[3] = 0x00; // Allocation Length MSB
    out_cdb[4] = 0x60; // Allocation Length LSB (96 octets par défaut)

    return DISKRON_SUCCESS;
}

/**
 * @brief Construit la commande SCSI READ CAPACITY (16) pour lire les capacités des disques > 2 To.
 */
diskron_error_t build_read_capacity16_cdb(uint8_t* out_cdb, size_t cdb_size) noexcept {
    if (!out_cdb || cdb_size < 16) return DISKRON_ERR_INVALID_ARGUMENT;

    std::memset(out_cdb, 0, cdb_size);
    out_cdb[0] = SCSI_OP_READ_CAPACITY_16;
    out_cdb[1] = 0x10; // Service Action
    // Octets 10-13 = Allocation Length (32 octets)
    out_cdb[13] = 0x20;

    return DISKRON_SUCCESS;
}

/**
 * @brief Décode les données reçues de READ CAPACITY (16) (Taille totale et taille de secteur).
 */
diskron_error_t parse_read_capacity16_response(
    const uint8_t* response_32b,
    uint64_t* out_total_sectors,
    uint32_t* out_sector_size
) noexcept {
    if (!response_32b || !out_total_sectors || !out_sector_size) {
        return DISKRON_ERR_INVALID_ARGUMENT;
    }

    // Octets 0 à 7 : Dernier Logical Block Address (Big Endian)
    uint64_t lba = 0;
    for (int i = 0; i < 8; ++i) {
        lba = (lba << 8) | response_32b[i];
    }
    *out_total_sectors = lba + 1;

    // Octets 8 à 11 : Taille de secteur en octets (Big Endian)
    uint32_t sector_size = 0;
    for (int i = 8; i < 12; ++i) {
        sector_size = (sector_size << 8) | response_32b[i];
    }
    *out_sector_size = sector_size;

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::protocols::scsi