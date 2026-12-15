/*
 * Copyright (c) 2025, SECO Mind Srl
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stddef.h>
#include <stdint.h>
#include <zep/toolchain.h>
#include <zep/sys/uuid.h>

/*
 * Weak deterministic PRNG backing for uuid_generate_v4(). NOT suitable for
 * security sensitive use: the sequence is identical on every boot. Provide a
 * strong sys_rand_get() definition (e.g. reading a hardware RNG) to override.
 *
 * Uses the SplitMix64 generator.
 */
__weak void sys_rand_get(void *dst, size_t len)
{
	static uint64_t state;
	uint8_t *out = dst;

	if (state == 0) {
		/* Bootstrap the generator from a compile-time constant. */
		state = 0x9E3779B97F4A7C15ULL;
	}

	for (size_t i = 0; i < len; i++) {
		state += 0x9E3779B97F4A7C15ULL;
		uint64_t z = state;

		z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
		z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
		z = z ^ (z >> 31);
		out[i] = (uint8_t)z;
	}
}
