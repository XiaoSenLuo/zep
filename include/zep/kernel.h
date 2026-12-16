/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Single OS-abstraction layer for the zep logging/shell port.
 *
 * This is the ONLY place where OS-related functionality is declared for
 * the ported code. All functions have __weak default implementations in
 * lib/os/zep_kernel_weak.c with no-OS, single-threaded semantics. An
 * application running on an RTOS overrides them with strong symbols.
 */

#ifndef ZEP_INCLUDE_KERNEL_H_
#define ZEP_INCLUDE_KERNEL_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <zep/toolchain.h>
#include <zep/types.h>
#include <zep/sys/sys_heap.h>
#include <zep/sys/printk.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Base clock hook                                                     */
/* ------------------------------------------------------------------ */

/*
 * The one true time source every default timing function derives from.
 * Override it (e.g. SysTick millisecond counter on Cortex-M, clock on a
 * host). Returns monotonically non-decreasing milliseconds.
 */
uint32_t zep_os_time_ms(void);

/* ------------------------------------------------------------------ */
/* Timeouts / timepoints                                               */
/* ------------------------------------------------------------------ */

typedef int64_t k_ticks_t;
typedef k_ticks_t k_timeout_t;

#define K_TICKS_FOREVER (-1)
#define K_FOREVER ((k_timeout_t)K_TICKS_FOREVER)
#define K_NO_WAIT ((k_timeout_t)0)
#define K_TICKS(t) ((k_timeout_t)(t))
/* The weak layer keeps a single millisecond time base. */
#define K_MSEC(ms) ((k_timeout_t)(ms))
#define K_SECONDS(s) ((k_timeout_t)((int64_t)(s) * 1000))
#define K_USEC(us) ((k_timeout_t)(((int64_t)(us) + 999) / 1000))
#define K_CYC(cyc) K_USEC(zep_os_cycles_to_us64(cyc))
#define K_TIMEOUT_EQ(a, b) ((a) == (b))

uint64_t zep_os_cycles_to_us64(uint32_t cycles);

typedef uint64_t k_timepoint_t;

static inline k_timepoint_t sys_timepoint_calc(k_timeout_t timeout)
{
	if (timeout == K_FOREVER) {
		return UINT64_MAX;
	}
	return (uint64_t)zep_os_time_ms() + (uint64_t)timeout;
}

static inline int64_t sys_timepoint_timeout(k_timepoint_t timepoint)
{
	if (timepoint == UINT64_MAX) {
		return -1;
	}
	int64_t elapsed = (int64_t)zep_os_time_ms();

	return (int64_t)timepoint - elapsed;
}

static inline bool sys_timepoint_expired(k_timepoint_t timepoint)
{
	if (timepoint == UINT64_MAX) {
		return false;
	}
	return (uint64_t)zep_os_time_ms() >= timepoint;
}

static inline int sys_timepoint_cmp(k_timepoint_t a, k_timepoint_t b)
{
	if (a == b) {
		return 0;
	}
	return a > b ? 1 : -1;
}

/* ------------------------------------------------------------------ */
/* Time                                                                */
/* ------------------------------------------------------------------ */

int64_t k_uptime_get(void);
uint32_t k_uptime_get_32(void);
uint32_t k_cycle_get_32(void);
int64_t sys_clock_tick_get(void);
uint32_t sys_clock_tick_get_32(void);

k_timeout_t k_sleep(k_timeout_t timeout);
k_timeout_t k_msleep(int64_t ms);
k_timeout_t k_usleep(int64_t us);
void k_busy_wait(uint32_t usec_to_wait);

/* ------------------------------------------------------------------ */
/* Events (single-threaded default: simple event bitmask)              */
/* ------------------------------------------------------------------ */

struct k_event {
	uint32_t events;
};

static inline void k_event_init(struct k_event *event)
{
	event->events = 0;
}

uint32_t k_event_post(struct k_event *event, uint32_t events);
uint32_t k_event_set(struct k_event *event, uint32_t events);
uint32_t k_event_clear(struct k_event *event, uint32_t events);
uint32_t k_event_test(struct k_event *event, uint32_t events);
uint32_t k_event_wait(struct k_event *event, uint32_t events, bool reset,
		      k_timeout_t timeout);
uint32_t k_event_wait_all(struct k_event *event, uint32_t events, bool reset,
			  k_timeout_t timeout);

/* ------------------------------------------------------------------ */
/* Semaphores (single-threaded default: counting state)                */
/* ------------------------------------------------------------------ */

struct k_sem {
	unsigned int count;
	unsigned int limit;
};

int k_sem_init(struct k_sem *sem, unsigned int initial_count, unsigned int limit);
int k_sem_take(struct k_sem *sem, k_timeout_t timeout);
void k_sem_give(struct k_sem *sem);
void k_sem_reset(struct k_sem *sem);
static inline unsigned int k_sem_count_get(struct k_sem *sem)
{
	return sem->count;
}

#define K_SEM_DEFINE(name, initial_count, count_limit) \
	struct k_sem name = { (initial_count), (count_limit) }

