/* SPSC packet buffer component tests (lib/os/spsc_pbuf.c). */
#include <string.h>
#include <errno.h>
#include <unity.h>
#include <zep/sys/spsc_pbuf.h>

/* 32-byte buffer: 12 B control block (len/flags/rd_idx) + 4 B wr_idx + data */
#define PB_BUF_LEN 64

static uint32_t pb_mem[PB_BUF_LEN / sizeof(uint32_t)];
static struct spsc_pbuf *pb;

void setUp(void)
{
	memset(pb_mem, 0, sizeof(pb_mem));
	pb = spsc_pbuf_init(pb_mem, sizeof(pb_mem), 0);
	TEST_ASSERT_NOT_NULL(pb);
}

void tearDown(void) {}

void test_spsc_pbuf_init_and_capacity(void)
{
	/* re-init on the same region works */
	struct spsc_pbuf *again = spsc_pbuf_init(pb_mem, sizeof(pb_mem), 0);

	TEST_ASSERT_EQUAL_PTR(pb_mem, again);
	TEST_ASSERT_EQUAL_UINT32(PB_BUF_LEN - sizeof(struct spsc_pbuf),
				 spsc_pbuf_capacity(pb) + sizeof(uint32_t));
	/* empty: read/claim return nothing */
	char *buf;

	TEST_ASSERT_EQUAL_UINT16(0, spsc_pbuf_claim(pb, &buf));
	TEST_ASSERT_EQUAL_INT(0, spsc_pbuf_read(pb, buf, 8));
}

void test_spsc_pbuf_init_bad_alignment(void)
{
	uint8_t misaligned[PB_BUF_LEN + 1];
	struct spsc_pbuf *p = spsc_pbuf_init(&misaligned[1], sizeof(misaligned) - 1, 0);

	TEST_ASSERT_NULL(p);
}

void test_spsc_pbuf_write_read_roundtrip(void)
{
	char out[32];

	TEST_ASSERT_EQUAL_INT(5, spsc_pbuf_write(pb, "hello", 5));
	memset(out, 0, sizeof(out));
	TEST_ASSERT_EQUAL_INT(5, spsc_pbuf_read(pb, out, sizeof(out)));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((uint8_t *)"hello", (uint8_t *)out, 5);

	/* buffer drained */
	TEST_ASSERT_EQUAL_INT(0, spsc_pbuf_read(pb, out, sizeof(out)));
}

void test_spsc_pbuf_write_fifo_order(void)
{
	char out[8];

	TEST_ASSERT_EQUAL_INT(1, spsc_pbuf_write(pb, "a", 1));
	TEST_ASSERT_EQUAL_INT(2, spsc_pbuf_write(pb, "bc", 2));
	TEST_ASSERT_EQUAL_INT(3, spsc_pbuf_write(pb, "def", 3));

	TEST_ASSERT_EQUAL_INT(1, spsc_pbuf_read(pb, out, sizeof(out)));
	TEST_ASSERT_EQUAL_UINT8('a', out[0]);
	TEST_ASSERT_EQUAL_INT(2, spsc_pbuf_read(pb, out, sizeof(out)));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((uint8_t *)"bc", (uint8_t *)out, 2);
	TEST_ASSERT_EQUAL_INT(3, spsc_pbuf_read(pb, out, sizeof(out)));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((uint8_t *)"def", (uint8_t *)out, 3);
}

void test_spsc_pbuf_write_invalid_len(void)
{
	char out[4];

	TEST_ASSERT_EQUAL_INT(-EINVAL, spsc_pbuf_write(pb, "x", 0));
	TEST_ASSERT_EQUAL_INT(-EINVAL, spsc_pbuf_write(pb, out, SPSC_PBUF_MAX_LEN));
}

void test_spsc_pbuf_write_full_returns_enomem(void)
{
	char big[64];

	/* capacity is PB_BUF_LEN - 16 - 4 = 44 bytes; each packet also
	 * consumes a 2-byte header (rounded to word). 2-byte payload per
	 * packet => 4 bytes each => fill fully. */
	int total = 0;

	while (spsc_pbuf_write(pb, "ab", 2) == 2) {
		total += 4;
	}
	/* one word must remain unused (full/empty distinction) */
	TEST_ASSERT_TRUE(total < (int)spsc_pbuf_capacity(pb));
	/* next write does not fit entirely -> -ENOMEM (partial alloc refused) */
	TEST_ASSERT_EQUAL_INT(-ENOMEM, spsc_pbuf_write(pb, "cd", 2));
}

