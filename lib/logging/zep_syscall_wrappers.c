/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * In Zephyr the __syscall API is bridged to the z_impl_* implementations
 * by generated syscall headers. With __syscall compiled out the public
 * names would be missing, so the thin wrappers live here (all OS-related
 * bridging stays out of the ported core files).
 */

#include <stdbool.h>
#include <stdint.h>
#include <zep/logging/log_backend.h>
#include <zep/logging/log_ctrl.h>
#include <zep/logging/log_msg.h>

void log_panic(void);
bool log_process(void);
uint32_t log_buffered_cnt(void);
uint32_t log_filter_set(struct log_backend const *const backend,
			uint32_t domain_id, int16_t source, uint32_t level);
uint32_t log_frontend_filter_set(int16_t source_id, uint32_t level);
void z_log_msg_simple_create_0(const void *source, uint32_t level, const char *fmt);
void z_log_msg_simple_create_1(const void *source, uint32_t level, const char *fmt,
			       uint32_t arg);
void z_log_msg_simple_create_2(const void *source, uint32_t level, const char *fmt,
			       uint32_t arg1, uint32_t arg2);
void z_log_msg_static_create(const void *source, const struct log_msg_desc desc,
			     uint8_t *package, const void *data);

extern void z_impl_log_panic(void);
extern bool z_impl_log_process(void);
extern uint32_t z_impl_log_buffered_cnt(void);
extern uint32_t z_impl_log_filter_set(struct log_backend const *const backend,
				      uint32_t domain_id, int16_t source,
				      uint32_t level);
extern uint32_t z_impl_log_frontend_filter_set(int16_t source_id, uint32_t level);
extern void z_impl_z_log_msg_simple_create_0(const void *source, uint32_t level,
					     const char *fmt);
extern void z_impl_z_log_msg_simple_create_1(const void *source, uint32_t level,
					     const char *fmt, uint32_t arg);
extern void z_impl_z_log_msg_simple_create_2(const void *source, uint32_t level,
					     const char *fmt, uint32_t arg1,
					     uint32_t arg2);
extern void z_impl_z_log_msg_static_create(const void *source,
					   const struct log_msg_desc desc,
					   uint8_t *package, const void *data);

void log_panic(void)
{
	z_impl_log_panic();
}

bool log_process(void)
{
	return z_impl_log_process();
}

uint32_t log_buffered_cnt(void)
{
	return z_impl_log_buffered_cnt();
}

uint32_t log_filter_set(struct log_backend const *const backend,
			uint32_t domain_id, int16_t source, uint32_t level)
{
	return z_impl_log_filter_set(backend, domain_id, source, level);
}

uint32_t log_frontend_filter_set(int16_t source_id, uint32_t level)
{
	return z_impl_log_frontend_filter_set(source_id, level);
}

void z_log_msg_simple_create_0(const void *source, uint32_t level, const char *fmt)
{
	z_impl_z_log_msg_simple_create_0(source, level, fmt);
}

void z_log_msg_simple_create_1(const void *source, uint32_t level, const char *fmt,
			       uint32_t arg)
{
	z_impl_z_log_msg_simple_create_1(source, level, fmt, arg);
}

void z_log_msg_simple_create_2(const void *source, uint32_t level, const char *fmt,
			       uint32_t arg1, uint32_t arg2)
{
	z_impl_z_log_msg_simple_create_2(source, level, fmt, arg1, arg2);
}

void z_log_msg_static_create(const void *source, const struct log_msg_desc desc,
		     uint8_t *package, const void *data)
{
	z_impl_z_log_msg_static_create(source, desc, package, data);
}
