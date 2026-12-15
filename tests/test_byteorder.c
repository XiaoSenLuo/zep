/* byteorder component tests. Host is little endian (see test_util). */
#include <string.h>
#include <unity.h>
#include <zep/sys/byteorder.h>

void setUp(void) {}
void tearDown(void) {}

void test_sys_put_be(void)
{
	uint8_t buf[8];

	memset(buf, 0, sizeof(buf));
	sys_put_be16(0x1234, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x12, 0x34}), buf, 2);

	memset(buf, 0, sizeof(buf));
	sys_put_be24(0x123456, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x12, 0x34, 0x56}), buf, 3);

	memset(buf, 0, sizeof(buf));
	sys_put_be32(0x12345678, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x12, 0x34, 0x56, 0x78}), buf, 4);

	memset(buf, 0, sizeof(buf));
	sys_put_be40(0x1122334455ULL, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x11, 0x22, 0x33, 0x44, 0x55}), buf, 5);

	memset(buf, 0, sizeof(buf));
	sys_put_be48(0x112233445566ULL, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x11, 0x22, 0x33, 0x44, 0x55, 0x66}), buf, 6);

	memset(buf, 0, sizeof(buf));
	sys_put_be64(0x1122334455667788ULL, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88}),
				      buf, 8);
}

void test_sys_put_le(void)
{
	uint8_t buf[8];

	memset(buf, 0, sizeof(buf));
	sys_put_le16(0x1234, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x34, 0x12}), buf, 2);

	memset(buf, 0, sizeof(buf));
	sys_put_le24(0x123456, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x56, 0x34, 0x12}), buf, 3);

	memset(buf, 0, sizeof(buf));
	sys_put_le32(0x12345678, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x78, 0x56, 0x34, 0x12}), buf, 4);

	memset(buf, 0, sizeof(buf));
	sys_put_le40(0x1122334455ULL, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x55, 0x44, 0x33, 0x22, 0x11}), buf, 5);

	memset(buf, 0, sizeof(buf));
	sys_put_le48(0x112233445566ULL, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x66, 0x55, 0x44, 0x33, 0x22, 0x11}), buf, 6);

	memset(buf, 0, sizeof(buf));
	sys_put_le64(0x1122334455667788ULL, buf);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11}),
				      buf, 8);
}

void test_sys_get_be(void)
{
	const uint8_t be16[] = {0x12, 0x34};
	const uint8_t be24[] = {0x12, 0x34, 0x56};
	const uint8_t be32[] = {0x12, 0x34, 0x56, 0x78};
	const uint8_t be40[] = {0x11, 0x22, 0x33, 0x44, 0x55};
	const uint8_t be48[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66};
	const uint8_t be64[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};

	TEST_ASSERT_EQUAL_UINT16(0x1234, sys_get_be16(be16));
	TEST_ASSERT_EQUAL_UINT32(0x123456, sys_get_be24(be24));
	TEST_ASSERT_EQUAL_UINT32(0x12345678, sys_get_be32(be32));
	TEST_ASSERT_EQUAL_UINT64(0x1122334455ULL, sys_get_be40(be40));
	TEST_ASSERT_EQUAL_UINT64(0x112233445566ULL, sys_get_be48(be48));
	TEST_ASSERT_EQUAL_UINT64(0x1122334455667788ULL, sys_get_be64(be64));
}

void test_sys_get_le(void)
{
	const uint8_t le16[] = {0x34, 0x12};
	const uint8_t le24[] = {0x56, 0x34, 0x12};
	const uint8_t le32[] = {0x78, 0x56, 0x34, 0x12};
	const uint8_t le40[] = {0x55, 0x44, 0x33, 0x22, 0x11};
	const uint8_t le48[] = {0x66, 0x55, 0x44, 0x33, 0x22, 0x11};
	const uint8_t le64[] = {0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11};

	TEST_ASSERT_EQUAL_UINT16(0x1234, sys_get_le16(le16));
	TEST_ASSERT_EQUAL_UINT32(0x123456, sys_get_le24(le24));
	TEST_ASSERT_EQUAL_UINT32(0x12345678, sys_get_le32(le32));
	TEST_ASSERT_EQUAL_UINT64(0x1122334455ULL, sys_get_le40(le40));
	TEST_ASSERT_EQUAL_UINT64(0x112233445566ULL, sys_get_le48(le48));
	TEST_ASSERT_EQUAL_UINT64(0x1122334455667788ULL, sys_get_le64(le64));
}

