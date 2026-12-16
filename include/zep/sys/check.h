/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Minimal replacement for Zephyr's sys/check.h: CHECK() maps onto the
 * ported assertion machinery.
 */

#ifndef ZEP_INCLUDE_SYS_CHECK_H_
#define ZEP_INCLUDE_SYS_CHECK_H_

#include <stdbool.h>
#include <zep/sys/__assert.h>

#define CHECK(expr) __ASSERT_NO_MSG(expr)
#define __CHECK(expr) __ASSERT_NO_MSG(expr)

#endif /* ZEP_INCLUDE_SYS_CHECK_H_ */
