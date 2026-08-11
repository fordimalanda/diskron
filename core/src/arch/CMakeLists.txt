# ==============================================================================
# Configuration de la couche Optimisation Matérielle SIMD pour DISKRON Core
# ==============================================================================

target_sources(diskron_core PRIVATE
    cpu_id.cpp
)

# Active l'assembleur selon la plate-forme et l'architecture
if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64")
    enable_language(ASM_NASM OPTIONAL)
    if(CMAKE_ASM_NASM_COMPILER AND NOT CMAKE_ASM_NASM_COMPILER MATCHES "NOTFOUND")
        target_sources(diskron_core PRIVATE
            zero_fill_avx2.asm
            zero_fill_avx512.asm
        )
    endif()
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
    enable_language(ASM OPTIONAL)
    if(CMAKE_ASM_COMPILER_LOADED)
        target_sources(diskron_core PRIVATE
            zero_fill_neon.asm
        )
    endif()
endif()