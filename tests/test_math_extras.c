/* math_extras component tests (sys/math_extras.h + math_extras_impl.h). */
#include <unity.h>
#include <stdint.h>
#include <zep/sys/math_extras.h>

void setUp(void) {}
void tearDown(void) {}

void test_add_overflow_no_overflow(void)
{
	uint32_t r;

	TEST_ASSERT_FALSE(u32_add_overflow(0xFFFFFFFEu, 1, &r));
	TEST_ASSERT_EQUAL_UINT32(0xFFFFFFFFu, r);
	uint16_t r16;

	TEST_ASSERT_FALSE(u16_add_overflow(1000, 23, &r16));
	TEST_ASSERT_EQUAL_UINT16(1023, r16);
	uint64_t r64;

	TEST_ASSERT_FALSE(u64_add_overflow(0xFFFFFFFFULL, 1, &r64));
	TEST_ASSERT_EQUAL_UINT64(0x100000000ULL, r64);
	size_t rs;

	TEST_ASSERT_FALSE(size_add_overflow(1, 2, &rs));
	TEST_ASSERT_EQUAL_UINT(3, rs);
}

void test_add_overflow_detected(void)
{
	uint32_t r = 0;

	TEST_ASSERT_TRUE(u32_add_overflow(0xFFFFFFFFu, 1, &r));
	TEST_ASSERT_EQUAL_UINT32(0, r);

	uint16_t r16 = 0;

	TEST_ASSERT_TRUE(u16_add_overflow(0xFFFF, 1, &r16));
	TEST_ASSERT_EQUAL_UINT16(0, r16);

	uint64_t r64 = 0;

	TEST_ASSERT_TRUE(u64_add_overflow(0xFFFFFFFFFFFFFFFFULL, 1, &r64));
	TEST_ASSERT_EQUAL_UINT64(0, r64);

	size_t rs = 0;

	TEST_ASSERT_TRUE(size_add_overflow(SIZE_MAX, 1, &rs));
	TEST_ASSERT_EQUAL_UINT(0, rs);
}

void test_mul_overflow_no_overflow(void)
{
	uint32_t r;

	TEST_ASSERT_FALSE(u32_mul_overflow(0x10000u, 0xFFFFu, &r));
	TEST_ASSERT_EQUAL_UINT32(0xFFFF0000u, r);

	uint16_t r16;

	TEST_ASSERT_FALSE(u16_mul_overflow(300, 218, &r16));
	TEST_ASSERT_EQUAL_UINT16(65400, r16);

	uint64_t r64;

	TEST_ASSERT_FALSE(u64_mul_overflow(0x100000000ULL, 0xFFFFFFFFULL, &r64));
	TEST_ASSERT_EQUAL_UINT64(0xFFFFFFFF00000000ULL, r64);

	size_t rs;

	TEST_ASSERT_FALSE(size_mul_overflow(100, 10, &rs));
	TEST_ASSERT_EQUAL_UINT(1000, rs);
}

void test_mul_overflow_detected(void)
{
	uint32_t r = 0;

	TEST_ASSERT_TRUE(u32_mul_overflow(0xFFFFFFFFu, 2, &r));

	uint16_t r16 = 0;

	TEST_ASSERT_TRUE(u16_mul_overflow(1000, 1000, &r16));

	uint64_t r64 = 0;

	TEST_ASSERT_TRUE(u64_mul_overflow(0x8000000000000000ULL, 4, &r64));

	size_t rs = 0;

	TEST_ASSERT_TRUE(size_mul_overflow(SIZE_MAX, 2, &rs));
}

void test_count_leading_zeros(void)
{
	TEST_ASSERT_EQUAL_INT(31, u32_count_leading_zeros(1));
	TEST_ASSERT_EQUAL_INT(0, u32_count_leading_zeros(0x80000000));
	TEST_ASSERT_EQUAL_INT(1, u32_count_leading_zeros(0x40000000));
	TEST_ASSERT_EQUAL_INT(16, u32_count_leading_zeros(0x8000));

	TEST_ASSERT_EQUAL_INT(63, u64_count_leading_zeros(1));
	TEST_ASSERT_EQUAL_INT(0, u64_count_leading_zeros(0x8000000000000000ULL));
	TEST_ASSERT_EQUAL_INT(32, u64_count_leading_zeros(0x80000000));
}

void test_count_trailing_zeros(void)
{
	TEST_ASSERT_EQUAL_INT(0, u32_count_trailing_zeros(1));
	TEST_ASSERT_EQUAL_INT(31, u32_count_trailing_zeros(0x80000000));
	TEST_ASSERT_EQUAL_INT(4, u32_count_trailing_zeros(0x70));

	TEST_ASSERT_EQUAL_INT(0, u64_count_trailing_zeros(1));
	TEST_ASSERT_EQUAL_INT(63, u64_count_trailing_zeros(0x8000000000000000ULL));
	TEST_ASSERT_EQUAL_INT(32, u64_count_trailing_zeros(0x100000000ULL));
}
