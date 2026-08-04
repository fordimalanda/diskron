# ==============================================================================
# DISKRON SUITE - Root CMake Project Configuration
# ==============================================================================
cmake_minimum_required(VERSION 3.16)
project(DISKRON VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Option pour activer/désactiver la compilation des tests unitaires
option(DISKRON_BUILD_TESTS "Build DISKRON unit and integration tests" ON)

# ------------------------------------------------------------------------------
# Include Third-Party Dependencies
# ------------------------------------------------------------------------------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/CMakeLists.txt")
    add_subdirectory(third_party)
endif()

# ------------------------------------------------------------------------------
# Core Engine & Application Subdirectories
# ------------------------------------------------------------------------------
add_subdirectory(core)
add_subdirectory(cli)

# GUI (désactivé si le dossier est vide)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gui/CMakeLists.txt")
    add_subdirectory(gui)
endif()

# ------------------------------------------------------------------------------
# Testing Framework Integration
# ------------------------------------------------------------------------------
if(DISKRON_BUILD_TESTS)
    enable_testing()
    message(STATUS "[DISKRON] Unit tests enabled.")
endif()