# ==============================================================================
# DISKRON - Third Party Dependencies Management
# ==============================================================================
include_guard(GLOBAL)
include(FetchContent)

message(STATUS "[DISKRON] Configuring third-party dependencies...")

# All static dependencies must be compiled with -fPIC so they can be linked
# into diskron_core SHARED library on Linux/macOS.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ------------------------------------------------------------------------------
# 1. CLI11 (Parser CLI header-only)
# ------------------------------------------------------------------------------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cli11/CMakeLists.txt")
    add_subdirectory(cli11 SYSTEM EXCLUDE_FROM_ALL)
else()
    message(STATUS "[DISKRON] Fetching CLI11 via FetchContent...")
    FetchContent_Declare(
        cli11
        GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
        GIT_TAG        v2.4.2
    )
    FetchContent_MakeAvailable(cli11)
endif()

# ------------------------------------------------------------------------------
# 2. spdlog (Logging rapide)
# ------------------------------------------------------------------------------
# Désactiver FMT_STRING compile-time check pour éviter les erreurs consteval avec C++20 sur AppleClang/Clang 16+
set(SPDLOG_NO_FMT_STRING ON CACHE BOOL "Disable compile-time string verification in spdlog" FORCE)
add_compile_definitions(SPDLOG_NO_FMT_STRING)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/spdlog/CMakeLists.txt")
    add_subdirectory(spdlog SYSTEM EXCLUDE_FROM_ALL)
else()
    message(STATUS "[DISKRON] Fetching spdlog via FetchContent...")
    FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG        v1.14.1
    )
    FetchContent_MakeAvailable(spdlog)
endif()

if(TARGET spdlog)
    target_compile_definitions(spdlog PUBLIC SPDLOG_NO_FMT_STRING)
endif()

# ------------------------------------------------------------------------------
# 3. nlohmann_json (Gestion JSON)
# ------------------------------------------------------------------------------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/nlohmann_json/CMakeLists.txt")
    add_subdirectory(nlohmann_json SYSTEM EXCLUDE_FROM_ALL)
else()
    message(STATUS "[DISKRON] Fetching nlohmann_json via FetchContent...")
    FetchContent_Declare(
        json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG        v3.11.3
    )
    FetchContent_MakeAvailable(json)
endif()

# ------------------------------------------------------------------------------
# 4. GoogleTest (Tests unitaires)
# ------------------------------------------------------------------------------
if(DISKRON_BUILD_TESTS)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/googletest/CMakeLists.txt")
        # Désactiver l'installation de gtest dans la cible globale
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        add_subdirectory(googletest SYSTEM EXCLUDE_FROM_ALL)
    else()
        message(STATUS "[DISKRON] Fetching GoogleTest via FetchContent...")
        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG        v1.14.0
        )
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()
endif()