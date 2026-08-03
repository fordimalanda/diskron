/**
 * @file test_cpu_detection.cpp
 * @brief Unit tests for CPU SIMD capability detection.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <gtest/gtest.h>
#include <iostream>

namespace diskron::core::arch {
    bool supports_avx2() noexcept;
    bool supports_avx512() noexcept;
    bool supports_neon() noexcept;
}

TEST(CPUDetectionTest, QuerySIMDInstructionSets) {
    using namespace diskron::core::arch;

    bool avx2   = supports_avx2();
    bool avx512 = supports_avx512();
    bool neon   = supports_neon();

    std::cout << "[INFO] CPU Features - AVX2: " << (avx2 ? "YES" : "NO")
              << " | AVX512: " << (avx512 ? "YES" : "NO")
              << " | NEON: " << (neon ? "YES" : "NO") << std::endl;

    // Sur architecture x86_64, NEON doit toujours être faux
#if defined(__x86_64__) || defined(_M_X64)
    EXPECT_FALSE(neon);
#elif defined(__aarch64__) || defined(_M_ARM64)
    EXPECT_TRUE(neon);
    EXPECT_FALSE(avx2);
    EXPECT_FALSE(avx512);
#endif
}