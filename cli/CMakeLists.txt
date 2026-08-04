# ==============================================================================
# DISKRON CLI - Command Line Application CMake Build
# ==============================================================================
cmake_minimum_required(VERSION 3.16)

set(DISKRON_CLI_SOURCES
    src/main.cpp
    src/commands/format_cmd.cpp
    src/commands/erase_cmd.cpp
    src/commands/inspect_cmd.cpp
    src/commands/list_cmd.cpp
    src/ui/progress_bar.cpp
)

add_executable(diskron_cli ${DISKRON_CLI_SOURCES})

# Inclusion des headers publics du Core et du CLI
target_include_directories(diskron_cli
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/core/include
)

# Inclusion de CLI11 depuis third_party/FetchContent si présent, ou système
if(TARGET CLI11::CLI11)
    target_link_libraries(diskron_cli PRIVATE CLI11::CLI11)
elseif(TARGET CLI11)
    target_link_libraries(diskron_cli PRIVATE CLI11)
elseif(EXISTS "${CMAKE_SOURCE_DIR}/third_party/CLI11/include")
    target_include_directories(diskron_cli PRIVATE ${CMAKE_SOURCE_DIR}/third_party/CLI11/include)
else()
    find_package(CLI11 REQUIRED)
    target_link_libraries(diskron_cli PRIVATE CLI11::CLI11)
endif()

# Liaison avec la DLL / Shared Library core
target_link_libraries(diskron_cli PRIVATE diskron_core)

set_target_properties(diskron_cli PROPERTIES
    OUTPUT_NAME "diskron"
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)