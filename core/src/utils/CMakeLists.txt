# ==============================================================================
# Configuration des utilitaires communs (Logging, Memory-Mapping, Buffer Pool)
# ==============================================================================

target_sources(diskron_core PRIVATE
    buffer_pool.cpp
    logger.cpp
    memory_map.cpp
)