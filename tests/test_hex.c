/* hex conversion component tests (lib/utils/hex.c). */
#include <string.h>
#include <errno.h>
#include <unity.h>
#include <zep/sys/util.h>

void setUp(void) {}
void tearDown(void) {}

void test_char2hex_digits(void)
{
	uint8_t x = 0xFF;

	TEST_ASSERT_EQUAL_INT(0, char2hex('0', &x));
	TEST_ASSERT_EQUAL_UINT8(0, x);
	TEST_ASSERT_EQUAL_INT(0, char2hex('9', &x));
	TEST_ASSERT_EQUAL_UINT8(9, x);
}

void test_char2hex_lower_upper(void)
{
	uint8_t x = 0;

	TEST_ASSERT_EQUAL_INT(0, char2hex('a', &x));
	TEST_ASSERT_EQUAL_UINT8(10, x);
	TEST_ASSERT_EQUAL_INT(0, char2hex('f', &x));
	TEST_ASSERT_EQUAL_UINT8(15, x);
	TEST_ASSERT_EQUAL_INT(0, char2hex('A', &x));
	TEST_ASSERT_EQUAL_UINT8(10, x);
	TEST_ASSERT_EQUAL_INT(0, char2hex('F', &x));
	TEST_ASSERT_EQUAL_UINT8(15, x);
}

void test_char2hex_invalid(void)
{
	uint8_t x = 0;

	TEST_ASSERT_EQUAL_INT(-EINVAL, char2hex('g', &x));
	TEST_ASSERT_EQUAL_INT(-EINVAL, char2hex('Z', &x));
	TEST_ASSERT_EQUAL_INT(-EINVAL, char2hex('0' - 1, &x));
	TEST_ASSERT_EQUAL_INT(-EINVAL, char2hex('9' + 1, &x));
}

void test_hex2char(void)
{
	char c = 0;

	TEST_ASSERT_EQUAL_INT(0, hex2char(0, &c));
	TEST_ASSERT_EQUAL_CHAR('0', c);
	TEST_ASSERT_EQUAL_INT(0, hex2char(9, &c));
	TEST_ASSERT_EQUAL_CHAR('9', c);
	TEST_ASSERT_EQUAL_INT(0, hex2char(10, &c));
	TEST_ASSERT_EQUAL_CHAR('a', c);
	TEST_ASSERT_EQUAL_INT(0, hex2char(15, &c));
	TEST_ASSERT_EQUAL_CHAR('f', c);
	TEST_ASSERT_EQUAL_INT(-EINVAL, hex2char(16, &c));
	TEST_ASSERT_EQUAL_INT(-EINVAL, hex2char(255, &c));
}

void test_bin2hex(void)
{
	const uint8_t buf[3] = {0xDE, 0xAD, 0x0F};
	char hex[8];

	TEST_ASSERT_EQUAL_UINT(6, bin2hex(buf, 3, hex, sizeof(hex)));
	TEST_ASSERT_EQUAL_STRING("dead0f", hex);
}

void test_bin2hex_empty(void)
{
	uint8_t buf[1] = {0};
	char hex[1];

	TEST_ASSERT_EQUAL_UINT(0, bin2hex(buf, 0, hex, sizeof(hex)));
	TEST_ASSERT_EQUAL_CHAR('\0', hex[0]);
}

void test_bin2hex_buffer_too_small(void)
{
	const uint8_t buf[2] = {1, 2};
	char hex[4]; /* needs 2*2+1 = 5 */

	TEST_ASSERT_EQUAL_UINT(0, bin2hex(buf, 2, hex, sizeof(hex)));
}

void test_hex2bin_even(void)
{
	const char *hex = "dead0f";
	uint8_t buf[3];

	TEST_ASSERT_EQUAL_UINT(3, hex2bin(hex, 6, buf, sizeof(buf)));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0xDE, 0xAD, 0x0F}), buf, 3);
}

void test_hex2bin_odd_length(void)
{
	const char *hex = "f0f";
	uint8_t buf[2];

	/* leading zero nibble is inserted for the first digit */
	TEST_ASSERT_EQUAL_UINT(2, hex2bin(hex, 3, buf, sizeof(buf)));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x0F, 0x0F}), buf, 2);
}

void test_hex2bin_invalid_char(void)
{
	const char *hex = "zz";
	uint8_t buf[1];

	TEST_ASSERT_EQUAL_UINT(0, hex2bin(hex, 2, buf, sizeof(buf)));
}

void test_hex2bin_buffer_too_small(void)
{
	const char *hex = "aabb";
	uint8_t buf[1];

	TEST_ASSERT_EQUAL_UINT(0, hex2bin(hex, 4, buf, sizeof(buf)));
}

void test_hex_roundtrip(void)
{
	const uint8_t in[5] = {0x00, 0x12, 0x34, 0xAB, 0xFF};
	uint8_t out[5];
	char hex[11];

	TEST_ASSERT_EQUAL_UINT(10, bin2hex(in, 5, hex, sizeof(hex)));
	TEST_ASSERT_EQUAL_UINT(5, hex2bin(hex, 10, out, sizeof(out)));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(in, out, 5);
}
