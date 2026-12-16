/*
 * Semihosting console + exit for the QEMU test images.
 * Run qemu with: -semihosting (see run_qemu_tests.ps1).
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "qemu_semihost.h"

#define SYS_WRITE0 0x04
#define SYS_EXIT   0x18
#define SYS_EXIT_EXTENDED 0x20

static long semihost_call(unsigned int op, void *arg)
{
	register uint32_t r0 __asm__("r0") = op;
	register void *r1 __asm__("r1") = arg;
	long ret;

	__asm__ volatile("bkpt 0xab"
			 : "=r"(r0)
			 : "r"(r0), "r"(r1)
			 : "memory");
	ret = (long)r0;
	return ret;
}

void qemu_write0(const char *str)
{
	(void)semihost_call(SYS_WRITE0, (void *)(uintptr_t)str);
}

void qemu_write(const char *buf, size_t len)
{
	/* SYS_WRITE would need a length-prefixed block; simply chunk it. */
	char tmp[128];

	while (len > 0) {
		size_t n = len < sizeof(tmp) - 1 ? len : sizeof(tmp) - 1;

		memcpy(tmp, buf, n);
		tmp[n] = '\0';
		qemu_write0(tmp);
		buf += n;
		len -= n;
	}
}

void qemu_exit(int code)
{
	/* SYS_EXIT_EXTENDED carries the real status code (32-bit field on
	 * AArch32/RISC-V). QEMU maps it directly to the process exit code. */
	static volatile unsigned long ext_block[2];

	ext_block[0] = 0x20026; /* ADP_Stopped_ApplicationExit */
	ext_block[1] = (unsigned long)code;
	(void)semihost_call(SYS_EXIT_EXTENDED, (void *)ext_block);
	for (;;) {
	}
}
