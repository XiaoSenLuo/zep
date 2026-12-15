/*
 * Copyright (c) 2011-2014, Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdarg.h>
#include <stdio.h>
#include <zep/toolchain.h>
#include <zep/sys/__assert.h>

/*
 * Default assertion hooks. Both are weak and may be overridden by the
 * application. By default assert messages go to stderr and a failed
 * assertion traps (UDF instruction on Cortex-M with GNU tools).
 */

__weak void assert_print(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	(void)vfprintf(stderr, fmt, ap);
	va_end(ap);
}

__weak void assert_post_action(const char *file, unsigned int line)
{
	(void)file;
	(void)line;
	__builtin_trap();
}
