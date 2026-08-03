/**
 * @file test_buffer_align.cpp
 * @brief Unit tests for aligned memory allocations and zero-fill SIMD routines.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <vector>

#include "diskron/types.h"

TEST(BufferAlignTest, Verify32ByteAlignment) {
    constexpr size_t buffer_size = 4096;
    constexpr size_t alignment   = 64; // Requis pour AVX-512

    void* ptr = nullptr;
#if defined(_WIN32) || defined(_WIN64)
    ptr = _aligned_malloc(buffer_size, alignment);
#else
    posix_memalign(&ptr, alignment, buffer_size);
#endif

    ASSERT_NE(ptr, nullptr);
    EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr) % alignment, 0u);

#if defined(_WIN32) || defined(_WIN64)
    _aligned_free(ptr);
#else
    free(ptr);
#endif
}