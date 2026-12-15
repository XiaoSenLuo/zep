/* base64 component tests (lib/utils/base64.c). */
#include <string.h>
#include <errno.h>
#include <unity.h>
#include <zep/sys/base64.h>

void setUp(void) {}
void tearDown(void) {}

void test_base64_encode_empty(void)
{
	uint8_t dst[4];
	size_t olen = 0;

	TEST_ASSERT_EQUAL_INT(0, base64_encode(dst, sizeof(dst), &olen, (const uint8_t *)"", 0));
	TEST_ASSERT_EQUAL_UINT(0, olen);
}

void test_base64_encode_known_vectors(void)
{
	uint8_t dst[16];
	size_t olen;

	olen = 0;
	TEST_ASSERT_EQUAL_INT(0, base64_encode(dst, sizeof(dst), &olen, (const uint8_t *)"foobar", 6));
	TEST_ASSERT_EQUAL_STRING("Zm9vYmFy", (char *)dst);
	TEST_ASSERT_EQUAL_UINT(8, olen);

	olen = 0;
	TEST_ASSERT_EQUAL_INT(0, base64_encode(dst, sizeof(dst), &olen, (const uint8_t *)"foob", 4));
	TEST_ASSERT_EQUAL_STRING("Zm9vYg==", (char *)dst);
	TEST_ASSERT_EQUAL_UINT(8, olen);

	olen = 0;
	TEST_ASSERT_EQUAL_INT(0, base64_encode(dst, sizeof(dst), &olen, (const uint8_t *)"fooba", 5));
	TEST_ASSERT_EQUAL_STRING("Zm9vYmE=", (char *)dst);
	TEST_ASSERT_EQUAL_UINT(8, olen);
}

void test_base64_encode_buffer_too_small(void)
{
	uint8_t dst[4];
	size_t olen = 0;

	/* needs 8 chars + NUL */
	TEST_ASSERT_EQUAL_INT(-ENOMEM, base64_encode(dst, sizeof(dst), &olen,
						     (const uint8_t *)"foobar", 6));
	TEST_ASSERT_EQUAL_UINT(9, olen);
}

void test_base64_encode_size_query(void)
{
	size_t olen = 0;

	/* NULL destination behaves like a too-small buffer but reports the size */
	TEST_ASSERT_EQUAL_INT(-ENOMEM, base64_encode(NULL, 0, &olen,
						     (const uint8_t *)"foobar", 6));
	TEST_ASSERT_EQUAL_UINT(9, olen);
}

void test_base64_decode_known_vectors(void)
{
	uint8_t dst[16];
	size_t olen;

	olen = 0;
	TEST_ASSERT_EQUAL_INT(0, base64_decode(dst, sizeof(dst), &olen,
					       (const uint8_t *)"Zm9vYmFy", 8));
	TEST_ASSERT_EQUAL_UINT(6, olen);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((const uint8_t[]){'f', 'o', 'o', 'b', 'a', 'r'}), dst, 6);

	olen = 0;
	TEST_ASSERT_EQUAL_INT(0, base64_decode(dst, sizeof(dst), &olen,
					       (const uint8_t *)"TWFu", 4));
	TEST_ASSERT_EQUAL_UINT(3, olen);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((const uint8_t[]){'M', 'a', 'n'}), dst, 3);
}

void test_base64_decode_special_chars(void)
{
	uint8_t dst[8];
	size_t olen = 0;

	/* '/' = 63, '+' = 62 */
	TEST_ASSERT_EQUAL_INT(0, base64_decode(dst, sizeof(dst), &olen,
					       (const uint8_t *)"////", 4));
	TEST_ASSERT_EQUAL_UINT(3, olen);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((const uint8_t[]){0xFF, 0xFF, 0xFF}), dst, 3);

	olen = 0;
	TEST_ASSERT_EQUAL_INT(0, base64_decode(dst, sizeof(dst), &olen,
					       (const uint8_t *)"++++", 4));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((const uint8_t[]){0xFB, 0xEF, 0xBE}), dst, 3);
}

void test_base64_decode_size_query(void)
{
	uint8_t dst[8];
	size_t olen = 0;

	TEST_ASSERT_EQUAL_INT(0, base64_decode(dst, sizeof(dst), &olen,
					       (const uint8_t *)"Zm9vYg==", 8));
	TEST_ASSERT_EQUAL_UINT(4, olen);

	olen = 0;
	/* NULL destination reports the required size via -ENOMEM */
	TEST_ASSERT_EQUAL_INT(-ENOMEM, base64_decode(NULL, 0, &olen, (const uint8_t *)"TWFu", 4));
	TEST_ASSERT_EQUAL_UINT(3, olen);
}

void test_base64_decode_buffer_too_small(void)
{
	uint8_t dst[2];
	size_t olen = 0;

	TEST_ASSERT_EQUAL_INT(-ENOMEM, base64_decode(dst, sizeof(dst), &olen,
						     (const uint8_t *)"Zm9vYmFy", 8));
	TEST_ASSERT_EQUAL_UINT(6, olen);
}

void test_base64_decode_invalid_input(void)
{
	uint8_t dst[8];
	size_t olen = 0;

	/* not in the base64 alphabet */
	TEST_ASSERT_EQUAL_INT(-EINVAL, base64_decode(dst, sizeof(dst), &olen,
						     (const uint8_t *)"Zm9*", 4));
	/* more than two padding characters */
	TEST_ASSERT_EQUAL_INT(-EINVAL, base64_decode(dst, sizeof(dst), &olen,
						     (const uint8_t *)"Z===", 4));
	/* data after padding */
	TEST_ASSERT_EQUAL_INT(-EINVAL, base64_decode(dst, sizeof(dst), &olen,
						     (const uint8_t *)"Zg==A", 5));
}

void test_base64_roundtrip(void)
{
	const uint8_t in[16] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
	};
	uint8_t enc[25];
	uint8_t out[16];
	size_t olen;

	TEST_ASSERT_EQUAL_INT(0, base64_encode(enc, sizeof(enc), &olen, in, 16));
	TEST_ASSERT_EQUAL_STRING("AAECAwQFBgcICQoLDA0ODw==", (char *)enc);

	olen = 0;
	TEST_ASSERT_EQUAL_INT(0, base64_decode(out, sizeof(out), &olen, enc, strlen((char *)enc)));
	TEST_ASSERT_EQUAL_UINT(16, olen);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(in, out, 16);
}
