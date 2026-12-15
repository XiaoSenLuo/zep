/* UTF-8 component tests (lib/utils/utf8.c). */
#include <string.h>
#include <unity.h>
#include <zep/sys/util_utf8.h>

void setUp(void) {}
void tearDown(void) {}

void test_utf8_trunc_ascii(void)
{
	char s[] = "hello world";

	TEST_ASSERT_EQUAL_PTR(s, utf8_trunc(s));
	TEST_ASSERT_EQUAL_STRING("hello world", s);
}

void test_utf8_trunc_multibyte(void)
{
	/* U+20AC euro is 3 bytes; 2 euros = 6 bytes, 7th byte truncated mid-char */
	char s[8];

	memcpy(s, "\xe2\x82\xac\xe2\x82\xac\xe2", 7);
	s[7] = '\0';

	utf8_trunc(s);
	/* the incomplete 3rd euro must be cut entirely */
	TEST_ASSERT_EQUAL_UINT(6, strlen(s));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0xe2, 0x82, 0xac, 0xe2, 0x82, 0xac}),
				      (uint8_t *)s, 6);
}

void test_utf8_trunc_complete_chars_kept(void)
{
	char s[7];

	memcpy(s, "\xe2\x82\xac\xe2\x82\xac", 6);
	s[6] = '\0';

	utf8_trunc(s);
	TEST_ASSERT_EQUAL_UINT(6, strlen(s));
}

void test_utf8_trunc_empty(void)
{
	char s[] = "";

	utf8_trunc(s);
	TEST_ASSERT_EQUAL_UINT(0, strlen(s));
}

void test_utf8_lcpy_fits(void)
{
	char dst[16];

	TEST_ASSERT_EQUAL_PTR(dst, utf8_lcpy(dst, "hello", sizeof(dst)));
	TEST_ASSERT_EQUAL_STRING("hello", dst);
}

void test_utf8_lcpy_truncates_on_char_boundary(void)
{
	char dst[5];

	/* "euroeuro" = 2*3 + 2*3 bytes; only 4 destination bytes: one euro fits */
	TEST_ASSERT_EQUAL_PTR(dst, utf8_lcpy(dst, "\xe2\x82\xac\xe2\x82\xac", sizeof(dst)));
	TEST_ASSERT_EQUAL_UINT(3, strlen(dst));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0xe2, 0x82, 0xac, 0x00}), (uint8_t *)dst, 4);
}

void test_utf8_lcpy_ascii_truncation(void)
{
	char dst[4];

	utf8_lcpy(dst, "abcdef", sizeof(dst));
	TEST_ASSERT_EQUAL_STRING("abc", dst);
}

void test_utf8_lcpy_zero_size(void)
{
	char dst[1] = {'x'};

	utf8_lcpy(dst, "abc", 0);
	TEST_ASSERT_EQUAL_CHAR('x', dst[0]);
}

void test_utf8_count_chars_ascii(void)
{
	TEST_ASSERT_EQUAL_INT(5, utf8_count_chars("hello"));
	TEST_ASSERT_EQUAL_INT(0, utf8_count_chars(""));
}

void test_utf8_count_chars_multibyte(void)
{
	/* 2 euro signs (3 bytes each) + 2 ascii + nul (literals split to
	 * avoid greedy hex escapes swallowing the ascii letters) */
	TEST_ASSERT_EQUAL_INT(4, utf8_count_chars("\xe2\x82\xac" "\xe2\x82\xac" "ab"));
	/* 4-byte code point (U+1F600) x2 */
	TEST_ASSERT_EQUAL_INT(2, utf8_count_chars("\xf0\x9f\x98\x80" "\xf0\x9f\x98\x80"));
}
