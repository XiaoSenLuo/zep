/* ring buffer component tests (sys/ring_buffer.h + lib/utils/ring_buffer.c). */
#include <string.h>
#include <errno.h>
#include <unity.h>
#include <zep/sys/ring_buffer.h>

void setUp(void) {}
void tearDown(void) {}

RING_BUF_DECLARE(rb_static, 16);

void test_ring_buf_declare_macro(void)
{
	TEST_ASSERT_EQUAL_UINT(16, ring_buf_capacity_get(&rb_static));
	TEST_ASSERT_TRUE(ring_buf_is_empty(&rb_static));
	TEST_ASSERT_EQUAL_UINT(16, ring_buf_space_get(&rb_static));
}

void test_ring_buf_init(void)
{
	uint8_t mem[8];
	struct ring_buf rb;

	ring_buf_init(&rb, sizeof(mem), mem);
	TEST_ASSERT_TRUE(ring_buf_is_empty(&rb));
	TEST_ASSERT_EQUAL_UINT(8, ring_buf_capacity_get(&rb));
	TEST_ASSERT_EQUAL_UINT(0, ring_buf_size_get(&rb));
	TEST_ASSERT_EQUAL_UINT(8, ring_buf_space_get(&rb));

	ring_buf_reset(&rb);
	TEST_ASSERT_TRUE(ring_buf_is_empty(&rb));
}

void test_ring_buf_put_get(void)
{
	uint8_t mem[8];
	struct ring_buf rb;
	uint8_t out[8];

	ring_buf_init(&rb, sizeof(mem), mem);

	TEST_ASSERT_EQUAL_UINT(4, ring_buf_put(&rb, (const uint8_t *)"test", 4));
	TEST_ASSERT_EQUAL_UINT(4, ring_buf_size_get(&rb));
	TEST_ASSERT_EQUAL_UINT(4, ring_buf_space_get(&rb));
	TEST_ASSERT_FALSE(ring_buf_is_empty(&rb));

	memset(out, 0, sizeof(out));
	TEST_ASSERT_EQUAL_UINT(4, ring_buf_get(&rb, out, 4));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((const uint8_t *)"test", out, 4);
	TEST_ASSERT_TRUE(ring_buf_is_empty(&rb));

	/* get from empty */
	TEST_ASSERT_EQUAL_UINT(0, ring_buf_get(&rb, out, sizeof(out)));
}

void test_ring_buf_partial_put_get(void)
{
	uint8_t mem[4];
	struct ring_buf rb;
	uint8_t out[4];

	ring_buf_init(&rb, sizeof(mem), mem);

	TEST_ASSERT_EQUAL_UINT(4, ring_buf_put(&rb, (const uint8_t *)"abcd", 8));
	TEST_ASSERT_EQUAL_UINT(0, ring_buf_space_get(&rb));
	TEST_ASSERT_EQUAL_UINT(2, ring_buf_get(&rb, out, 2));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((const uint8_t *)"ab", out, 2);
	/* wrap around */
	TEST_ASSERT_EQUAL_UINT(2, ring_buf_put(&rb, (const uint8_t *)"ef", 2));
	TEST_ASSERT_EQUAL_UINT(4, ring_buf_size_get(&rb));

	memset(out, 0, sizeof(out));
	TEST_ASSERT_EQUAL_UINT(4, ring_buf_get(&rb, out, 4));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((const uint8_t *)"cdef", out, 4);
}

void test_ring_buf_claim_finish(void)
{
	uint8_t mem[8];
	struct ring_buf rb;
	uint8_t *data;
	uint32_t claim;

	ring_buf_init(&rb, sizeof(mem), mem);

	claim = ring_buf_put_claim(&rb, &data, 4);
	TEST_ASSERT_EQUAL_UINT(4, claim);
	memcpy(data, "wxyz", 4);
	TEST_ASSERT_EQUAL_INT(0, ring_buf_put_finish(&rb, 3));
	TEST_ASSERT_EQUAL_UINT(3, ring_buf_size_get(&rb));

	/* finish less than claimed returns the surplus */
	claim = ring_buf_put_claim(&rb, &data, 4);
	TEST_ASSERT_EQUAL_UINT(4, claim);
	TEST_ASSERT_EQUAL_INT(0, ring_buf_put_finish(&rb, 0));
	TEST_ASSERT_EQUAL_UINT(3, ring_buf_size_get(&rb));

	/* finish more than claimed is an error */
	claim = ring_buf_put_claim(&rb, &data, 2);
	TEST_ASSERT_EQUAL_UINT(2, claim);
	TEST_ASSERT_EQUAL_INT(-EINVAL, ring_buf_put_finish(&rb, 3));
}

