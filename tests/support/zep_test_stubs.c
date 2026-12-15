#include "zep_test_stubs.h"
#include <string.h>
#include <stdio.h>
#include <zep/toolchain.h>
#include <zep/sys/uuid.h>
#include <zep/sys/__assert.h>
#include <zep/sys/mpsc_pbuf.h>

static const uint8_t *rand_src;
static size_t rand_len;
static size_t rand_pos;

int zep_test_assert_print_calls;
int zep_test_assert_post_calls;
int zep_test_mpsc_lock_calls;
int zep_test_mpsc_unlock_calls;

void zep_test_rand_feed(const void *data, size_t len)
{
	rand_src = data;
	rand_len = len;
	rand_pos = 0;
}

void zep_test_rand_reset(void)
{
	rand_src = NULL;
	rand_len = 0;
	rand_pos = 0;
}

/* Strong override of the weak library default. */
void sys_rand_get(void *dst, size_t len)
{
	const uint8_t *src = dst;
	uint8_t pattern = 0xA5;

	if (rand_src != NULL) {
		for (size_t i = 0; i < len; i++) {
			((uint8_t *)dst)[i] = rand_src[rand_pos++ % rand_len];
		}
		return;
	}

	/* Fallback: repeating pattern. */
	for (size_t i = 0; i < len; i++) {
		((uint8_t *)dst)[i] = pattern + (uint8_t)i;
	}
	(void)src;
}

/* Strong overrides of the weak library defaults. */
void assert_print(const char *fmt, ...)
{
	(void)fmt;
	zep_test_assert_print_calls++;
}

void assert_post_action(const char *file, unsigned int line)
{
	(void)file;
	(void)line;
	zep_test_assert_post_calls++;
}

/* Test-supplied critical section hooks (no-op, counted). */
void mpsc_pbuf_lock(struct mpsc_pbuf_buffer *buffer)
{
	ARG_UNUSED(buffer);
	zep_test_mpsc_lock_calls++;
}

void mpsc_pbuf_unlock(struct mpsc_pbuf_buffer *buffer)
{
	ARG_UNUSED(buffer);
	zep_test_mpsc_unlock_calls++;
}
