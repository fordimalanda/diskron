# ==============================================================================
# Configuration des composants FileSystem & Partitioning pour DISKRON Core
# ==============================================================================

target_sources(diskron_core PRIVATE
    fat32_builder.cpp
    ext4_builder.cpp
    ntfs_builder.cpp
    mbr_gpt.cpp
)