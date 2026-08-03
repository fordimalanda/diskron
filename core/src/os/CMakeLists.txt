# ==============================================================================
# Configuration de la couche d'abstraction OS pour DISKRON Core
# ==============================================================================

if(WIN32)
    # --- WINDOWS ---
    target_sources(diskron_core PRIVATE
        win32/win32_device.cpp
        win32/win32_ioctl.cpp
        win32/win32_privileges.cpp
        win32/win32_wmi.cpp
    )

    target_link_libraries(diskron_core PRIVATE
        wbemuuid
        ole32
        oleaut32
    )

elseif(UNIX AND NOT APPLE)
    # --- LINUX ---
    target_sources(diskron_core PRIVATE
        common/posix_utils.cpp
        linux/linux_device.cpp
        linux/linux_ioctl.cpp
        linux/linux_udev.cpp
    )

    find_package(PkgConfig REQUIRED)
    pkg_check_modules(LIBUDEV REQUIRED libudev)

    target_include_directories(diskron_core PRIVATE ${LIBUDEV_INCLUDE_DIRS})
    target_link_libraries(diskron_core PRIVATE ${LIBUDEV_LIBRARIES})

elseif(APPLE)
    # --- macOS ---
    target_sources(diskron_core PRIVATE
        common/posix_utils.cpp
        macos/macos_device.cpp
        macos/macos_diskarb.cpp
        macos/macos_sysctl.cpp
    )

    find_library(IOKIT_FRAMEWORK IOKit REQUIRED)
    find_library(COREFOUNDATION_FRAMEWORK CoreFoundation REQUIRED)
    find_library(DISKARBITRATION_FRAMEWORK DiskArbitration REQUIRED)

    target_link_libraries(diskron_core PRIVATE
        ${IOKIT_FRAMEWORK}
        ${COREFOUNDATION_FRAMEWORK}
        ${DISKARBITRATION_FRAMEWORK}
    )
endif()