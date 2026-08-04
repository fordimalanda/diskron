# ==============================================================================
# DISKRON - NASM Assembler Finder
# ==============================================================================
find_program(NASM_EXECUTABLE
    NAMES nasm nasm.exe
    PATHS
        "C:/Program Files/NASM"
        "C:/NASM"
        "/usr/bin"
        "/usr/local/bin"
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(NASM DEFAULT_MSG NASM_EXECUTABLE)

if(NASM_FOUND)
    set(NASM_FLAGS "-f win64" CACHE STRING "NASM flags")
    message(STATUS "[DISKRON] NASM found: ${NASM_EXECUTABLE}")
endif()