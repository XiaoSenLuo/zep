/* util component tests: macros and inline helpers from sys/util.h,
 * sys/util_macro.h and toolchain.h.
 */
#include <string.h>
#include <unity.h>
#include <zep/sys/util.h>
#include <zep/toolchain.h>

void setUp(void) {}
void tearDown(void) {}

struct container {
	int pad;
	int member;
};

#define SUM6(a, ...) (a + SUM5(__VA_ARGS__))
#define SUM5(a, b, c, d, e) (a + b + c + d + e)

static int for_each_sum;

#define ADD_TO_SUM(x) (for_each_sum += (x))

void test_bit_and_num_bits(void)
{
	TEST_ASSERT_EQUAL_UINT(0x8, BIT(3));
	TEST_ASSERT_EQUAL_UINT(1, BIT(0));
	TEST_ASSERT_EQUAL_UINT(8, NUM_BITS(uint8_t));
	TEST_ASSERT_EQUAL_UINT(32, NUM_BITS(uint32_t));
}

void test_toolchain_endian_detection(void)
{
	/* The test host (x86/ARM LE) is little endian. */
	TEST_ASSERT_EQUAL_INT(1, ZEP_LITTLE_ENDIAN);
	TEST_ASSERT_EQUAL_INT(0, ZEP_BIG_ENDIAN);
}

void test_popcount_clz_ctz(void)
{
	TEST_ASSERT_EQUAL_UINT(0, POPCOUNT(0));
	TEST_ASSERT_EQUAL_UINT(1, POPCOUNT(1));
	TEST_ASSERT_EQUAL_UINT(8, POPCOUNT(0xFF));
	TEST_ASSERT_EQUAL_UINT(32, POPCOUNT(0xFFFFFFFFu));
	TEST_ASSERT_EQUAL_INT(31, CLZ(1));
	TEST_ASSERT_EQUAL_INT(0, CLZ(0x80000000));
	TEST_ASSERT_EQUAL_INT(0, CTZ(1));
	TEST_ASSERT_EQUAL_INT(5, CTZ(0x20));
}

void test_pointer_casts(void)
{
	int x;
	void *p = &x;

	TEST_ASSERT_EQUAL_UINT64((uintptr_t)&x, POINTER_TO_UINT(p));
	TEST_ASSERT_EQUAL_PTR(p, UINT_TO_POINTER(POINTER_TO_UINT(p)));
	TEST_ASSERT_EQUAL_INT64((intptr_t)&x, POINTER_TO_INT(p));
	TEST_ASSERT_EQUAL_PTR(p, INT_TO_POINTER(POINTER_TO_INT(p)));
}

void test_bits_per_byte_macros(void)
{
	TEST_ASSERT_EQUAL_UINT(8, BITS_PER_BYTE);
	TEST_ASSERT_EQUAL_UINT(4, BITS_PER_NIBBLE);
	TEST_ASSERT_EQUAL_UINT(2, NIBBLES_PER_BYTE);
	TEST_ASSERT_EQUAL_UINT(64, BITS_PER_LONG_LONG);
}

void test_genmask(void)
{
	TEST_ASSERT_EQUAL_HEX32(0x0000000CU, GENMASK(3, 2));
	TEST_ASSERT_EQUAL_HEX32(0x00000007U, GENMASK(2, 0));
	TEST_ASSERT_EQUAL_HEX32(0xFFFFFFFFU, GENMASK(31, 0));
	TEST_ASSERT_EQUAL_HEX64(0x000000000000000CULL, GENMASK64(3, 2));
	TEST_ASSERT_EQUAL_HEX64(0x8000000000000000ULL, GENMASK64(63, 63));
}

void test_zero_or_compile_error(void)
{
	/* ZERO_OR_COMPILE_ERROR(0) is a compile-time error by design */
	TEST_ASSERT_EQUAL_INT(0, ZERO_OR_COMPILE_ERROR(1));
	TEST_ASSERT_EQUAL_INT(0, ZERO_OR_COMPILE_ERROR(5 != 0));
}

void test_array_size_and_part_of_array(void)
{
	int arr[7];

	TEST_ASSERT_EQUAL_UINT(7, ARRAY_SIZE(arr));
	TEST_ASSERT_EQUAL_INT(1, PART_OF_ARRAY(arr, &arr[0]));
	TEST_ASSERT_EQUAL_INT(1, PART_OF_ARRAY(arr, &arr[6]));
	TEST_ASSERT_EQUAL_INT(1, IS_ARRAY_ELEMENT(arr, &arr[2]));

	size_t count = 0;

	ARRAY_FOR_EACH(arr, idx) {
		arr[idx] = (int)idx;
		count++;
	}
	TEST_ASSERT_EQUAL_UINT(7, count);

	count = 0;
	ARRAY_FOR_EACH_PTR(arr, ptr) {
		TEST_ASSERT_EQUAL_PTR(&arr[count], ptr);
		count++;
	}
	TEST_ASSERT_EQUAL_UINT(7, count);
}

