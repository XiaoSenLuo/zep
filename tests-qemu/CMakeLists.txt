# QEMU Cortex-M4 test images for the zep logging/shell port.
#
# Build:  cmake -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=../cmake/arm-none-eabi.cmake
# Run:    powershell ../tests-qemu/run_qemu_tests.ps1  (or from this dir)

cmake_minimum_required(VERSION 3.20)

project(zep_qemu_tests C)

# Build the zep library from the parent directory.
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/.. ${CMAKE_CURRENT_BINARY_DIR}/zep)

# Directory with the generated iterable-section fragments (zep's CMakeLists
# preprocesses linker/*.ld.in into ${CMAKE_BINARY_DIR}/linker at configure
# time). zep_qemu.ld INCLUDEs them; -L makes ld resolve the INCLUDE.
get_directory_property(ZEP_LINKER_DIR DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/..
	ZEP_LINKER_DIR)

set(COMMON qemu_cmsis.c qemu_semihost.c qemu_backend.c test_harness.c)

function(qemu_test name)
	add_executable(${name} ${COMMON} ${name}.c)
	target_link_libraries(${name} PRIVATE zep)
	target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_LIST_DIR})
	target_compile_options(${name} PRIVATE -Wall -Wextra -Wno-unused-parameter -g)
	target_link_options(${name} PRIVATE
		-T ${CMAKE_CURRENT_LIST_DIR}/zep_qemu.ld
		-L${ZEP_LINKER_DIR}
		-nostartfiles
		-Wl,--gc-sections
		-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${name}.map
	)
	# Whole-archive zep so the section-registered core sources are kept
	# even though nothing references them directly from the tests.
	target_link_options(${name} PRIVATE
		-Wl,--whole-archive
		$<TARGET_FILE:zep>
		-Wl,--no-whole-archive
	)
	set_target_properties(${name} PROPERTIES
		LINK_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/zep_qemu.ld;${ZEP_LINKER_DIR}/zep_iterable_rom.ld;${ZEP_LINKER_DIR}/zep_iterable_ram.ld")
endfunction()

add_executable(test_registration ${COMMON} test_registration.c reg_module_b.c)
target_link_libraries(test_registration PRIVATE zep)
target_include_directories(test_registration PRIVATE ${CMAKE_CURRENT_LIST_DIR})
target_compile_options(test_registration PRIVATE -Wall -Wextra -Wno-unused-parameter -g)
target_link_options(test_registration PRIVATE
	-T ${CMAKE_CURRENT_LIST_DIR}/zep_qemu.ld
	-L${ZEP_LINKER_DIR}
	-nostartfiles
	-Wl,--gc-sections
	-Wl,--whole-archive
	$<TARGET_FILE:zep>
	-Wl,--no-whole-archive
	-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/test_registration.map
)
set_target_properties(test_registration PROPERTIES
	LINK_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/zep_qemu.ld;${ZEP_LINKER_DIR}/zep_iterable_rom.ld;${ZEP_LINKER_DIR}/zep_iterable_ram.ld")

qemu_test(test_logging)
qemu_test(test_shell)
