/* MPSC packet buffer component tests (sys/mpsc_pbuf.h + lib/os/mpsc_pbuf.c). */
#include <string.h>
#include <errno.h>
#include <unity.h>
#include "zep_test_stubs.h"
#include <zep/sys/mpsc_pbuf.h>

#define BUF32_LEN 32

struct test_pkt {
	union {
		struct {
			MPSC_PBUF_HDR;
			uint32_t len: 6;
			uint32_t value: 24;
		} hdr;
		uint32_t raw;
	};
	uint32_t payload[7];
};

static uint32_t buf32[BUF32_LEN];
static struct mpsc_pbuf_buffer pbuf;
static int drop_count;

static uint32_t get_wlen(const union mpsc_pbuf_generic *packet)
{
	const struct test_pkt *p = (const struct test_pkt *)packet;

	return p->hdr.len;
}

static void notify_drop(const struct mpsc_pbuf_buffer *buffer,
			const union mpsc_pbuf_generic *packet)
{
	ARG_UNUSED(buffer);
	ARG_UNUSED(packet);
	drop_count++;
}

static void pbuf_init(uint32_t flags)
{
	struct mpsc_pbuf_buffer_config cfg = {
		.buf = buf32,
		.size = BUF32_LEN,
		.get_wlen = get_wlen,
		.notify_drop = notify_drop,
		.flags = flags,
	};

	memset(buf32, 0, sizeof(buf32));
	drop_count = 0;
	zep_test_mpsc_lock_calls = 0;
	zep_test_mpsc_unlock_calls = 0;
	mpsc_pbuf_init(&pbuf, &cfg);
}

static void put_packet(uint32_t len, uint32_t value)
{
	struct test_pkt pkt = {
		.hdr = { .len = len, .value = value },
	};

	pkt.hdr.valid = 1;
	mpsc_pbuf_put_data(&pbuf, (const uint32_t *)&pkt, len);
}

void setUp(void)
{
	pbuf_init(0);
}

void tearDown(void) {}

void test_mpsc_pbuf_init(void)
{
	TEST_ASSERT_FALSE(mpsc_pbuf_is_pending(&pbuf));
	TEST_ASSERT_EQUAL_INT(0, drop_count);
	/* power of two size flag is set internally */
	uint32_t size, now;

	mpsc_pbuf_get_utilization(&pbuf, &size, &now);
	TEST_ASSERT_EQUAL_UINT32((BUF32_LEN - 1) * sizeof(int), size);
	TEST_ASSERT_EQUAL_UINT32(0, now);
}

void test_mpsc_pbuf_alloc_commit_claim_free(void)
{
	struct test_pkt *pkt = (struct test_pkt *)mpsc_pbuf_alloc(&pbuf, 2);

	TEST_ASSERT_NOT_NULL(pkt);
	pkt->hdr.len = 2;
	pkt->hdr.value = 0x123;
	pkt->payload[0] = 0xAA;
	TEST_ASSERT_FALSE(mpsc_pbuf_is_pending(&pbuf));

	mpsc_pbuf_commit(&pbuf, (union mpsc_pbuf_generic *)pkt);
	TEST_ASSERT_TRUE(mpsc_pbuf_is_pending(&pbuf));

	const union mpsc_pbuf_generic *claimed = mpsc_pbuf_claim(&pbuf);

	TEST_ASSERT_NOT_NULL(claimed);
	const struct test_pkt *cp = (const struct test_pkt *)claimed;

	TEST_ASSERT_EQUAL_UINT32(2, cp->hdr.len);
	TEST_ASSERT_EQUAL_UINT32(0x123, cp->hdr.value);
	TEST_ASSERT_EQUAL_UINT32(0xAA, cp->payload[0]);

	mpsc_pbuf_free(&pbuf, claimed);
	TEST_ASSERT_FALSE(mpsc_pbuf_is_pending(&pbuf));
}

void test_mpsc_pbuf_alloc_too_big(void)
{
	TEST_ASSERT_NULL(mpsc_pbuf_alloc(&pbuf, BUF32_LEN + 1));
}

void test_mpsc_pbuf_alloc_fails_when_full_no_overwrite(void)
{
	/* fill the buffer completely (one word is reserved) */
	while (true) {
		struct test_pkt *pkt = (struct test_pkt *)mpsc_pbuf_alloc(&pbuf, 1);

		if (pkt == NULL) {
			break;
		}
		pkt->hdr.len = 1;
		mpsc_pbuf_commit(&pbuf, (union mpsc_pbuf_generic *)pkt);
	}
	TEST_ASSERT_NULL(mpsc_pbuf_alloc(&pbuf, 2));
	/* drain one packet and a single word becomes available again */
	const union mpsc_pbuf_generic *pkt = mpsc_pbuf_claim(&pbuf);

	TEST_ASSERT_NOT_NULL(pkt);
	mpsc_pbuf_free(&pbuf, pkt);
	TEST_ASSERT_NOT_NULL(mpsc_pbuf_alloc(&pbuf, 1));
}

void test_mpsc_pbuf_put_word(void)
{
	/* single word packet; len field (bits 2..7) must read back as 1 via
	 * get_wlen so claim/free advance by exactly one word */
	struct test_pkt pkt = {
		.hdr = { .len = 1, .value = 0x1ABCDE },
	};

	pkt.hdr.valid = 1;
	mpsc_pbuf_put_word(&pbuf, *(union mpsc_pbuf_generic *)&pkt);
	TEST_ASSERT_TRUE(mpsc_pbuf_is_pending(&pbuf));

	const union mpsc_pbuf_generic *got = mpsc_pbuf_claim(&pbuf);

	TEST_ASSERT_NOT_NULL(got);
	const struct test_pkt *cp = (const struct test_pkt *)got;

	TEST_ASSERT_TRUE(cp->hdr.valid);
	TEST_ASSERT_EQUAL_UINT32(0x1ABCDE, cp->hdr.value);
	mpsc_pbuf_free(&pbuf, got);
	TEST_ASSERT_FALSE(mpsc_pbuf_is_pending(&pbuf));
}

