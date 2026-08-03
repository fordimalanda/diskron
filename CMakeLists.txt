cmake_minimum_required(VERSION 3.22...3.28)

# ==============================================================================
# DISKRON - Low-Level Storage Engineering Suite
# Root CMake Orchestrator
# ==============================================================================
project(
    diskron
    VERSION 1.0.0
    DESCRIPTION "Advanced Low-Level Storage Management Platform"
    LANGUAGES C CXX ASM_NASM
)

# ------------------------------------------------------------------------------
# Global Standards & Requirements
# ------------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Export compile_commands.json for LSP (clangd, VS Code, CLion)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Force Position Independent Code for shared library bridging
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ------------------------------------------------------------------------------
# Build Options
# ------------------------------------------------------------------------------
option(DISKRON_BUILD_CORE "Build the C++23 DISKRON Core Engine" ON)
option(DISKRON_BUILD_CLI "Build the DISKRON CLI Application" ON)
option(DISKRON_BUILD_TESTS "Build GoogleTest Unit & Integration suites" ON)
option(DISKRON_ENABLE_SANITIZERS "Enable Address and Undefined Behavior Sanitizers" OFF)

# ------------------------------------------------------------------------------
# Compiler Flags & Strict Warnings Configuration
# ------------------------------------------------------------------------------
if(MSVC)
    add_compile_options(/W4 /permissive- /utf-8 /volatile:iso)
    add_compile_definitions(NOMINMAX WIN32_LEAN_AND_MEAN)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wno-unused-parameter)
endif()

# Sanitizers Configuration for Debugging
if(DISKRON_ENABLE_SANITIZERS AND NOT MSVC)
    message(STATUS "[DISKRON] Sanitizers ENABLED (-fsanitize=address,undefined)")
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

# ------------------------------------------------------------------------------
# Output Paths Alignment
# ------------------------------------------------------------------------------
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ------------------------------------------------------------------------------
# Subdirectories Inclusion
# ------------------------------------------------------------------------------
# 1. Third-party Libraries (spdlog, cli11, googletest)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/CMakeLists.txt")
    add_subdirectory(third_party)
endif()

# 2. DISKRON Core Engine
if(DISKRON_BUILD_CORE)
    message(STATUS "[DISKRON] Configuring DISKRON Core (C++23)...")
    add_subdirectory(core)
endif()

# 3. DISKRON CLI Application
if(DISKRON_BUILD_CLI AND DISKRON_BUILD_CORE)
    message(STATUS "[DISKRON] Configuring DISKRON CLI...")
    add_subdirectory(cli)
endif()

# ------------------------------------------------------------------------------
# Build Summary
# ------------------------------------------------------------------------------
message(STATUS "----------------------------------------------------")
message(STATUS " DISKRON Engine Configuration Summary")
message(STATUS " Target OS        : ${CMAKE_SYSTEM_NAME}")
message(STATUS " Architecture     : ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS " C++ Standard     : C++23")
message(STATUS " Build Core       : ${DISKRON_BUILD_CORE}")
message(STATUS " Build CLI        : ${DISKRON_BUILD_CLI}")
message(STATUS " Build Tests      : ${DISKRON_BUILD_TESTS}")
message(STATUS " Sanitizers       : ${DISKRON_ENABLE_SANITIZERS}")
message(STATUS "----------------------------------------------------")