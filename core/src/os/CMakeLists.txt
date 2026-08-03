# Configuration de la couche OS pour DISKRON Core

if(WIN32)
    target_sources(diskron_core PRIVATE
        win32/win32_device.cpp
        win32/win32_ioctl.cpp
        win32/win32_privileges.cpp
        win32/win32_wmi.cpp
    )
elseif(UNIX AND NOT APPLE)
    target_sources(diskron_core PRIVATE
        linux/linux_device.cpp
    )
elseif(APPLE)
    target_sources(diskron_core PRIVATE
        macos/macos_device.cpp
    )
endif()