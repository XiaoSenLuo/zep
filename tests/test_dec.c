/* decimal string component tests (lib/utils/dec.c). */
#include <string.h>
#include <unity.h>
#include <zep/sys/util.h>

void setUp(void) {}
void tearDown(void) {}

void test_u8_to_dec_zero(void)
{
	char buf[4];

	TEST_ASSERT_EQUAL_UINT8(1, u8_to_dec(buf, sizeof(buf), 0));
	TEST_ASSERT_EQUAL_STRING("0", buf);
}

void test_u8_to_dec_single_digit(void)
{
	char buf[4];

	TEST_ASSERT_EQUAL_UINT8(1, u8_to_dec(buf, sizeof(buf), 7));
	TEST_ASSERT_EQUAL_STRING("7", buf);
}

void test_u8_to_dec_two_digits(void)
{
	char buf[4];

	TEST_ASSERT_EQUAL_UINT8(2, u8_to_dec(buf, sizeof(buf), 42));
	TEST_ASSERT_EQUAL_STRING("42", buf);
}

void test_u8_to_dec_max(void)
{
	char buf[4];

	TEST_ASSERT_EQUAL_UINT8(3, u8_to_dec(buf, sizeof(buf), 255));
	TEST_ASSERT_EQUAL_STRING("255", buf);
}

void test_u8_to_dec_buffer_without_room_for_nul(void)
{
	char buf[3];

	/* exactly fits "255", no NUL terminator written */
	TEST_ASSERT_EQUAL_UINT8(3, u8_to_dec(buf, sizeof(buf), 255));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){'2', '5', '5'}), (uint8_t *)buf, 3);
}

void test_u8_to_dec_small_buffer_truncates(void)
{
	char buf[2];

	/* digits are produced most-significant first */
	TEST_ASSERT_EQUAL_UINT8(2, u8_to_dec(buf, sizeof(buf), 255));
	TEST_ASSERT_EQUAL_UINT8('2', buf[0]);
	TEST_ASSERT_EQUAL_UINT8('5', buf[1]);
}
