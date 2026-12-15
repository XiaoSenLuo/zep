/* time unit conversion component tests (sys/time_units.h).
 * Defaults: ZEP_SYS_CLOCK_HW_CYCLES_PER_SEC = 1000000 (1 MHz),
 *           ZEP_SYS_CLOCK_TICKS_PER_SEC      = 1000 (1 kHz).
 */
#include <unity.h>
#include <zep/sys/time_units.h>

void setUp(void) {}
void tearDown(void) {}

void test_default_frequencies(void)
{
	TEST_ASSERT_EQUAL_UINT(1000000, sys_clock_hw_cycles_per_sec());
	TEST_ASSERT_EQUAL_UINT(1000000, ZEP_SYS_CLOCK_HW_CYCLES_PER_SEC);
	TEST_ASSERT_EQUAL_UINT(1000, ZEP_SYS_CLOCK_TICKS_PER_SEC);
}

void test_sec_to_cyc(void)
{
	TEST_ASSERT_EQUAL_UINT32(1000000, k_sec_to_cyc_floor32(1));
	TEST_ASSERT_EQUAL_UINT32(1000000, k_sec_to_cyc_ceil32(1));
	TEST_ASSERT_EQUAL_UINT32(1000000, k_sec_to_cyc_near32(1));
	TEST_ASSERT_EQUAL_UINT32(2000000, k_sec_to_cyc_ceil32(2));
	TEST_ASSERT_EQUAL_UINT64(1000000ULL * 42, k_sec_to_cyc_floor64(42));
	TEST_ASSERT_EQUAL_UINT32(1000000000u, k_sec_to_cyc_ceil32(1000));
}

void test_sec_to_ticks(void)
{
	TEST_ASSERT_EQUAL_UINT32(1000, k_sec_to_ticks_floor32(1));
	TEST_ASSERT_EQUAL_UINT32(2000, k_sec_to_ticks_ceil32(2));
	TEST_ASSERT_EQUAL_UINT64(1000ULL * 42, k_sec_to_ticks_near64(42));
}

void test_ms_to_cyc_exact(void)
{
	/* at 1 MHz, ms <-> cyc is exact: 1 ms = 1000 cycles */
	TEST_ASSERT_EQUAL_UINT32(1000, k_ms_to_cyc_floor32(1));
	TEST_ASSERT_EQUAL_UINT32(1000, k_ms_to_cyc_ceil32(1));
	TEST_ASSERT_EQUAL_UINT32(1500000, k_ms_to_cyc_floor32(1500));
	TEST_ASSERT_EQUAL_UINT64(12345000, k_ms_to_cyc_floor64(12345));
}

void test_ms_to_ticks_identity(void)
{
	/* default tick rate is 1 kHz: ms <-> ticks is the identity */
	TEST_ASSERT_EQUAL_UINT32(1000, k_ms_to_ticks_floor32(1000));
	TEST_ASSERT_EQUAL_UINT32(1500, k_ms_to_ticks_ceil32(1500));
	TEST_ASSERT_EQUAL_UINT64(1500, k_ms_to_ticks_ceil64(1500));
}

void test_us_to_ticks_rounding_modes(void)
{
	/* 1500 us = 1.5 ticks */
	TEST_ASSERT_EQUAL_UINT32(1, k_us_to_ticks_floor32(1500));
	TEST_ASSERT_EQUAL_UINT32(2, k_us_to_ticks_near32(1500));
	TEST_ASSERT_EQUAL_UINT32(2, k_us_to_ticks_ceil32(1500));
	/* 1400 us = 1.4 ticks: near 1, ceil 2 */
	TEST_ASSERT_EQUAL_UINT32(1, k_us_to_ticks_floor32(1400));
	TEST_ASSERT_EQUAL_UINT32(1, k_us_to_ticks_near32(1400));
	TEST_ASSERT_EQUAL_UINT32(2, k_us_to_ticks_ceil32(1400));
}

