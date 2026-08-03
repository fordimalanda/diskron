# ==============================================================================
# DISKRON Core Engine Target Setup
# ==============================================================================

add_library(diskron_core STATIC)

target_include_directories(diskron_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# Inclusion des règles de compilation de chaque sous-dossier
add_subdirectory(arch)
add_subdirectory(fs)
add_subdirectory(os)
add_subdirectory(protocols)
add_subdirectory(utils)

target_compile_features(diskron_core PUBLIC cxx_std_23)