/* ------------------------------------------------------------------ */
/* Threads                                                             */
/* ------------------------------------------------------------------ */

struct k_thread {
	uint8_t opaque[64];
};

typedef struct k_thread *k_tid_t;

typedef void (*k_thread_entry_t)(void *p1, void *p2, void *p3);

typedef uint8_t k_thread_stack_t;

#define K_KERNEL_STACK_DEFINE(sym, size) \
	K_THREAD_STACK_DEFINE(sym, size)
#define K_THREAD_STACK_DEFINE(sym, size) \
	k_thread_stack_t sym[size] __aligned(8)
#define K_KERNEL_STACK_LEN(size) (size)
#define K_KERNEL_STACK_SIZEOF(sym) (sizeof(sym))

/* Thread priorities (single default level without an OS). */
#define K_LOWEST_APPLICATION_THREAD_PRIO 14
#define K_HIGHEST_APPLICATION_THREAD_PRIO 0

k_tid_t k_thread_create(struct k_thread *thread, k_thread_stack_t *stack,
			 size_t stack_size, k_thread_entry_t entry,
			 void *p1, void *p2, void *p3, int prio,
			 uint32_t options, k_timeout_t delay);
int k_thread_name_set(k_tid_t thread, const char *str);
int k_thread_name_copy(k_tid_t thread, char *buf, size_t size);
const char *k_thread_name_get(k_tid_t thread);
void k_thread_abort(k_tid_t thread);
void k_panic(void);
k_tid_t k_current_get(void);
static inline bool k_is_in_isr(void)
{
	extern bool zep_os_in_isr(void);

	return zep_os_in_isr();
}
static inline bool k_is_pre_kernel(void)
{
	return false;
}
static inline bool k_is_user_context(void)
{
	return false;
}
static inline int k_thread_priority_get(k_tid_t thread)
{
	ARG_UNUSED(thread);
	return 0;
}

/* ------------------------------------------------------------------ */
/* Timers                                                              */
/* ------------------------------------------------------------------ */

struct k_timer {
	uint64_t deadline_ms;
};

typedef void (*k_timer_expiry_t)(struct k_timer *timer);

void k_timer_init(struct k_timer *timer, k_timer_expiry_t expiry,
		  k_timer_expiry_t stop);
void k_timer_start(struct k_timer *timer, k_timeout_t duration, k_timeout_t period);
void k_timer_stop(struct k_timer *timer);
static inline k_timeout_t k_timer_remaining_get(struct k_timer *timer)
{
	if (timer->deadline_ms == 0) {
		return K_FOREVER;
	}
	int64_t left = (int64_t)timer->deadline_ms - (int64_t)zep_os_time_ms();

	return left > 0 ? (k_timeout_t)left : (k_timeout_t)0;
}

/* ------------------------------------------------------------------ */
/* Spinlocks / interrupts                                              */
/* ------------------------------------------------------------------ */

struct k_spinlock {
	uint8_t opaque[8];
};

typedef unsigned int k_spinlock_key_t;

static inline k_spinlock_key_t k_spin_lock(struct k_spinlock *l)
{
	ARG_UNUSED(l);
	return 0;
}
static inline void k_spin_unlock(struct k_spinlock *l, k_spinlock_key_t key)
{
	ARG_UNUSED(l);
	ARG_UNUSED(key);
}

int arch_irq_lock(void);
void arch_irq_unlock(int key);
bool arch_irq_unlocked(int key);

static inline int irq_lock(void)
{
	return arch_irq_lock();
}

static inline void irq_unlock(int key)
{
	arch_irq_unlock(key);
}

/* ------------------------------------------------------------------ */
/* Heaps / allocation                                                  */
/* ------------------------------------------------------------------ */

struct k_heap {
	struct sys_heap heap;
};

void *k_heap_alloc(struct k_heap *heap, size_t bytes, k_timeout_t timeout);
void *k_heap_aligned_alloc(struct k_heap *heap, size_t align, size_t bytes,
			   k_timeout_t timeout);
void k_heap_free(struct k_heap *heap, void *mem);
static inline void k_heap_init(struct k_heap *heap, void *mem, size_t bytes)
{
	sys_heap_init(&heap->heap, mem, bytes);
}

void *k_malloc(size_t size);
void *k_calloc(size_t n, size_t size);
void k_free(void *ptr);

#define K_HEAP_DEFINE(name, bytes)					\
	static uint8_t __aligned(8) name##_buf[bytes];			\
	struct k_heap name = {						\
		.heap = {						\
			.heap = NULL,					\
			.init_mem = name##_buf,				\
			.init_bytes = bytes,				\
		},							\
	}

/* ------------------------------------------------------------------ */
/* Init hooks (no-op without an OS)                                    */
/* ------------------------------------------------------------------ */

#define SYS_INIT(fn, level, prio)

#ifdef __cplusplus
}
#endif

#endif /* ZEP_INCLUDE_KERNEL_H_ */
