/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Cache maintenance API (subset of upstream <zephyr/cache.h> used by the
 * ported code). Implementations are __weak no-ops in lib/os/zep_kernel_weak.c:
 * override them when the buffer is shared between cores with real caches
 * (e.g. SCB_CleanDCache_by_Addr / SCB_InvalidateDCache_by_Addr on Cortex-M).
 */

#ifndef ZEP_INCLUDE_SYS_CACHE_H_
#define ZEP_INCLUDE_SYS_CACHE_H_

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Write back a data cache range. */
void sys_cache_data_flush_range(void *addr, size_t size);

/** @brief Invalidate a data cache range. */
void sys_cache_data_invd_range(void *addr, size_t size);

/** @brief Write back and invalidate a data cache range. */
void sys_cache_data_flush_and_invd_range(void *addr, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* ZEP_INCLUDE_SYS_CACHE_H_ */
