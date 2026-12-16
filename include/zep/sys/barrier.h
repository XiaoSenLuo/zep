/*
 * Copyright (c) 2023 Carlo Caione <ccaione@baylibre.com>
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Portable barrier services (upstream sys/barrier.h with the builtin
 * implementation inlined: sequential-consistency compiler atomics expand to
 * the correct fence instruction on every supported architecture).
 */

#ifndef ZEP_INCLUDE_SYS_BARRIER_H_
#define ZEP_INCLUDE_SYS_BARRIER_H_

#include <zep/toolchain.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @addtogroup barrier_apis Barrier Services APIs
 * @ingroup utilities
 * @{
 */

/**
 * @brief Full/sequentially-consistent data memory barrier across cores.
 *
 * This routine acts as a synchronization fence between threads/cores and
 * prevents re-ordering of data accesses instructions across the barrier
 * instruction.
 */
static ALWAYS_INLINE void barrier_sync_synchronize(void)
{
	__atomic_thread_fence(__ATOMIC_SEQ_CST);
}

/**
 * @brief Full/sequentially-consistent data memory barrier.
 *
 * This routine acts as a synchronization fence between threads and prevents
 * re-ordering of data accesses instructions across the barrier instruction.
 */
static ALWAYS_INLINE void barrier_dmem_fence_full(void)
{
	__atomic_thread_fence(__ATOMIC_SEQ_CST);
}

/**
 * @brief Full/sequentially-consistent data synchronization barrier.
 *
 * Like @ref barrier_dmem_fence_full(), but has the additional effect of
 * blocking execution of any further instructions, not just loads or stores,
 * or both, until synchronization is complete.
 */
static ALWAYS_INLINE void barrier_dsync_fence_full(void)
{
	__atomic_thread_fence(__ATOMIC_SEQ_CST);
}

/**
 * @brief Full/sequentially-consistent instruction synchronization barrier.
 *
 * Used to guarantee that any subsequent instructions are fetched and to
 * ensure any previously executed context-changing operations have completed.
 */
static ALWAYS_INLINE void barrier_isync_fence_full(void)
{
	compiler_barrier();
}

/** @} */

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* ZEP_INCLUDE_SYS_BARRIER_H_ */
