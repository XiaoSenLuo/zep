#ifndef ZEP_TEST_STUBS_H_
#define ZEP_TEST_STUBS_H_

#include <stddef.h>
#include <stdint.h>

/*
 * Test-side overrides for the weak library hooks.
 *
 * - sys_rand_get(): deterministic, fed by the test via zep_test_rand_feed()
 * - assert_print()/assert_post_action(): counted, non-fatal
 */

void zep_test_rand_feed(const void *data, size_t len);
void zep_test_rand_reset(void);

extern int zep_test_assert_print_calls;
extern int zep_test_assert_post_calls;
extern int zep_test_mpsc_lock_calls;
extern int zep_test_mpsc_unlock_calls;

#endif /* ZEP_TEST_STUBS_H_ */
