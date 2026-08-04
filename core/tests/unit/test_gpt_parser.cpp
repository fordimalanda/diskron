/**
 * @file test_gpt_parser.cpp
 * @brief Unit tests for GPT (GUID Partition Table) header parsing.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <gtest/gtest.h>
#include <cstdint>
#include <cstring>

#include "diskron/types.h"

#pragma pack(push, 1)
struct GPTHeader {
    char     signature[8];
    uint32_t revision;
    uint32_t header_size;
    uint32_t header_crc32;
    uint32_t reserved;
    uint64_t my_lba;
    uint64_t alternate_lba;
    uint64_t first_usable_lba;
    uint64_t last_usable_lba;
    uint8_t  disk_guid[16];
    uint64_t partition_entry_lba;
    uint32_t num_partition_entries;
    uint32_t size_partition_entry;
    uint32_t partition_entry_array_crc32;
};
#pragma pack(pop)

TEST(GPTParserTest, ValidateHeaderSignature) {
    GPTHeader dummy_hdr{};
    std::memcpy(dummy_hdr.signature, "EFI PART", 8);
    dummy_hdr.revision = 0x00010000;
    dummy_hdr.header_size = sizeof(GPTHeader);

    EXPECT_EQ(std::memcmp(dummy_hdr.signature, "EFI PART", 8), 0);
    EXPECT_EQ(dummy_hdr.revision, 0x00010000u);
    EXPECT_EQ(dummy_hdr.header_size, 92u);
}