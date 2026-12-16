/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Linker-script macros for zep iterable sections. Modeled after upstream
 * include/zephyr/linker/iterable_sections.h but region-agnostic: the macros
 * emit only statement bodies (symbol + KEEP + alignment), intended to be
 * used INSIDE an existing output section (ROM: .text/.rodata, RAM: .data).
 *
 * This header is consumed by the C preprocessor (gcc -E -P), not by the
 * compiler: see linker .ld.in files and the generation rule in CMakeLists.txt.
 */

#ifndef ZEP_LINKER_ITERABLE_SECTIONS_H_
#define ZEP_LINKER_ITERABLE_SECTIONS_H_

/* Element alignment inside iterable sections (4 bytes on 32-bit targets,
 * keep 4 unconditionally: it is also a valid minimum on 64-bit hosts). */
#ifndef Z_LINK_ITERABLE_SUBALIGN
#define Z_LINK_ITERABLE_SUBALIGN 4
#endif

/*
 * Emit the body of one iterable section: list start/end symbols and the
 * sorted, garbage-collection-proof input wildcard matching the placement
 * pattern used by TYPE_SECTION_ITERABLE()/STRUCT_SECTION_ITERABLE().
 */
#define Z_LINK_ITERABLE(struct_type) \
	. = ALIGN(Z_LINK_ITERABLE_SUBALIGN); \
	_##struct_type##_list_start = .; \
	KEEP(*(SORT_BY_NAME(._##struct_type.static.*))); \
	_##struct_type##_list_end = .;

/* Body variant that allows garbage collection of unreferenced entries. */
#define Z_LINK_ITERABLE_GC_ALLOWED(struct_type) \
	. = ALIGN(Z_LINK_ITERABLE_SUBALIGN); \
	_##struct_type##_list_start = .; \
	*(SORT_BY_NAME(._##struct_type.static.*)); \
	_##struct_type##_list_end = .;

#endif /* ZEP_LINKER_ITERABLE_SECTIONS_H_ */
