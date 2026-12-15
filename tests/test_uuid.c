/* UUID component tests (sys/uuid.h + lib/uuid/uuid.c + rand stub). */
#include <string.h>
#include <errno.h>
#include <unity.h>
#include "zep_test_stubs.h"
#include <zep/sys/uuid.h>

void setUp(void)
{
	zep_test_rand_reset();
}

void tearDown(void) {}

void test_uuid_generate_v4_version_and_variant(void)
{
	static const uint8_t entropy[16] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
	};
	struct uuid u;

	zep_test_rand_feed(entropy, sizeof(entropy));
	TEST_ASSERT_EQUAL_INT(0, uuid_generate_v4(&u));

	/* untouched bytes come straight from the entropy source */
	TEST_ASSERT_EQUAL_UINT8(0x00, u.val[0]);
	TEST_ASSERT_EQUAL_UINT8(0x05, u.val[5]);
	TEST_ASSERT_EQUAL_UINT8(0x07, u.val[7]);
	TEST_ASSERT_EQUAL_UINT8(0x0F, u.val[15]);

	/* version nibble = 4, variant bits = 10 */
	TEST_ASSERT_EQUAL_UINT8(0x46, u.val[6]);
	TEST_ASSERT_EQUAL_UINT8(0x88, u.val[8]);
}

void test_uuid_generate_v4_random_source_used(void)
{
	static const uint8_t entropy[16] = {
		0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22,
		0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00,
	};
	struct uuid u;

	zep_test_rand_feed(entropy, sizeof(entropy));
	TEST_ASSERT_EQUAL_INT(0, uuid_generate_v4(&u));
	TEST_ASSERT_EQUAL_UINT8(0xAA, u.val[0]);
	TEST_ASSERT_EQUAL_UINT8(0xEE, u.val[4]);
	/* (0x11 & 0x0F) | 0x40, (0x33 & 0x3F) | 0x80 */
	TEST_ASSERT_EQUAL_UINT8(0x41, u.val[6]);
	TEST_ASSERT_EQUAL_UINT8(0xB3, u.val[8]);
}

void test_uuid_generate_v4_null(void)
{
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_generate_v4(NULL));
}

void test_uuid_copy(void)
{
	struct uuid a = {.val = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}};
	struct uuid b;

	TEST_ASSERT_EQUAL_INT(0, uuid_copy(&a, &b));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(a.val, b.val, UUID_SIZE);
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_copy(&a, NULL));
}

void test_uuid_buffer_roundtrip(void)
{
	const uint8_t raw[UUID_SIZE] = {
		0x2B, 0x71, 0x8C, 0x27, 0x9D, 0x93, 0x46, 0x1F,
		0xA2, 0x5D, 0x0B, 0x47, 0xCC, 0x18, 0x60, 0xE2,
	};
	struct uuid u;
	uint8_t out[UUID_SIZE];

	TEST_ASSERT_EQUAL_INT(0, uuid_from_buffer(raw, &u));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(raw, u.val, UUID_SIZE);
	TEST_ASSERT_EQUAL_INT(0, uuid_to_buffer(&u, out));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(raw, out, UUID_SIZE);

	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_from_buffer(NULL, &u));
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_from_buffer(raw, NULL));
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_to_buffer(&u, NULL));
}

void test_uuid_to_string(void)
{
	struct uuid u = {.val = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}};
	char str[UUID_STR_LEN];

	TEST_ASSERT_EQUAL_INT(0, uuid_to_string(&u, str));
	TEST_ASSERT_EQUAL_STRING("00010203-0405-0607-0809-0a0b0c0d0e0f", str);
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_to_string(&u, NULL));
}

void test_uuid_from_string_valid(void)
{
	const char *str = "00010203-0405-0607-0809-0a0b0c0d0e0f";
	struct uuid u;

	TEST_ASSERT_EQUAL_INT(0, uuid_from_string(str, &u));
	TEST_ASSERT_EQUAL_UINT8(0x00, u.val[0]);
	TEST_ASSERT_EQUAL_UINT8(0x07, u.val[7]);
	TEST_ASSERT_EQUAL_UINT8(0x0F, u.val[15]);
}

void test_uuid_from_string_uppercase(void)
{
	struct uuid u;

	TEST_ASSERT_EQUAL_INT(0, uuid_from_string("00010203-0405-0607-0809-0A0B0C0D0E0F", &u));
	TEST_ASSERT_EQUAL_UINT8(0x0F, u.val[15]);
}

void test_uuid_from_string_invalid(void)
{
	struct uuid u;

	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_from_string(NULL, &u));
	/* wrong length */
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_from_string("00010203-0405-0607-0809-0a0b0c0d0e0", &u));
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_from_string("00010203-0405-0607-0809-0a0b0c0d0e0ff", &u));
	/* hyphen in wrong place */
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_from_string("0001020-3-0405-0607-0809-0a0b0c0d0e0f", &u));
	/* non-hex digit */
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_from_string("00010203-0405-0607-0809-0a0b0c0d0e0g", &u));
}

void test_uuid_string_roundtrip(void)
{
	const char *in = "123e4567-e89b-12d3-a456-426614174000";
	struct uuid u;
	char out[UUID_STR_LEN];

	TEST_ASSERT_EQUAL_INT(0, uuid_from_string(in, &u));
	TEST_ASSERT_EQUAL_INT(0, uuid_to_string(&u, out));
	TEST_ASSERT_EQUAL_STRING(in, out);
}

void test_uuid_to_base64(void)
{
	struct uuid u = {.val = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}};
	char out[UUID_BASE64_LEN];

	TEST_ASSERT_EQUAL_INT(0, uuid_to_base64(&u, out));
	TEST_ASSERT_EQUAL_STRING("AAECAwQFBgcICQoLDA0ODw==", out);
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_to_base64(&u, NULL));
}

void test_uuid_to_base64url(void)
{
	struct uuid u = {.val = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}};
	char out[UUID_BASE64URL_LEN];

	TEST_ASSERT_EQUAL_INT(0, uuid_to_base64url(&u, out));
	TEST_ASSERT_EQUAL_STRING("AAECAwQFBgcICQoLDA0ODw", out);
	TEST_ASSERT_EQUAL_INT(-EINVAL, uuid_to_base64url(&u, NULL));
}

void test_uuid_base64url_special_chars_mapped(void)
{
	struct uuid u = {.val = {0xFB, 0xEF, 0xBE, 0, 0, 0, 0x40, 0, 0x80, 0, 0, 0, 0, 0, 0, 0}};
	char b64[UUID_BASE64_LEN];
	char b64url[UUID_BASE64URL_LEN];

	TEST_ASSERT_EQUAL_INT(0, uuid_to_base64(&u, b64));
	TEST_ASSERT_EQUAL_STRING("++++AAAAQACAAAAAAAAAAA==", b64);

	TEST_ASSERT_EQUAL_INT(0, uuid_to_base64url(&u, b64url));
	/* '+' must be mapped to '-' */
	TEST_ASSERT_EQUAL_STRING("----AAAAQACAAAAAAAAAAA", b64url);
}