void test_same_type(void)
{
	int a, b;
	double c;

	TEST_ASSERT_EQUAL_INT(1, SAME_TYPE(a, b));
	TEST_ASSERT_EQUAL_INT(0, SAME_TYPE(a, c));
}

void test_container_of(void)
{
	struct container c = { .pad = 1, .member = 2 };

	int *mp = &c.member;

	TEST_ASSERT_EQUAL_PTR(&c, CONTAINER_OF(mp, struct container, member));
	TEST_ASSERT_EQUAL_UINT(sizeof(int), SIZEOF_FIELD(struct container, member));
}

void test_concat(void)
{
	TEST_ASSERT_EQUAL_INT(21, CONCAT(SUM, 6)(1, 2, 3, 4, 5, 6));
}

void test_alignment_macros(void)
{
	TEST_ASSERT_EQUAL_INT(1, IS_ALIGNED(8, 8));
	TEST_ASSERT_EQUAL_INT(1, IS_ALIGNED(0, 4));
	TEST_ASSERT_EQUAL_INT(0, IS_ALIGNED(6, 4));
	TEST_ASSERT_EQUAL_UINT(8, ROUND_UP(6, 4));
	TEST_ASSERT_EQUAL_UINT(4, ROUND_UP(4, 4));
	TEST_ASSERT_EQUAL_UINT(4, ROUND_DOWN(6, 4));
	TEST_ASSERT_EQUAL_UINT(0, ROUND_DOWN(3, 4));
	TEST_ASSERT_EQUAL_UINT(sizeof(void *), WB_UP(1));
	TEST_ASSERT_EQUAL_UINT(0, WB_DN(3));
	TEST_ASSERT_EQUAL_UINT(1, DIV_ROUND_UP(1, 2));
	TEST_ASSERT_EQUAL_UINT(2, DIV_ROUND_UP(3, 2));
	TEST_ASSERT_EQUAL_UINT(2, DIV_ROUND_UP(4, 2));
	TEST_ASSERT_EQUAL_INT(3, DIV_ROUND_CLOSEST(5, 2));
	TEST_ASSERT_EQUAL_INT(-3, DIV_ROUND_CLOSEST(5, -2));
	TEST_ASSERT_EQUAL_INT(-3, DIV_ROUND_CLOSEST(-5, 2));
	TEST_ASSERT_EQUAL_INT(3, DIV_ROUND_CLOSEST(-5, -2));
	TEST_ASSERT_EQUAL_INT(2, DIV_ROUND_CLOSEST(5, 3));
}

void test_min_max_macros(void)
{
	TEST_ASSERT_EQUAL_INT(3, MAX(3, 2));
	TEST_ASSERT_EQUAL_INT(2, MIN(3, 2));
	TEST_ASSERT_EQUAL_INT(3, max(3, 2));
	TEST_ASSERT_EQUAL_INT(2, min(3, 2));
	TEST_ASSERT_EQUAL_INT(7, max3(7, 2, 5));
	TEST_ASSERT_EQUAL_INT(2, min3(7, 2, 5));
	TEST_ASSERT_EQUAL_INT(10, MAX_FROM_LIST(1, 5, 2, 10, 3));
	TEST_ASSERT_EQUAL_INT(10, MAX_FROM_LIST(10));
	TEST_ASSERT_EQUAL_INT(5, CLAMP(2, 5, 10));
	TEST_ASSERT_EQUAL_INT(5, clamp(2, 5, 10));
	TEST_ASSERT_EQUAL_INT(10, clamp(99, 5, 10));
	TEST_ASSERT_EQUAL_INT(7, clamp(7, 5, 10));
	/* single-evaluation variants */
	int n = 0;
	int m = 0;

	TEST_ASSERT_EQUAL_INT(10, max(n = 10, m = 5));
	TEST_ASSERT_EQUAL_INT(10, n);
	TEST_ASSERT_EQUAL_INT(5, m);
}

void test_in_range(void)
{
	TEST_ASSERT_TRUE(IN_RANGE(5, 1, 10));
	TEST_ASSERT_TRUE(IN_RANGE(1, 1, 10));
	TEST_ASSERT_TRUE(IN_RANGE(10, 1, 10));
	TEST_ASSERT_FALSE(IN_RANGE(0, 1, 10));
	TEST_ASSERT_FALSE(IN_RANGE(11, 1, 10));
}

