/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Replacement for Zephyr's include/zephyr/linker/utils.h.
 *
 * linker_is_in_rodata() checks whether a pointer points into the read-only
 * data region. Define ZEP_LINKER_RODATA_BOUNDS and provide the
 * __rodata_region_start / __rodata_region_end linker symbols (see
 * tests-qemu/zep_qemu.ld) to enable the real check; without it every
 * pointer is conservatively assumed to be in rodata.
 */

#ifndef ZEP_INCLUDE_LINKER_UTILS_H_
#define ZEP_INCLUDE_LINKER_UTILS_H_

#include <stdbool.h>
#include <stdint.h>

#ifdef ZEP_LINKER_RODATA_BOUNDS
extern const char __rodata_region_start[];
extern const char __rodata_region_end[];

static inline bool linker_is_in_rodata(const void *addr)
{
	return (addr >= (const void *)__rodata_region_start) &&
	       (addr < (const void *)__rodata_region_end);
}
#else
static inline bool linker_is_in_rodata(const void *addr)
{
	return true;
}
#endif

#endif /* ZEP_INCLUDE_LINKER_UTILS_H_ */
