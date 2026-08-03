# ==============================================================================
# DISKRON CORE - Engine CMake Build Configuration
# ==============================================================================

# ------------------------------------------------------------------------------
# Source Files Aggregation
# ------------------------------------------------------------------------------
set(DISKRON_CORE_SOURCES
    src/utils/logger.cpp
    src/utils/buffer_pool.cpp
    src/arch/cpu_id.cpp
    src/protocols/nvme.cpp
    src/protocols/ata.cpp
    src/protocols/scsi.cpp
    src/fs/mbr_gpt.cpp
)

# ------------------------------------------------------------------------------
# OS-Specific Source Selection
# ------------------------------------------------------------------------------
if(WIN32)
    message(STATUS "[DISKRON CORE] Target OS: Windows (Win32 API / NTAPI)")
    list(APPEND DISKRON_CORE_SOURCES
        src/os/win32/win32_device.cpp
        src/os/win32/win32_ioctl.cpp
        src/os/win32/win32_privileges.cpp
    )
    set(OS_LIBS setupapi setupapi.lib ole32.lib oleaut32.lib wbemuuid.lib)
elseif(APPLE)
    message(STATUS "[DISKRON CORE] Target OS: macOS (IOKit Framework)")
    list(APPEND DISKRON_CORE_SOURCES
        src/os/macos/macos_device.cpp
        src/os/macos/macos_diskarb.cpp
    )
    find_library(IOKIT_LIB IOKit REQUIRED)
    find_library(COREFOUNDATION_LIB CoreFoundation REQUIRED)
    find_library(DISKARBITRATION_LIB DiskArbitration REQUIRED)
    set(OS_LIBS ${IOKIT_LIB} ${COREFOUNDATION_LIB} ${DISKARBITRATION_LIB})
elseif(UNIX AND NOT APPLE)
    message(STATUS "[DISKRON CORE] Target OS: Linux (POSIX / ioctl / udev)")
    list(APPEND DISKRON_CORE_SOURCES
        src/os/linux/linux_device.cpp
        src/os/linux/linux_ioctl.cpp
        src/os/linux/linux_udev.cpp
    )
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(LIBUDEV REQUIRED libudev)
    set(OS_LIBS ${LIBUDEV_LIBRARIES})
endif()

# ------------------------------------------------------------------------------
# Assembly / SIMD Optimizations (x86_64 NASM)
# ------------------------------------------------------------------------------
if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64")
    message(STATUS "[DISKRON CORE] Enabling x86_64 Assembly AVX-512 / AVX2 routines")
    list(APPEND DISKRON_CORE_SOURCES
        src/arch/zero_fill_avx2.asm
        src/arch/zero_fill_avx512.asm
    )
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
    message(STATUS "[DISKRON CORE] Enabling ARM64 NEON routines")
    list(APPEND DISKRON_CORE_SOURCES
        src/arch/zero_fill_neon.asm
    )
endif()

# ------------------------------------------------------------------------------
# Target Definition (Shared Library)
# ------------------------------------------------------------------------------
add_library(diskron_core SHARED ${DISKRON_CORE_SOURCES})

# Export Symbols Macro Definition
target_compile_definitions(diskron_core PRIVATE DISKRON_CORE_EXPORTS)

# Include Directories
target_include_directories(diskron_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Link Libraries
target_link_libraries(diskron_core PRIVATE ${OS_LIBS})

if(TARGET spdlog)
    target_link_libraries(diskron_core PRIVATE spdlog::spdlog)
endif()

# Set Target Properties
set_target_properties(diskron_core PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    OUTPUT_NAME "diskron_core"
)