/**
 * @file mbr_gpt.cpp
 * @brief Low-level MBR & GPT Binary Partition Table Builder & Inspector.
 */

#include "diskron/types.h"
#include "diskron/errors.h"
#include <cstring>
#include <cstdint>
#include <vector>

namespace diskron::core::fs {

// Protective MBR Standard Header Structure (512 bytes)
#pragma pack(push, 1)
// cppcheck-suppress unusedStructMember
struct MbrPartitionEntry {
    uint8_t  boot_indicator;   // 0x80 = active
    // cppcheck-suppress unusedStructMember
    uint8_t  start_head;
    // cppcheck-suppress unusedStructMember
    uint8_t  start_sector_cyl;
    // cppcheck-suppress unusedStructMember
    uint8_t  start_cyl;
    uint8_t  partition_type;   // 0xEE = Protective GPT
    // cppcheck-suppress unusedStructMember
    uint8_t  end_head;
    // cppcheck-suppress unusedStructMember
    uint8_t  end_sector_cyl;
    // cppcheck-suppress unusedStructMember
    uint8_t  end_cyl;
    uint32_t starting_lba;
    uint32_t total_sectors;
};

struct LegacyMbrHeader {
    uint8_t           bootstrap_code[446];
    MbrPartitionEntry partitions[4];
    uint16_t          boot_signature; // 0xAA55
};
#pragma pack(pop)

static_assert(sizeof(LegacyMbrHeader) == 512, "MBR Header size must be 512 bytes.");

/**
 * @brief Construit un secteur Protective MBR pour l'initialisation des disques GPT.
 */
extern "C" bool build_protective_mbr(uint8_t* out_buffer_512b, uint64_t total_disk_sectors) {
    if (!out_buffer_512b) return false;

    std::memset(out_buffer_512b, 0, 512);
    auto* mbr = reinterpret_cast<LegacyMbrHeader*>(out_buffer_512b);

    // Boot Signature 0xAA55 (stored in Little-Endian -> 0x55, 0xAA)
    mbr->boot_signature = 0xAA55;

    // Partition 0 setup: Protective GPT (Type 0xEE)
    mbr->partitions[0].boot_indicator = 0x00;
    mbr->partitions[0].partition_type = 0xEE;
    mbr->partitions[0].starting_lba  = 1;
    
    uint64_t lba_count = total_disk_sectors > 0xFFFFFFFF ? 0xFFFFFFFF : (total_disk_sectors - 1);
    mbr->partitions[0].total_sectors = static_cast<uint32_t>(lba_count);

    return true;
}

} // namespace diskron::core::fs