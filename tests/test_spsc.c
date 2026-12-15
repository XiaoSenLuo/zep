/* SPSC lock-free queue component tests (sys/spsc_lockfree.h). */
#include <string.h>
#include <unity.h>
#include <zep/sys/spsc_lockfree.h>

SPSC_DEFINE(q8, uint32_t, 8);

void setUp(void)
{
	spsc_reset(&q8);
}

void tearDown(void) {}

void test_spsc_define_sizes(void)
{
	TEST_ASSERT_EQUAL_UINT(8, spsc_size(&q8));
	TEST_ASSERT_EQUAL_UINT(0, spsc_consumable(&q8));
	/* acquirable is reported as (in + acquire - out) - size (negative of free) */
	TEST_ASSERT_EQUAL_UINT(0, spsc_acquirable(&q8) + spsc_size(&q8));
}

void test_spsc_acquire_produce_consume_release(void)
{
	uint32_t *slot = spsc_acquire(&q8);

	TEST_ASSERT_NOT_NULL(slot);
	*slot = 0xCAFEBABE;
	spsc_produce(&q8);
	TEST_ASSERT_EQUAL_UINT(1, spsc_consumable(&q8));

	const uint32_t *item = spsc_consume(&q8);

	TEST_ASSERT_NOT_NULL(item);
	TEST_ASSERT_EQUAL_UINT32(0xCAFEBABE, *item);
	spsc_release(&q8);
	TEST_ASSERT_EQUAL_UINT(0, spsc_consumable(&q8));
	TEST_ASSERT_NULL(spsc_consume(&q8));
}

void test_spsc_full_returns_null(void)
{
	for (int i = 0; i < 8; i++) {
		TEST_ASSERT_NOT_NULL(spsc_acquire(&q8));
		spsc_produce(&q8);
	}
	TEST_ASSERT_NULL(spsc_acquire(&q8));
	TEST_ASSERT_EQUAL_UINT(8, spsc_consumable(&q8));
}

void test_spsc_fifo_order(void)
{
	for (uint32_t i = 0; i < 8; i++) {
		uint32_t *slot = spsc_acquire(&q8);

		TEST_ASSERT_NOT_NULL(slot);
		*slot = i;
		spsc_produce(&q8);
	}
	for (uint32_t i = 0; i < 8; i++) {
		const uint32_t *item = spsc_consume(&q8);

		TEST_ASSERT_NOT_NULL(item);
		TEST_ASSERT_EQUAL_UINT32(i, *item);
		spsc_release(&q8);
	}
	TEST_ASSERT_NULL(spsc_consume(&q8));
}

void test_spsc_acquire_without_produce(void)
{
	/* acquired but not produced slots are not consumable */
	TEST_ASSERT_NOT_NULL(spsc_acquire(&q8));
	TEST_ASSERT_NOT_NULL(spsc_acquire(&q8));
	TEST_ASSERT_EQUAL_UINT(0, spsc_consumable(&q8));
	spsc_drop_all(&q8);
	TEST_ASSERT_NOT_NULL(spsc_acquire(&q8));
}

void test_spsc_produce_all_release_all(void)
{
	for (int i = 0; i < 4; i++) {
		uint32_t *slot = spsc_acquire(&q8);

		TEST_ASSERT_NOT_NULL(slot);
		*slot = (uint32_t)i;
	}
	TEST_ASSERT_EQUAL_UINT(0, spsc_consumable(&q8));
	spsc_produce_all(&q8);
	TEST_ASSERT_EQUAL_UINT(4, spsc_consumable(&q8));

	for (int i = 0; i < 4; i++) {
		const uint32_t *item = spsc_consume(&q8);

		TEST_ASSERT_NOT_NULL(item);
		TEST_ASSERT_EQUAL_UINT32((uint32_t)i, *item);
	}
	spsc_release_all(&q8);
	TEST_ASSERT_EQUAL_UINT(0, spsc_consumable(&q8));
}

void test_spsc_peek_and_next(void)
{
	for (uint32_t i = 0; i < 3; i++) {
		*spsc_acquire(&q8) = i;
		spsc_produce(&q8);
	}

	const uint32_t *peek = spsc_peek(&q8);

	TEST_ASSERT_NOT_NULL(peek);
	TEST_ASSERT_EQUAL_UINT32(0, *peek);
	/* peek does not consume */
	TEST_ASSERT_EQUAL_UINT(3, spsc_consumable(&q8));

	const uint32_t *item = spsc_consume(&q8);

	TEST_ASSERT_NOT_NULL(item);
	const uint32_t *next = spsc_next(&q8, item);

	TEST_ASSERT_NOT_NULL(next);
	TEST_ASSERT_EQUAL_UINT32(1, *next);
	const uint32_t *prev = spsc_prev(&q8, next);

	TEST_ASSERT_NOT_NULL(prev);
	TEST_ASSERT_EQUAL_UINT32(0, *prev);
}

void test_spsc_next_at_end(void)
{
	for (uint32_t i = 0; i < 2; i++) {
		*spsc_acquire(&q8) = i;
		spsc_produce(&q8);
	}

	const uint32_t *item = spsc_consume(&q8);

	TEST_ASSERT_NOT_NULL(item);
	/* last unconsumed item has no next */
	TEST_ASSERT_NULL(spsc_next(&q8, item + 1));
}

void test_spsc_reset(void)
{
	*spsc_acquire(&q8) = 1;
	spsc_produce(&q8);
	spsc_reset(&q8);
	TEST_ASSERT_EQUAL_UINT(0, spsc_consumable(&q8));
	TEST_ASSERT_NOT_NULL(spsc_acquire(&q8));
	spsc_drop_all(&q8);
}

void test_spsc_wraparound_many_items(void)
{
	for (int round = 0; round < 10; round++) {
		for (uint32_t i = 0; i < 5; i++) {
			uint32_t *slot = spsc_acquire(&q8);

			TEST_ASSERT_NOT_NULL(slot);
			*slot = (uint32_t)round * 5 + i;
			spsc_produce(&q8);
		}
		for (uint32_t i = 0; i < 5; i++) {
			const uint32_t *item = spsc_consume(&q8);

			TEST_ASSERT_NOT_NULL(item);
			TEST_ASSERT_EQUAL_UINT32((uint32_t)round * 5 + i, *item);
			spsc_release(&q8);
		}
	}
}
