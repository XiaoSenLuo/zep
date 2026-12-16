#include "test_harness.h"
#include "qemu_semihost.h"

unsigned int ztest_asserts;
unsigned int ztest_failures;
const char *ztest_suite = "?";

const char *ztest_itoa(unsigned int v)
{
	static char buf[12];
	char *p = buf + sizeof(buf) - 1;

	*p = '\0';
	do {
		*--p = '0' + (v % 10);
		v /= 10;
	} while (v != 0);
	return p;
}

int ztest_report(void)
{
	qemu_write0("==== SUITE ");
	qemu_write0(ztest_suite);
	qemu_write0(": ");
	qemu_write0(ztest_failures == 0 ? "PASS (" : "FAIL (");
	qemu_write0(ztest_itoa(ztest_asserts));
	qemu_write0(" asserts, ");
	qemu_write0(ztest_itoa(ztest_failures));
	qemu_write0(" failures)\n");
	return ztest_failures == 0 ? 0 : 1;
}
