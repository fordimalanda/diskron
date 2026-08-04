# ==============================================================================
# DISKRON - Address & Undefined Behavior Sanitizers Configuration
# ==============================================================================
include_guard(GLOBAL)

function(diskron_enable_sanitizers TARGET_NAME)
    if(MSVC)
        if(CMAKE_BUILD_TYPE STREQUAL "Debug")
            target_compile_options(${TARGET_NAME} PRIVATE /fsanitize=address)
        endif()
    else()
        if(CMAKE_BUILD_TYPE STREQUAL "Debug")
            target_compile_options(${TARGET_NAME} PRIVATE
                -fsanitize=address,undefined
                -fno-omit-frame-pointer
            )
            target_link_options(${TARGET_NAME} PRIVATE
                -fsanitize=address,undefined
            )
        endif()
    endif()
endfunction()