cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

project(zep
    VERSION 1.0.0
    DESCRIPTION "Standalone tool library extracted from Zephyr (no OS dependencies)"
    LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# ---------------------------------------------------------------------------
# Library
# ---------------------------------------------------------------------------

add_library(zep STATIC
    lib/assert.c
    lib/crc/crc4_sw.c
    lib/crc/crc7_sw.c
    lib/crc/crc8_sw.c
    lib/crc/crc16_sw.c
    lib/crc/crc24_sw.c
    lib/crc/crc32_sw.c
    lib/crc/crc32c_sw.c
    lib/crc/crc32k_4_2_sw.c
    lib/os/mpsc_pbuf.c
    lib/os/mpsc_lock.c
    lib/smf/smf.c
    lib/utils/base64.c
    lib/utils/bitmask.c
    lib/utils/dec.c
    lib/utils/hex.c
    lib/utils/rb.c
    lib/utils/rand_stub.c
    lib/utils/ring_buffer.c
    lib/utils/utf8.c
    lib/uuid/uuid.c
)

add_library(zep::zep ALIAS zep)

set_target_properties(zep PROPERTIES
    OUTPUT_NAME zep
    EXPORT_NAME zep
    POSITION_INDEPENDENT_CODE ON
)

target_compile_features(zep PUBLIC c_std_11)
set_target_properties(zep PROPERTIES C_EXTENSIONS ON)

target_include_directories(zep
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(zep PRIVATE
        -Wall
        -Wextra
        -Wno-unused-parameter
        -ffunction-sections
        -fdata-sections
    )
endif()

# ---------------------------------------------------------------------------
# Install & export (standard CMake package: find_package(zep) -> zep::zep)
# ---------------------------------------------------------------------------

install(TARGETS zep
    EXPORT zepTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)

set(ZEP_INSTALL_CMAKEDIR ${CMAKE_INSTALL_LIBDIR}/cmake/zep
    CACHE STRING "Path to zep CMake package config files")

install(EXPORT zepTargets
    FILE zepTargets.cmake
    NAMESPACE zep::
    DESTINATION ${ZEP_INSTALL_CMAKEDIR}
)

configure_package_config_file(
    cmake/zepConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfig.cmake
    INSTALL_DESTINATION ${ZEP_INSTALL_CMAKEDIR}
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfigVersion.cmake
    DESTINATION ${ZEP_INSTALL_CMAKEDIR}
)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
# Unit tests are driven by Ceedling (Unity), not by CMake/CTest:
#   powershell tools/run_tests.ps1
# (installs ceedling + gems into build/gems, never the system GEM_HOME)
