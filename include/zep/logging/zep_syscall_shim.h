/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * In Zephyr the __syscall API (log_process, z_log_msg_static_create, ...)
 * is bridged to its z_impl_* implementation by generated syscall headers.
 * With __syscall defined to nothing the wrappers are missing; they are
 * provided in lib/logging/zep_syscall_wrappers.c.
 */

#ifndef ZEP_INCLUDE_LOGGING_ZEP_SYSCALL_SHIM_H_
#define ZEP_INCLUDE_LOGGING_ZEP_SYSCALL_SHIM_H_

#endif /* ZEP_INCLUDE_LOGGING_ZEP_SYSCALL_SHIM_H_ */