void test_mpsc_pbuf_put_word_ext(void)
{
	struct test_pkt pkt = {
		.hdr = { .len = 2, .value = 7 },
	};
	static uint32_t ext_data = 0xDEADBEEF;

	pkt.hdr.valid = 1;
	mpsc_pbuf_put_word_ext(&pbuf, *(union mpsc_pbuf_generic *)&pkt, &ext_data);

	const union mpsc_pbuf_generic *got = mpsc_pbuf_claim(&pbuf);

	TEST_ASSERT_NOT_NULL(got);
	const struct test_pkt *cp = (const struct test_pkt *)got;

	TEST_ASSERT_EQUAL_UINT32(2, cp->hdr.len);

	/* the extension word(s) hold the user pointer */
	void *ext_ptr;

	memcpy(&ext_ptr, &cp->payload[0], sizeof(ext_ptr));
	TEST_ASSERT_EQUAL_PTR(&ext_data, ext_ptr);
	TEST_ASSERT_EQUAL_UINT32(0xDEADBEEF, *(uint32_t *)ext_ptr);
	mpsc_pbuf_free(&pbuf, got);
}

void test_mpsc_pbuf_put_data_multiple_fifo(void)
{
	for (uint32_t i = 0; i < 4; i++) {
		put_packet(2, i);
	}
	for (uint32_t i = 0; i < 4; i++) {
		const union mpsc_pbuf_generic *got = mpsc_pbuf_claim(&pbuf);

		TEST_ASSERT_NOT_NULL(got);
		const struct test_pkt *cp = (const struct test_pkt *)got;

		TEST_ASSERT_EQUAL_UINT32(i, cp->hdr.value);
		mpsc_pbuf_free(&pbuf, got);
	}
	TEST_ASSERT_FALSE(mpsc_pbuf_is_pending(&pbuf));
}

void test_mpsc_pbuf_overwrite_drops_oldest(void)
{
	pbuf_init(MPSC_PBUF_MODE_OVERWRITE);

	/* fill buffer completely with 1-word packets: the 32nd write
	 * consumes the reserved word and marks the buffer FULL */
	for (uint32_t i = 0; i < BUF32_LEN; i++) {
		put_packet(1, i);
	}
	TEST_ASSERT_EQUAL_INT(0, drop_count);

	/* one more packet must drop the oldest */
	put_packet(1, 0xFF);
	TEST_ASSERT_GREATER_THAN_INT(0, drop_count);

	/* the newest packet must still be retrievable */
	const union mpsc_pbuf_generic *got = NULL;
	const struct test_pkt *cp;

	while (true) {
		const union mpsc_pbuf_generic *p = mpsc_pbuf_claim(&pbuf);

		if (p == NULL) {
			break;
		}
		cp = (const struct test_pkt *)p;
		if (cp->hdr.value == 0xFF) {
			got = p;
		} else {
			mpsc_pbuf_free(&pbuf, p);
		}
	}
	TEST_ASSERT_NOT_NULL(got);
	TEST_ASSERT_EQUAL_UINT32(0xFF, ((const struct test_pkt *)got)->hdr.value);
	mpsc_pbuf_free(&pbuf, got);
}

void test_mpsc_pbuf_utilization(void)
{
	uint32_t size, now;

	put_packet(4, 1);
	mpsc_pbuf_get_utilization(&pbuf, &size, &now);
	TEST_ASSERT_EQUAL_UINT32((BUF32_LEN - 1) * sizeof(int), size);
	TEST_ASSERT_EQUAL_UINT32(4 * sizeof(int), now);
}

void test_mpsc_pbuf_max_utilization(void)
{
	uint32_t max = 0;
	int rc;

	/* not tracked by default */
	rc = mpsc_pbuf_get_max_utilization(&pbuf, &max);
	TEST_ASSERT_EQUAL_INT(-ENOTSUP, rc);

	pbuf_init(MPSC_PBUF_MAX_UTILIZATION);
	put_packet(2, 1);
	put_packet(2, 2);
	rc = mpsc_pbuf_get_max_utilization(&pbuf, &max);
	TEST_ASSERT_EQUAL_INT(0, rc);
	TEST_ASSERT_EQUAL_UINT32(4 * sizeof(int), max);
}

void test_mpsc_pbuf_lock_hooks_called(void)
{
	zep_test_mpsc_lock_calls = 0;
	put_packet(1, 1);
	TEST_ASSERT_GREATER_THAN_INT(0, zep_test_mpsc_lock_calls);
	TEST_ASSERT_GREATER_THAN_INT(0, zep_test_mpsc_unlock_calls);
}

void test_mpsc_pbuf_alloc_and_commit_wraps(void)
{
	/* write a few, consume a few, then keep writing to force wraparound */
	for (uint32_t round = 0; round < 4; round++) {
		for (uint32_t i = 0; i < 6; i++) {
			put_packet(2, round * 6 + i);
		}
		for (uint32_t i = 0; i < 6; i++) {
			const union mpsc_pbuf_generic *got = mpsc_pbuf_claim(&pbuf);

			TEST_ASSERT_NOT_NULL(got);
			const struct test_pkt *cp = (const struct test_pkt *)got;

			TEST_ASSERT_EQUAL_UINT32(round * 6 + i, cp->hdr.value);
			mpsc_pbuf_free(&pbuf, got);
		}
	}
	TEST_ASSERT_FALSE(mpsc_pbuf_is_pending(&pbuf));
}
