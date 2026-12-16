/*
 * Logging subsystem tests: LOG_* macros through the deferred pipeline
 * into the RAM backend, including level filtering, hexdump, timestamps
 * and runtime filter queries.
 */

#include "test_harness.h"
#include "qemu_semihost.h"
#include "qemu_backend.h"
#include <string.h>
#include <zep/kernel.h>
#include <zep/logging/log_ctrl.h>

LOG_MODULE_REGISTER(log_test, LOG_LEVEL_INF);

static log_timestamp_t test_timestamp(void)
{
	return 123456;
}

static log_timestamp_t test_timestamp2(void)
{
	return 654321;
}

int main(void)
{
	ztest_suite = "logging";
	ztest_asserts = 0;
	ztest_failures = 0;

	const struct log_backend *backend = ztest_backend_get();

	ZTEST_ASSERT(backend != NULL);

	/* log_init() resets the timestamp function, so configure it after. */
	log_init();
	log_set_timestamp_func(test_timestamp, 1000000);

	log_backend_enable(backend, NULL, LOG_LEVEL_INF);

	/* --- basic message ------------------------------------------- */
	log_out_reset();
	LOG_ERR("error case");
	LOG_WRN("warning case");
	LOG_DBG("this must be filtered out");
	LOG_INF("hello %s %d", "zep", 42);

	while (log_process()) {
	}

	const char *out = log_out_get();

	ZTEST_ASSERT_STRCONTAINS(out, "hello zep 42");
	ZTEST_ASSERT_STRCONTAINS(out, "error case");
	ZTEST_ASSERT_STRCONTAINS(out, "warning case");
	ZTEST_ASSERT_STRCONTAINS(out, "log_test");
	/* DBG compiled out by the module level (INF). */
	ZTEST_ASSERT(strstr(out, "must be filtered") == NULL);
	/* timestamp rendered (1 MHz freq -> 123456 us) */
	ZTEST_ASSERT_STRCONTAINS(out, "[00:00:00.123,456]");

	/* --- hexdump -------------------------------------------------- */
	log_out_reset();
	uint8_t data[] = {0xDE, 0xAD, 0xBE, 0xEF};

	LOG_HEXDUMP_INF(data, sizeof(data), "memory blob");
	while (log_process()) {
	}
	out = log_out_get();
	ZTEST_ASSERT_STRCONTAINS(out, "memory blob");
	ZTEST_ASSERT_STRCONTAINS(out, "de ad be ef");

	/* --- runtime filter: raise INF module to ERR ------------------ */
	int id = log_source_id_get("log_test");

	ZTEST_ASSERT(id >= 0);
	uint32_t new_filter = log_filter_set(backend, 0,
					     (uint32_t)id, LOG_LEVEL_ERR);

	ZTEST_ASSERT(new_filter == (uint32_t)LOG_LEVEL_ERR);

	log_out_reset();
	LOG_WRN("now filtered");
	LOG_ERR("still visible");
	while (log_process()) {
	}
	out = log_out_get();
	ZTEST_ASSERT(strstr(out, "now filtered") == NULL);
	ZTEST_ASSERT_STRCONTAINS(out, "still visible");

	/* restore for further suites */
	log_filter_set(backend, 0, (uint32_t)id, LOG_LEVEL_INF);

	/* --- timestamp function switch -------------------------------- */
	log_set_timestamp_func(test_timestamp2, 1000000);
	log_out_reset();
	LOG_INF("second timestamp");
	while (log_process()) {
	}
	ZTEST_ASSERT_STRCONTAINS(log_out_get(), "[00:00:00.654,321]");

	qemu_exit(ztest_report());
	return 0;
}
