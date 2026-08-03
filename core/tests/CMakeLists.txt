# ==============================================================================
# DISKRON Core Test Suite Build Configuration
# ==============================================================================

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# Désactive l'installation explicite de GTest dans le système hôte
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(diskron_tests
    main_test.cpp
    unit/test_cpu_detection.cpp
    unit/test_buffer_align.cpp
    unit/test_gpt_parser.cpp
    integration/test_raw_read.cpp
    integration/test_nvme_passthrough.cpp
)

target_link_libraries(diskron_tests PRIVATE
    diskron_core
    gtest
    gtest_main
)

target_compile_features(diskron_tests PUBLIC cxx_std_23)

include(GoogleTest)
gtest_discover_tests(diskron_tests)