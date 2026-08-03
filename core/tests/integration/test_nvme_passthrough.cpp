/**
 * @file test_nvme_passthrough.cpp
 * @brief Integration tests for NVMe driver command dispatching.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <gtest/gtest.h>
#include <cstdint>
#include <vector>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::protocols::nvme {
    diskron_error_t build_get_smart_log_command(uint32_t nsid, uint8_t* out_cmd_buffer, size_t buffer_size) noexcept;
}

TEST(NVMePassthroughTest, BuildSmartLogSQE) {
    uint8_t sqe_cmd[64]{0};
    auto err = diskron::core::protocols::nvme::build_get_smart_log_command(1, sqe_cmd, sizeof(sqe_cmd));

    EXPECT_EQ(err, DISKRON_SUCCESS);
    EXPECT_EQ(sqe_cmd[0], 0x02); // Opcode Admin Get Log Page
    EXPECT_EQ(*reinterpret_cast<uint32_t*>(sqe_cmd + 4), 1u); // NSID = 1
}