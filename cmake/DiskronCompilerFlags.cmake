# ==============================================================================
# DISKRON - Compiler Flags & Security Settings
# ==============================================================================
include_guard(GLOBAL)

function(diskron_apply_compiler_flags TARGET_NAME)
    target_compile_features(${TARGET_NAME} PUBLIC cxx_std_20)

    if(MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE
            /W4                 # Niveau d'avertissement élevé
            /permissive-        # Conformité stricte C++
            /utf-8              # Support UTF-8 natif
            /MP                 # Compilation multi-cœurs
            /sdl                # Contraintes de sécurité SDL
        )
        target_compile_definitions(${TARGET_NAME} PRIVATE
            _CRT_SECURE_NO_WARNINGS
            _UNICODE
            UNICODE
            WIN32_LEAN_AND_MEAN
            NOMINMAX
        )
    else()
        target_compile_options(${TARGET_NAME} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wshadow
            -Wconversion
            -fstack-protector-strong
            -fPIC
        )
    endif()
endfunction()