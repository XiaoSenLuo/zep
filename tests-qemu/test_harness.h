#ifndef TEST_HARNESS_H_
#define TEST_HARNESS_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern unsigned int ztest_asserts;
extern unsigned int ztest_failures;
extern const char *ztest_suite;

#define ZTEST_ASSERT(cond)                                                    \
	do {                                                                  \
		ztest_asserts++;                                              \
		if (!(cond)) {                                                 \
			ztest_failures++;                                      \
			qemu_write0("FAIL ");                                  \
			qemu_write0(__FILE__);                                 \
			qemu_write0(":");                                      \
			qemu_write0(ZTEST_STR(__LINE__));                      \
			qemu_write0(": assert failed: '");                     \
			qemu_write0(#cond);                                    \
			qemu_write0("'\n");                                    \
		}                                                              \
	} while (0)

#define ZTEST_STR(x) ZTEST_STR2(x)
#define ZTEST_STR2(x) #x

#define ZTEST_ASSERT_STREQ(expected, actual)                                  \
	do {                                                                  \
		if (strcmp((expected), (actual)) != 0) {                      \
			ztest_failures++;                                      \
			qemu_write0("FAIL string mismatch at line ");         \
			qemu_write0(ZTEST_STR(__LINE__));                     \
			qemu_write0("\n  expected: '");                       \
			qemu_write0(expected);                                \
			qemu_write0("'\n  actual:   '");                      \
			qemu_write0(actual);                                  \
			qemu_write0("'\n");                                   \
		}                                                              \
		ztest_asserts++;                                              \
	} while (0)

#define ZTEST_ASSERT_STRCONTAINS(haystack, needle)                            \
	do {                                                                  \
		if (strstr((haystack), (needle)) == NULL) {                   \
			ztest_failures++;                                      \
			qemu_write0("FAIL missing '");                        \
			qemu_write0(needle);                                  \
			qemu_write0("' at line ");                            \
			qemu_write0(ZTEST_STR(__LINE__));                     \
			qemu_write0(" in output:\n");                         \
			qemu_write0(haystack);                                \
			qemu_write0("\n");                                    \
		}                                                              \
		ztest_asserts++;                                              \
	} while (0)

int ztest_report(void);

void qemu_write0(const char *str);
void qemu_exit(int code);

#endif /* TEST_HARNESS_H_ */
