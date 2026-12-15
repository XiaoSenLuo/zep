/* bitmask gap search component tests (lib/utils/bitmask.c). */
#include <unity.h>
#include <stdbool.h>
#include <zep/sys/util.h>

void setUp(void) {}
void tearDown(void) {}

void test_bitmask_find_gap_exact_fit(void)
{
	/* only bits 4..7 are free */
	TEST_ASSERT_EQUAL_INT(4, bitmask_find_gap(0xFFFFFF0F, 4, 32, false));
	TEST_ASSERT_EQUAL_INT(4, bitmask_find_gap(0xFFFFFF0F, 4, 32, true));
}

void test_bitmask_find_gap_first_match(void)
{
	/* free gaps: bits 8..11 (4 bits) and bits 16..23 (8 bits) */
	uint32_t mask = 0xFF00F0FF;

	/* first_match: first sufficient gap found (16) wins */
	TEST_ASSERT_EQUAL_INT(16, bitmask_find_gap(mask, 4, 32, true));
	/* best fit: smallest sufficient gap (8) wins */
	TEST_ASSERT_EQUAL_INT(8, bitmask_find_gap(mask, 4, 32, false));
}

void test_bitmask_find_gap_no_fit(void)
{
	/* only a 2-bit gap, 4 requested */
	TEST_ASSERT_EQUAL_INT(-1, bitmask_find_gap(0xFFFFFCFF, 4, 32, false));
}

void test_bitmask_find_gap_all_free(void)
{
	TEST_ASSERT_EQUAL_INT(0, bitmask_find_gap(0x0, 8, 32, false));
	TEST_ASSERT_EQUAL_INT(0, bitmask_find_gap(0x0, 8, 32, true));
}

void test_bitmask_find_gap_all_set(void)
{
	TEST_ASSERT_EQUAL_INT(-1, bitmask_find_gap(0xFFFFFFFF, 1, 32, false));
}

void test_bitmask_find_gap_total_bits_limit(void)
{
	/* bits above total_bits are treated as unavailable */
	uint32_t mask = 0x0F; /* low nibble set, bits 4..31 clear */

	TEST_ASSERT_EQUAL_INT(-1, bitmask_find_gap(mask, 4, 4, false));
	TEST_ASSERT_EQUAL_INT(4, bitmask_find_gap(mask, 4, 8, false));
}

void test_bitmask_find_gap_single_bit(void)
{
	/* bit 0 set, rest free */
	TEST_ASSERT_EQUAL_INT(1, bitmask_find_gap(0x1, 1, 32, false));
}