void test_ring_buf_get_claim_peek(void)
{
	uint8_t mem[8];
	struct ring_buf rb;
	uint8_t *data;
	uint32_t claim;

	ring_buf_init(&rb, sizeof(mem), mem);
	ring_buf_put(&rb, (const uint8_t *)"abcdef", 6);

	claim = ring_buf_get_claim(&rb, &data, 4);
	TEST_ASSERT_EQUAL_UINT(4, claim);
	TEST_ASSERT_EQUAL_UINT8_ARRAY((const uint8_t *)"abcd", data, 4);
	TEST_ASSERT_EQUAL_INT(0, ring_buf_get_finish(&rb, 2));

	/* peek does not consume */
	uint8_t out[8];

	memset(out, 0, sizeof(out));
	TEST_ASSERT_EQUAL_UINT(4, ring_buf_peek(&rb, out, 8));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((const uint8_t *)"cdef", out, 4);
	TEST_ASSERT_EQUAL_UINT(4, ring_buf_size_get(&rb));

	memset(out, 0, sizeof(out));
	TEST_ASSERT_EQUAL_UINT(4, ring_buf_peek(&rb, out, 8));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((const uint8_t *)"cdef", out, 4);
}

void test_ring_buf_get_null_data_discards(void)
{
	uint8_t mem[8];
	struct ring_buf rb;

	ring_buf_init(&rb, sizeof(mem), mem);
	ring_buf_put(&rb, (const uint8_t *)"abcdef", 6);

	TEST_ASSERT_EQUAL_UINT(6, ring_buf_get(&rb, NULL, 8));
	TEST_ASSERT_TRUE(ring_buf_is_empty(&rb));
}

void test_ring_buf_item_put_get(void)
{
	uint32_t mem[8];
	struct ring_buf rb;
	uint32_t data[2] = {0x11111111, 0x22222222};
	uint32_t out[2];
	uint16_t type;
	uint8_t value;
	uint8_t size32 = 2;

	ring_buf_item_init(&rb, ARRAY_SIZE(mem), mem);

	TEST_ASSERT_EQUAL_INT(0, ring_buf_item_put(&rb, 0x1234, 0x5A, data, size32));

	type = 0;
	value = 0;
	size32 = ARRAY_SIZE(out);
	TEST_ASSERT_EQUAL_INT(0, ring_buf_item_get(&rb, &type, &value, out, &size32));
	TEST_ASSERT_EQUAL_UINT16(0x1234, type);
	TEST_ASSERT_EQUAL_UINT8(0x5A, value);
	TEST_ASSERT_EQUAL_UINT8(2, size32);
	TEST_ASSERT_EQUAL_UINT32(0x11111111, out[0]);
	TEST_ASSERT_EQUAL_UINT32(0x22222222, out[1]);
}

void test_ring_buf_item_get_empty(void)
{
	uint32_t mem[4];
	struct ring_buf rb;
	uint16_t type;
	uint8_t value;
	uint8_t size32 = 0;

	ring_buf_item_init(&rb, ARRAY_SIZE(mem), mem);
	TEST_ASSERT_EQUAL_INT(-EAGAIN, ring_buf_item_get(&rb, &type, &value, NULL, &size32));
}

void test_ring_buf_item_put_full(void)
{
	uint32_t mem[2];
	struct ring_buf rb;
	uint32_t data[2] = {1, 2};

	ring_buf_item_init(&rb, ARRAY_SIZE(mem), mem);
	TEST_ASSERT_EQUAL_INT(-EMSGSIZE, ring_buf_item_put(&rb, 1, 1, data, 2));
}

void test_ring_buf_item_space(void)
{
	uint32_t mem[8];
	struct ring_buf rb;

	ring_buf_item_init(&rb, ARRAY_SIZE(mem), mem);
	TEST_ASSERT_EQUAL_UINT(8, ring_buf_item_space_get(&rb));
	ring_buf_item_put(&rb, 1, 1, NULL, 0);
	TEST_ASSERT_EQUAL_UINT(7, ring_buf_item_space_get(&rb));
}

void test_ring_buf_item_sizeof_macro(void)
{
	TEST_ASSERT_EQUAL_UINT(1, RING_BUF_ITEM_SIZEOF(uint32_t));
	TEST_ASSERT_EQUAL_UINT(1, RING_BUF_ITEM_SIZEOF(uint8_t));
	TEST_ASSERT_EQUAL_UINT(2, RING_BUF_ITEM_SIZEOF(uint64_t));
}