void test_is_power_of_two(void)
{
	TEST_ASSERT_TRUE(is_power_of_two(1));
	TEST_ASSERT_TRUE(is_power_of_two(1024));
	TEST_ASSERT_FALSE(is_power_of_two(0));
	TEST_ASSERT_FALSE(is_power_of_two(1000));
	TEST_ASSERT_TRUE(IS_POWER_OF_TWO(64));
	TEST_ASSERT_FALSE(IS_POWER_OF_TWO(63));
}

void test_sys_sign(void)
{
	TEST_ASSERT_EQUAL_INT(1, SYS_SIGN(42));
	TEST_ASSERT_EQUAL_INT(-1, SYS_SIGN(-42));
	TEST_ASSERT_EQUAL_INT(0, SYS_SIGN(0));
}

void test_gcd_lcm(void)
{
	TEST_ASSERT_EQUAL_UINT(6, sys_gcd(12, 18));
	TEST_ASSERT_EQUAL_UINT(6, sys_gcd(18, 12));
	TEST_ASSERT_EQUAL_UINT(12, sys_gcd(12, 0));
	TEST_ASSERT_EQUAL_UINT(12, sys_gcd(0, 12));
	TEST_ASSERT_EQUAL_UINT(6, sys_gcd(-12, 18));
	TEST_ASSERT_EQUAL_UINT(36, sys_lcm(12, 18));
	TEST_ASSERT_EQUAL_UINT(0, sys_lcm(0, 18));
	TEST_ASSERT_EQUAL_UINT(84, sys_lcm(12, 14));
}

void test_arithmetic_shift_right(void)
{
	TEST_ASSERT_EQUAL_INT64(-16, arithmetic_shift_right(-16, 0));
	TEST_ASSERT_EQUAL_INT64(-2, arithmetic_shift_right(-16, 3));
	TEST_ASSERT_EQUAL_INT64(2, arithmetic_shift_right(16, 3));
	TEST_ASSERT_EQUAL_INT64(-1LL << 60, arithmetic_shift_right(-1LL << 63, 3));
}

void test_bytecpy_and_byteswp(void)
{
	uint8_t src[4] = {1, 2, 3, 4};
	uint8_t dst[4] = {0};

	bytecpy(dst, src, sizeof(src));
	TEST_ASSERT_EQUAL_UINT8_ARRAY(src, dst, 4);

	uint8_t a[3] = {1, 2, 3};
	uint8_t b[3] = {9, 8, 7};

	byteswp(a, b, 3);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){9, 8, 7}), a, 3);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){1, 2, 3}), b, 3);
}

void test_bcd_conversions(void)
{
	TEST_ASSERT_EQUAL_UINT8(42, bcd2bin(0x42));
	TEST_ASSERT_EQUAL_UINT8(0x42, bin2bcd(42));
	TEST_ASSERT_EQUAL_UINT8(0, bcd2bin(0));
	TEST_ASSERT_EQUAL_UINT8(0x99, bin2bcd(99));
}

void test_sign_extend(void)
{
	TEST_ASSERT_EQUAL_INT32(-1, sign_extend(0xFFFF, 15));
	TEST_ASSERT_EQUAL_INT32(0x7FFF, sign_extend(0x7FFF, 15));
	TEST_ASSERT_EQUAL_INT32(-2, sign_extend(0xFE, 7));
	TEST_ASSERT_EQUAL_INT64(-1, sign_extend_64(0xFFFFFFFFFFFFFFFFULL, 63));
	TEST_ASSERT_EQUAL_INT64(0x4000000000000000LL,
				sign_extend_64(0x4000000000000000ULL, 63));
}

void test_log2_macros(void)
{
	TEST_ASSERT_EQUAL_INT(-1, LOG2(0));
	TEST_ASSERT_EQUAL_INT(0, LOG2(1));
	TEST_ASSERT_EQUAL_INT(3, LOG2(8));
	TEST_ASSERT_EQUAL_INT(4, LOG2(31));
	TEST_ASSERT_EQUAL_INT(0, LOG2CEIL(1));
	TEST_ASSERT_EQUAL_INT(3, LOG2CEIL(8));
	TEST_ASSERT_EQUAL_INT(5, LOG2CEIL(31));
	TEST_ASSERT_EQUAL_UINT64(1, NHPOT(0));
	TEST_ASSERT_EQUAL_UINT64(1, NHPOT(1));
	TEST_ASSERT_EQUAL_UINT64(8, NHPOT(5));
	TEST_ASSERT_EQUAL_UINT64(1ULL << 32, NHPOT((1ULL << 32) - 1));
}