void test_us_to_cyc(void)
{
	/* 1 MHz: us <-> cyc is identity */
	TEST_ASSERT_EQUAL_UINT32(1234, k_us_to_cyc_floor32(1234));
	TEST_ASSERT_EQUAL_UINT32(1234, k_us_to_cyc_ceil32(1234));
	TEST_ASSERT_EQUAL_UINT64(1234567, k_us_to_cyc_floor64(1234567));
}

void test_cyc_to_sec_ms_us(void)
{
	TEST_ASSERT_EQUAL_UINT32(1, k_cyc_to_sec_floor32(1000000));
	TEST_ASSERT_EQUAL_UINT32(2, k_cyc_to_sec_ceil32(1999999));
	/* 1999 cycles = 1.999 ms: floor 1, near 2, ceil 2 */
	TEST_ASSERT_EQUAL_UINT32(1, k_cyc_to_ms_floor32(1999));
	TEST_ASSERT_EQUAL_UINT32(2, k_cyc_to_ms_near32(1999));
	TEST_ASSERT_EQUAL_UINT32(2, k_cyc_to_ms_ceil32(1999));
	/* 1234567 cycles = 1234.567 ms = 1234567 us */
	TEST_ASSERT_EQUAL_UINT32(1234, k_cyc_to_ms_floor32(1234567));
	TEST_ASSERT_EQUAL_UINT32(1234567, k_cyc_to_us_floor32(1234567));
	TEST_ASSERT_EQUAL_UINT64(1234, k_cyc_to_ms_floor64(1234567));
}

void test_cyc_to_ticks_and_back(void)
{
	/* 1 tick = 1000 cycles */
	TEST_ASSERT_EQUAL_UINT32(0, k_cyc_to_ticks_floor32(999));
	TEST_ASSERT_EQUAL_UINT32(1, k_cyc_to_ticks_ceil32(999));
	TEST_ASSERT_EQUAL_UINT32(1, k_cyc_to_ticks_floor32(1001));
	TEST_ASSERT_EQUAL_UINT32(2, k_cyc_to_ticks_ceil32(1001));
	TEST_ASSERT_EQUAL_UINT32(2000, k_ticks_to_cyc_floor32(2));
	TEST_ASSERT_EQUAL_UINT32(2000, k_ticks_to_cyc_ceil32(2));
}

void test_ticks_to_sec_ms_us_ns(void)
{
	TEST_ASSERT_EQUAL_UINT32(1, k_ticks_to_sec_floor32(1000));
	TEST_ASSERT_EQUAL_UINT32(500, k_ticks_to_ms_floor32(500));
	/* 1 kHz ticks: ms is identity, no rounding difference */
	TEST_ASSERT_EQUAL_UINT32(500, k_ticks_to_ms_ceil32(500));
	/* 1 tick = 1 ms = 1000 us = 1000000 ns */
	TEST_ASSERT_EQUAL_UINT32(1000, k_ticks_to_us_floor32(1));
	TEST_ASSERT_EQUAL_UINT32(1000000, k_ticks_to_ns_floor32(1));
	TEST_ASSERT_EQUAL_UINT64(1000, k_ticks_to_us_floor64(1));
}

void test_ns_to_cyc(void)
{
	/* 1 cyc = 1000 ns */
	TEST_ASSERT_EQUAL_UINT32(0, k_ns_to_cyc_floor32(999));
	TEST_ASSERT_EQUAL_UINT32(1, k_ns_to_cyc_ceil32(999));
	TEST_ASSERT_EQUAL_UINT32(1, k_ns_to_cyc_floor32(1000));
	TEST_ASSERT_EQUAL_UINT32(1, k_ns_to_cyc_ceil32(1000));
	TEST_ASSERT_EQUAL_UINT32(2, k_ns_to_cyc_ceil32(1001));
}

void test_forever_macros(void)
{
	TEST_ASSERT_EQUAL_INT(-1, SYS_FOREVER_MS);
	TEST_ASSERT_EQUAL_INT(-1, SYS_FOREVER_US);
}
