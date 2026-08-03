/**
 * @file main_test.cpp
 * @brief Test Runner entry point for DISKRON Core.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <gtest/gtest.h>

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}