void test_pointer_overflow_detection(void)
{
	TEST_ASSERT_EQUAL_INT(0, Z_DETECT_POINTER_OVERFLOW((void *)0x1000, 0));
	TEST_ASSERT_EQUAL_INT(0, Z_DETECT_POINTER_OVERFLOW((void *)0x1000, 16));
	uintptr_t top = UINTPTR_MAX;

	TEST_ASSERT_EQUAL_INT(1, Z_DETECT_POINTER_OVERFLOW((void *)top, 1));
}

void test_mem_xor(void)
{
	uint8_t a[4] = {0xF0, 0x0F, 0xAA, 0x55};
	uint8_t b[4] = {0xFF, 0xFF, 0x00, 0x00};
	uint8_t out[4];

	mem_xor_n(out, a, b, 4);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x0F, 0xF0, 0xAA, 0x55}), out, 4);

	uint8_t o32[4];

	mem_xor_32(o32, a, b);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(((uint8_t[]){0x0F, 0xF0, 0xAA, 0x55}), o32, 4);

	uint8_t o128[16];

	mem_xor_128(o128, a, b);
	TEST_ASSERT_EQUAL_UINT8_ARRAY(out, o128, 4);
}

void test_util_memeq(void)
{
	const char x[4] = "abcd";

	TEST_ASSERT_TRUE(util_memeq(x, "abcd", 4));
	TEST_ASSERT_FALSE(util_memeq(x, "abce", 4));
	TEST_ASSERT_TRUE(util_eq(x, 4, x, 4));
	TEST_ASSERT_FALSE(util_eq(x, 4, x, 3));
	TEST_ASSERT_TRUE(util_eq(x, 0, "zz", 0));
}

void test_sys_count_bits(void)
{
	uint8_t v8[2] = {0x0F, 0x00};
	uint16_t v16 = 0x8001;

	TEST_ASSERT_EQUAL_UINT(4, sys_count_bits(v8, 1));
	TEST_ASSERT_EQUAL_UINT(4, sys_count_bits(v8, 2));
	TEST_ASSERT_EQUAL_UINT(2, sys_count_bits(&v16, sizeof(v16)));
}

void test_size_macros(void)
{
	TEST_ASSERT_EQUAL_UINT(1024, KB(1));
	TEST_ASSERT_EQUAL_UINT(1024 * 1024, MB(1));
	TEST_ASSERT_EQUAL_UINT(1024ULL * 1024 * 1024, GB(1));
	TEST_ASSERT_EQUAL_UINT(1000, KHZ(1));
	TEST_ASSERT_EQUAL_UINT(1000000, MHZ(1));
}

void test_is_enabled_and_cond_code(void)
{
	if (IS_ENABLED(1)) {
		TEST_PASS();
	} else {
		TEST_FAIL_MESSAGE("IS_ENABLED(1) was false");
	}

	if (IS_ENABLED(ZEP_UNDEFINED_MACRO_FOR_TEST)) {
		TEST_FAIL_MESSAGE("IS_ENABLED(undefined) was true");
	} else {
		TEST_PASS();
	}

	TEST_ASSERT_EQUAL_INT(42, COND_CODE_1(1, (42), (99)));
	TEST_ASSERT_EQUAL_INT(99, COND_CODE_1(0, (42), (99)));

	int if_enabled_var = 0;

	IF_ENABLED(1, (if_enabled_var = 7;))
	TEST_ASSERT_EQUAL_INT(7, if_enabled_var);

	IF_DISABLED(0, (if_enabled_var = 8;))
	TEST_ASSERT_EQUAL_INT(8, if_enabled_var);
}

void test_for_each(void)
{
	for_each_sum = 0;
	FOR_EACH(ADD_TO_SUM, (;), 1, 2, 3);
	TEST_ASSERT_EQUAL_INT(6, for_each_sum);

	for_each_sum = 0;
	FOR_EACH(ADD_TO_SUM, (;), 10);
	TEST_ASSERT_EQUAL_INT(10, for_each_sum);
}

void test_flexible_array_declare(void)
{
	struct outer {
		int header;
		FLEXIBLE_ARRAY_DECLARE(uint8_t, tail);
	} o = {0};

	TEST_ASSERT_EQUAL_UINT(sizeof(int), sizeof(o.header));
	(void)o;
}

void test_sys_clock_default_frequency(void)
{
	/* Configurable defaults from time_units.h */
	TEST_ASSERT_EQUAL_UINT(1000000, sys_clock_hw_cycles_per_sec());
	TEST_ASSERT_EQUAL_INT(-1, SYS_FOREVER_MS);
	TEST_ASSERT_EQUAL_INT(-1, SYS_FOREVER_US);
}