void test_spsc_pbuf_read_null_buf_returns_len(void)
{
	TEST_ASSERT_EQUAL_INT(4, spsc_pbuf_write(pb, "wxyz", 4));
	TEST_ASSERT_EQUAL_INT(4, spsc_pbuf_read(pb, NULL, 0));
	/* packet still claimed with NULL buf is not freed: read again */
	char out[8];

	TEST_ASSERT_EQUAL_INT(4, spsc_pbuf_read(pb, out, sizeof(out)));
	TEST_ASSERT_EQUAL_UINT8_ARRAY((uint8_t *)"wxyz", (uint8_t *)out, 4);
}

void test_spsc_pbuf_read_too_small(void)
{
	char out[2];

	TEST_ASSERT_EQUAL_INT(4, spsc_pbuf_write(pb, "abcd", 4));
	TEST_ASSERT_EQUAL_INT(-ENOMEM, spsc_pbuf_read(pb, out, sizeof(out)));
}

void test_spsc_pbuf_alloc_commit_claim_free(void)
{
	char *slot = NULL;
	int len = spsc_pbuf_alloc(pb, 6, &slot);

	TEST_ASSERT_EQUAL_INT(6, len);
	TEST_ASSERT_NOT_NULL(slot);
	memset(slot, 0x5A, 6);

	/* not committed yet: nothing to claim */
	char *pkt = NULL;

	TEST_ASSERT_EQUAL_UINT16(0, spsc_pbuf_claim(pb, &pkt));

	spsc_pbuf_commit(pb, 6);
	TEST_ASSERT_EQUAL_UINT16(6, spsc_pbuf_claim(pb, &pkt));
	TEST_ASSERT_NOT_NULL(pkt);
	for (int i = 0; i < 6; i++) {
		TEST_ASSERT_EQUAL_UINT8(0x5A, pkt[i]);
	}
	spsc_pbuf_free(pb, 6);

	char out[8];

	TEST_ASSERT_EQUAL_INT(0, spsc_pbuf_read(pb, out, sizeof(out)));
}

void test_spsc_pbuf_alloc_partial(void)
{
	char *slot = NULL;

	/* fill most of the buffer */
	while (spsc_pbuf_write(pb, "12345678", 8) == 8) {
	}
	/* only a few bytes remain: alloc clamps to what fits */
	int len = spsc_pbuf_alloc(pb, 16, &slot);

	TEST_ASSERT_TRUE(len >= 0 && len < 16);
	if (len > 0) {
		spsc_pbuf_commit(pb, len);
	}
}

void test_spsc_pbuf_alloc_invalid(void)
{
	char *slot = NULL;

	TEST_ASSERT_EQUAL_INT(-EINVAL, spsc_pbuf_alloc(pb, 0, &slot));
	TEST_ASSERT_EQUAL_INT(-EINVAL, spsc_pbuf_alloc(pb, SPSC_PBUF_MAX_LEN + 1, &slot));
}

void test_spsc_pbuf_wraparound_with_padding(void)
{
	char out[24];
	uint8_t region[128];

	memset(region, 0, sizeof(region));
	struct spsc_pbuf *p = spsc_pbuf_init(region, sizeof(region), 0);

	TEST_ASSERT_NOT_NULL(p);

	/* write alternating sizes to force index past the end and wrap */
	for (unsigned int round = 0; round < 8; round++) {
		char payload[10];

		for (unsigned int i = 0; i < sizeof(payload); i++) {
			payload[i] = (char)(round * 16 + i);
		}
		TEST_ASSERT_EQUAL_INT((int)sizeof(payload),
				      spsc_pbuf_write(p, payload, sizeof(payload)));

		memset(out, 0, sizeof(out));
		TEST_ASSERT_EQUAL_INT((int)sizeof(payload),
				      spsc_pbuf_read(p, out, sizeof(out)));
		TEST_ASSERT_EQUAL_UINT8_ARRAY((uint8_t *)payload, (uint8_t *)out,
					      sizeof(payload));
	}
}

void test_spsc_pbuf_utilization_not_enabled(void)
{
	(void)spsc_pbuf_write(pb, "abc", 3);
	char out[8];

	(void)spsc_pbuf_read(pb, out, sizeof(out));
	TEST_ASSERT_EQUAL_INT(-ENOTSUP, spsc_pbuf_get_utilization(pb));
}

void test_spsc_pbuf_zero_copy_claim_alignment(void)
{
	char *slot = NULL;
	char *pkt = NULL;

	/* allocated buffers are 32-bit word aligned */
	for (int i = 0; i < 4; i++) {
		TEST_ASSERT_EQUAL_INT(3, spsc_pbuf_alloc(pb, 3, &slot));
		spsc_pbuf_commit(pb, 3);
	}
	for (int i = 0; i < 4; i++) {
		TEST_ASSERT_EQUAL_UINT16(3, spsc_pbuf_claim(pb, &pkt));
		TEST_ASSERT_EQUAL_UINT(0, (uintptr_t)pkt % sizeof(uint32_t));
		spsc_pbuf_free(pb, 3);
	}
}
