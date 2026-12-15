/* atomic component tests (sys/atomic.h, __atomic builtins). */
#include <unity.h>
#include <zep/sys/atomic.h>

void setUp(void) {}
void tearDown(void) {}

void test_atomic_init_macros(void)
{
	atomic_t v = ATOMIC_INIT(75);

	TEST_ASSERT_EQUAL_INT(75, atomic_get(&v));

	atomic_ptr_t p = ATOMIC_PTR_INIT(NULL);

	TEST_ASSERT_EQUAL_PTR(NULL, atomic_ptr_get(&p));
}

void test_atomic_get_set_clear(void)
{
	atomic_t v = ATOMIC_INIT(0);

	TEST_ASSERT_EQUAL_INT(0, atomic_set(&v, 42));
	TEST_ASSERT_EQUAL_INT(42, atomic_get(&v));
	TEST_ASSERT_EQUAL_INT(42, atomic_set(&v, 7));
	TEST_ASSERT_EQUAL_INT(7, atomic_clear(&v));
	TEST_ASSERT_EQUAL_INT(0, atomic_get(&v));
}

void test_atomic_ptr_get_set_clear(void)
{
	int a, b;
	atomic_ptr_t p = ATOMIC_PTR_INIT(&a);

	TEST_ASSERT_EQUAL_PTR(&a, atomic_ptr_get(&p));
	TEST_ASSERT_EQUAL_PTR(&a, atomic_ptr_set(&p, &b));
	TEST_ASSERT_EQUAL_PTR(&b, atomic_ptr_get(&p));
	TEST_ASSERT_EQUAL_PTR(&b, atomic_ptr_clear(&p));
	TEST_ASSERT_EQUAL_PTR(NULL, atomic_ptr_get(&p));
}

void test_atomic_add_sub_inc_dec(void)
{
	atomic_t v = ATOMIC_INIT(10);

	TEST_ASSERT_EQUAL_INT(10, atomic_add(&v, 5));
	TEST_ASSERT_EQUAL_INT(15, atomic_get(&v));
	TEST_ASSERT_EQUAL_INT(15, atomic_sub(&v, 3));
	TEST_ASSERT_EQUAL_INT(12, atomic_get(&v));
	TEST_ASSERT_EQUAL_INT(12, atomic_inc(&v));
	TEST_ASSERT_EQUAL_INT(13, atomic_get(&v));
	TEST_ASSERT_EQUAL_INT(13, atomic_dec(&v));
	TEST_ASSERT_EQUAL_INT(12, atomic_get(&v));
}

void test_atomic_bitwise_ops(void)
{
	atomic_t v = ATOMIC_INIT(0xF0);

	TEST_ASSERT_EQUAL_INT(0xF0, atomic_or(&v, 0x0F));
	TEST_ASSERT_EQUAL_INT(0xFF, atomic_get(&v));
	TEST_ASSERT_EQUAL_INT(0xFF, atomic_and(&v, 0x3C));
	TEST_ASSERT_EQUAL_INT(0x3C, atomic_get(&v));
	TEST_ASSERT_EQUAL_INT(0x3C, atomic_xor(&v, 0xFF));
	TEST_ASSERT_EQUAL_INT(0xC3, atomic_get(&v));
	/* fetch_nand returns the PREVIOUS value; memory holds ~(old & value) */
	atomic_set(&v, 0x0F);
	TEST_ASSERT_EQUAL_INT(0x0F, atomic_nand(&v, 0x0F));
	TEST_ASSERT_EQUAL_INT(-16, atomic_get(&v));
}

void test_atomic_cas(void)
{
	atomic_t v = ATOMIC_INIT(1);

	TEST_ASSERT_TRUE(atomic_cas(&v, 1, 2));
	TEST_ASSERT_EQUAL_INT(2, atomic_get(&v));
	TEST_ASSERT_FALSE(atomic_cas(&v, 1, 3));
	TEST_ASSERT_EQUAL_INT(2, atomic_get(&v));
}

void test_atomic_ptr_cas(void)
{
	int a, b;
	atomic_ptr_t p = ATOMIC_PTR_INIT(&a);

	TEST_ASSERT_TRUE(atomic_ptr_cas(&p, &a, &b));
	TEST_ASSERT_EQUAL_PTR(&b, atomic_ptr_get(&p));
	TEST_ASSERT_FALSE(atomic_ptr_cas(&p, &a, &a));
	TEST_ASSERT_EQUAL_PTR(&b, atomic_ptr_get(&p));
}

void test_atomic_bit_ops_single_word(void)
{
	ATOMIC_DEFINE(bits, 32);

	TEST_ASSERT_FALSE(atomic_test_bit(bits, 5));
	atomic_set_bit(bits, 5);
	TEST_ASSERT_TRUE(atomic_test_bit(bits, 5));
	TEST_ASSERT_TRUE(atomic_test_and_clear_bit(bits, 5));
	TEST_ASSERT_FALSE(atomic_test_bit(bits, 5));
	TEST_ASSERT_FALSE(atomic_test_and_set_bit(bits, 7));
	TEST_ASSERT_TRUE(atomic_test_and_set_bit(bits, 7));
	atomic_clear_bit(bits, 7);
	TEST_ASSERT_FALSE(atomic_test_bit(bits, 7));
	atomic_set_bit_to(bits, 9, true);
	TEST_ASSERT_TRUE(atomic_test_bit(bits, 9));
	atomic_set_bit_to(bits, 9, false);
	TEST_ASSERT_FALSE(atomic_test_bit(bits, 9));
}

void test_atomic_bit_ops_array(void)
{
	/* 100 bits -> ceil(100 / ATOMIC_BITS) words */
	ATOMIC_DEFINE(bits, 100);

	TEST_ASSERT_EQUAL_UINT(ATOMIC_BITMAP_SIZE(100), ARRAY_SIZE(bits));

	atomic_set_bit(bits, 67);
	TEST_ASSERT_TRUE(atomic_test_bit(bits, 67));
	TEST_ASSERT_FALSE(atomic_test_bit(bits, 66));
	atomic_set_bit(bits, 99);
	TEST_ASSERT_TRUE(atomic_test_bit(bits, 99));
	atomic_clear_bit(bits, 67);
	atomic_clear_bit(bits, 99);
	TEST_ASSERT_FALSE(atomic_test_bit(bits, 67));
	TEST_ASSERT_FALSE(atomic_test_bit(bits, 99));
}

void test_atomic_bits_constants(void)
{
	TEST_ASSERT_EQUAL_UINT(sizeof(long) * 8, ATOMIC_BITS);
	TEST_ASSERT_EQUAL_UINT(1, ATOMIC_BITMAP_SIZE(1));
	TEST_ASSERT_EQUAL_UINT(1, ATOMIC_BITMAP_SIZE(ATOMIC_BITS));
	TEST_ASSERT_EQUAL_UINT(2, ATOMIC_BITMAP_SIZE(ATOMIC_BITS + 1));
}
