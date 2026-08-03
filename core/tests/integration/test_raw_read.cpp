/**
 * @file test_raw_read.cpp
 * @brief Integration tests for raw sector I/O operations.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <gtest/gtest.h>
#include <fstream>
#include <vector>

#include "diskron/types.h"
#include "diskron/errors.h"

TEST(RawReadIntegrationTest, ReadMockDiskImage) {
    const char* mock_file = "mock_disk.bin";
    
    // Création d'un disque virtuel temporaire de 1 Mo
    {
        std::ofstream out(mock_file, std::ios::binary);
        std::vector<char> dummy(1024 * 1024, 0xAA);
        out.write(dummy.data(), dummy.size());
    }

    std::ifstream in(mock_file, std::ios::binary);
    ASSERT_TRUE(in.is_open());

    char buffer[512];
    in.read(buffer, 512);
    EXPECT_EQ(in.gcount(), 512);
    EXPECT_EQ(static_cast<uint8_t>(buffer[0]), 0xAA);

    in.close();
    std::remove(mock_file);
}