/* assert hook component tests (sys/__assert.h + hook overrides).
 *
 * __ASSERT_ON is defined before any zep include so the active variants of
 * __ASSERT are compiled in. CODE_UNREACHABLE is neutralized because the
 * test stub for assert_post_action() returns normally.
 */
#define __ASSERT_ON 1
#define CODE_UNREACHABLE

#include <unity.h>
#include "zep_test_stubs.h"
#include <zep/sys/__assert.h>
#include <zep/sys/util.h>

void setUp(void)
{
	zep_test_assert_print_calls = 0;
	zep_test_assert_post_calls = 0;
}

void tearDown(void) {}

void test_assert_true_does_not_fire(void)
{
	__ASSERT(1 == 1, "never fires: %d", 42);
	TEST_ASSERT_EQUAL_INT(0, zep_test_assert_print_calls);
	TEST_ASSERT_EQUAL_INT(0, zep_test_assert_post_calls);
}

void test_assert_false_fires_hooks(void)
{
	__ASSERT(1 == 2, "fired: %d", 7);
	/* location line + message info are both printed */
	TEST_ASSERT_EQUAL_INT(2, zep_test_assert_print_calls);
	TEST_ASSERT_EQUAL_INT(1, zep_test_assert_post_calls);
}

void test_assert_no_msg(void)
{
	__ASSERT_NO_MSG(0);
	/* location line only */
	TEST_ASSERT_EQUAL_INT(1, zep_test_assert_print_calls);
	TEST_ASSERT_EQUAL_INT(1, zep_test_assert_post_calls);

	__ASSERT_NO_MSG(1);
	TEST_ASSERT_EQUAL_INT(1, zep_test_assert_print_calls);
	TEST_ASSERT_EQUAL_INT(1, zep_test_assert_post_calls);
}

void test_assert_eval_uses_expression(void)
{
	int x = 0;

	__ASSERT_EVAL(x = 5, x = 5, x == 5, "x is %d", x);
	/* expr2 evaluated before the check */
	TEST_ASSERT_EQUAL_INT(5, x);
	TEST_ASSERT_EQUAL_INT(0, zep_test_assert_post_calls);
}

void test_assert_print_and_post_action_are_callable(void)
{
	assert_print("direct %d\n", 1);
	assert_post_action("file.c", 10);
	TEST_ASSERT_EQUAL_INT(1, zep_test_assert_print_calls);
	TEST_ASSERT_EQUAL_INT(1, zep_test_assert_post_calls);
}

void test_assert_post_action_macro(void)
{
	__ASSERT(0, "macro");
	TEST_ASSERT_EQUAL_INT(1, zep_test_assert_post_calls);
}
