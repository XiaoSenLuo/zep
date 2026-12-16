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
    lib/os/spsc_pbuf.c
    lib/os/zep_kernel_weak.c
    lib/os/zep_kernel.c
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
    # cbprintf / printk
    lib/cbprintf/cbprintf_packaged.c
    lib/cbprintf/cbprintf_complete.c
    lib/cbprintf/cbprintf_nano.c
    lib/cbprintf/printk.c
    # sys_heap (portable allocator used by k_heap defaults)
    lib/heap/heap.c
    # posix
    lib/posix/fnmatch.c
    # logging core
    lib/logging/log_core.c
    lib/logging/log_msg.c
    lib/logging/log_mgmt.c
    lib/logging/log_cache.c
    lib/logging/log_output.c
    lib/logging/log_output_dict.c
    lib/logging/log_output_custom.c
    lib/logging/log_minimal.c
    lib/logging/log_cmds.c
    lib/logging/zep_syscall_wrappers.c
    # logging: gated (empty translation units unless CONFIG_* enabled)
    lib/logging/log_multidomain_link.c
    lib/logging/log_link_ipc_service.c
    lib/logging/log_output_syst.c
    lib/logging/frontends/log_frontend_stmesp.c
    lib/logging/frontends/log_frontend_stmesp_demux.c
    lib/logging/frontends/log_frontend_dict_uart.c
    # shell core
    lib/shell/shell.c
    lib/shell/shell_ops.c
    lib/shell/shell_utils.c
    lib/shell/shell_fprintf.c
    lib/shell/shell_help.c
    lib/shell/shell_cmds.c
    lib/shell/shell_history.c
    lib/shell/shell_wildcard.c
    lib/shell/shell_log_backend.c
)

add_library(zep::zep ALIAS zep)

set_target_properties(zep PROPERTIES
    OUTPUT_NAME zep
    EXPORT_NAME zep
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
# Linker-script fragment generation
# ---------------------------------------------------------------------------
# zep logging/shell registration uses Zephyr-style iterable linker sections.
# The required section placement is expressed in linker/*.ld.in sources
# (extracted from Zephyr's common-rom-logging.ld / common-rom-misc.ld /
# common-ram.ld) and preprocessed here with the C compiler into plain-ld
# fragments at <build>/linker/. Applications pick them up with GNU ld's
# INCLUDE directive (inside .text for the ROM fragment, .data for the RAM
# fragment) and pass -L<build>/linker to the link:
#
#     .text : { ... INCLUDE zep_iterable_rom.ld } > FLASH
#     .data : { ... INCLUDE zep_iterable_ram.ld } > RAM AT > FLASH
#
# When commands/backends live inside a separate static library, link that
# library with --whole-archive.

set(ZEP_LINKER_OUT_DIR ${CMAKE_BINARY_DIR}/linker)
file(MAKE_DIRECTORY ${ZEP_LINKER_OUT_DIR})
set(ZEP_LINKER_GENERATED
    ${ZEP_LINKER_OUT_DIR}/zep_iterable_rom.ld
    ${ZEP_LINKER_OUT_DIR}/zep_iterable_ram.ld
)

foreach(_frag rom ram)
    execute_process(
        COMMAND ${CMAKE_C_COMPILER} -E -P -C -x c
            -I${CMAKE_CURRENT_SOURCE_DIR}/include
            ${CMAKE_CURRENT_SOURCE_DIR}/linker/zep_iterable_${_frag}.ld.in
        OUTPUT_FILE ${ZEP_LINKER_OUT_DIR}/zep_iterable_${_frag}.ld
        RESULT_VARIABLE _ldpp_result)
    if(NOT _ldpp_result EQUAL 0)
        message(FATAL_ERROR "zep: preprocessing linker fragment zep_iterable_${_frag}.ld.in failed")
    endif()
endforeach()

set_directory_properties(PROPERTIES
    ZEP_LINKER_DIR ${ZEP_LINKER_OUT_DIR})

message(STATUS "zep: generated linker fragments in ${ZEP_LINKER_OUT_DIR} (INCLUDE zep_iterable_rom.ld in .text, INCLUDE zep_iterable_ram.ld in .data; add -L${ZEP_LINKER_OUT_DIR} to the link)")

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

# Install the preprocessed linker fragments (and their .ld.in sources) so
# find_package(zep) consumers can INCLUDE them from the install tree.
install(FILES ${ZEP_LINKER_GENERATED}
    DESTINATION ${CMAKE_INSTALL_DATADIR}/zep/linker
)
install(FILES
    linker/zep_iterable_rom.ld.in
    linker/zep_iterable_ram.ld.in
    DESTINATION ${CMAKE_INSTALL_DATADIR}/zep/linker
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

# zepConfig.cmake variables pointing at the installed linker fragments.
set(ZEP_LINKER_DIR_INSTALL_RELPATH
    "../../../${CMAKE_INSTALL_DATADIR}/zep/linker")

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_file(
    cmake/zepConfigVar.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfigVar.cmake
    @ONLY
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfigVar.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/zepConfigVersion.cmake
    DESTINATION ${ZEP_INSTALL_CMAKEDIR}
)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
# Unit tests are driven by Ceedling (Unity), not by CMake/CTest:
#   powershell tools/run_tests.ps1
# (installs ceedling + gems into build/gems, never the system GEM_HOME)