void test_put_get_roundtrip(void)
{
	uint8_t buf[8];

	sys_put_be16(0xAABB, buf);
	TEST_ASSERT_EQUAL_UINT16(0xAABB, sys_get_be16(buf));
	sys_put_le16(0xAABB, buf);
	TEST_ASSERT_EQUAL_UINT16(0xAABB, sys_get_le16(buf));
	sys_put_be64(0x0102030405060708ULL, buf);
	TEST_ASSERT_EQUAL_UINT64(0x0102030405060708ULL, sys_get_be64(buf));
	sys_put_le48(0x010203040506ULL, buf);
	TEST_ASSERT_EQUAL_UINT64(0x010203040506ULL, sys_get_le48(buf));
}

void test_cpu_to_le_and_be_conversions(void)
{
	/* host is little endian: le conversions are identity, be swap */
	TEST_ASSERT_EQUAL_UINT16(0x1234, sys_cpu_to_le16(0x1234));
	TEST_ASSERT_EQUAL_UINT16(0x1234, sys_le16_to_cpu(0x1234));
	TEST_ASSERT_EQUAL_UINT32(0x12345678, sys_cpu_to_le32(0x12345678));
	TEST_ASSERT_EQUAL_UINT32(0x12345678, sys_le32_to_cpu(0x12345678));
	TEST_ASSERT_EQUAL_UINT64(0x1122334455667788ULL, sys_cpu_to_le64(0x1122334455667788ULL));

	TEST_ASSERT_EQUAL_UINT16(0x3412, sys_cpu_to_be16(0x1234));
	TEST_ASSERT_EQUAL_UINT16(0x3412, sys_be16_to_cpu(0x1234));
	TEST_ASSERT_EQUAL_UINT32(0x78563412, sys_cpu_to_be32(0x12345678));
	TEST_ASSERT_EQUAL_UINT32(0x78563412, sys_be32_to_cpu(0x12345678));
	TEST_ASSERT_EQUAL_UINT64(0x8877665544332211ULL, sys_cpu_to_be64(0x1122334455667788ULL));

	TEST_ASSERT_EQUAL_UINT32(0x563412, sys_cpu_to_be24(0x123456));
	TEST_ASSERT_EQUAL_UINT32(0x563412, sys_be24_to_cpu(0x123456));
	TEST_ASSERT_EQUAL_UINT32(0x123456, sys_cpu_to_le24(0x123456));
}

void test_uint_to_array_macros(void)
{
	uint8_t a16[] = sys_uint16_to_array(0x1234);
	uint8_t a32[] = sys_uint32_to_array(0x12345678);
	uint8_t a64[] = sys_uint64_to_array(0x1122334455667788ULL);

	TEST_ASSERT_EQUAL_UINT(2, sizeof(a16));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x34, 0x12}), a16, 2);
	TEST_ASSERT_EQUAL_UINT(4, sizeof(a32));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x78, 0x56, 0x34, 0x12}), a32, 4);
	TEST_ASSERT_EQUAL_UINT(8, sizeof(a64));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11}),
				      a64, 8);
}

void test_sys_memcpy_swap(void)
{
	const uint8_t src[4] = {1, 2, 3, 4};
	uint8_t dst[4];

	sys_memcpy_swap(dst, src, sizeof(src));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){4, 3, 2, 1}), dst, 4);
}

void test_sys_mem_swap(void)
{
	uint8_t buf[5] = {1, 2, 3, 4, 5};

	sys_mem_swap(buf, sizeof(buf));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){5, 4, 3, 2, 1}), buf, 5);

	uint8_t even[4] = {1, 2, 3, 4};

	sys_mem_swap(even, sizeof(even));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){4, 3, 2, 1}), even, 4);
}

void test_buffer_endianness_conversions(void)
{
	uint8_t buf[4] = {0x78, 0x56, 0x34, 0x12}; /* little endian value */

	sys_le_to_cpu(buf, sizeof(buf));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x78, 0x56, 0x34, 0x12}), buf, 4);

	sys_cpu_to_le(buf, sizeof(buf));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x78, 0x56, 0x34, 0x12}), buf, 4);

	sys_be_to_cpu(buf, sizeof(buf));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x12, 0x34, 0x56, 0x78}), buf, 4);

	sys_cpu_to_be(buf, sizeof(buf));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x78, 0x56, 0x34, 0x12}), buf, 4);
}

void test_sys_put_le_be_unaligned(void)
{
	uint8_t buf[10];
	uint8_t *unaligned = &buf[1];

	memset(buf, 0xEE, sizeof(buf));
	sys_put_be24(0x0A0B0C, unaligned);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x0A, 0x0B, 0x0C}), unaligned, 3);
	TEST_ASSERT_EQUAL_UINT8(0xEE, buf[0]);
	TEST_ASSERT_EQUAL_UINT8(0xEE, buf[4]);

	TEST_ASSERT_EQUAL_UINT32(0x0A0B0C, sys_get_be24(unaligned));
}
