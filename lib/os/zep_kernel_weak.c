/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Default (no-OS, single-threaded) implementations of every hook declared
 * in <zep/kernel.h>. All symbols are weak: an application running on an
 * RTOS provides strong definitions to override the ones it needs.
 */

#include <errno.h>
#include <stdlib.h>
#include <zep/kernel.h>
#include <zep/sys/util.h>

/* ------------------------------------------------------------------ */
/* Base clock                                                          */
/* ------------------------------------------------------------------ */

__weak uint32_t zep_os_time_ms(void)
{
	return 0;
}

__weak uint64_t zep_os_cycles_to_us64(uint32_t cycles)
{
	/* Default cycle frequency: 1 MHz (matches ZEP_SYS_CLOCK_HW_CYCLES_PER_SEC). */
	return (uint64_t)cycles;
}

__weak bool zep_os_in_isr(void)
{
	return false;
}

/* ------------------------------------------------------------------ */
/* Time                                                                */
/* ------------------------------------------------------------------ */

__weak int64_t k_uptime_get(void)
{
	return (int64_t)zep_os_time_ms();
}

__weak uint32_t k_uptime_get_32(void)
{
	return zep_os_time_ms();
}

__weak uint32_t k_cycle_get_32(void)
{
	/* Default 1 MHz cycle frequency: cycles == microseconds == 1000 * ms. */
	return zep_os_time_ms() * 1000U;
}

__weak int64_t sys_clock_tick_get(void)
{
	/* Default 1 kHz tick rate: ticks == milliseconds. */
	return (int64_t)zep_os_time_ms();
}

__weak uint32_t sys_clock_tick_get_32(void)
{
	return zep_os_time_ms();
}

__weak k_timeout_t k_sleep(k_timeout_t timeout)
{
	return k_msleep(timeout);
}

__weak k_timeout_t k_msleep(int64_t ms)
{
	/* Without an OS there is nothing to sleep for; report the full delay
	 * as elapsed (Zephyr returns remaining time on early wakeup). */
	return K_MSEC(ms);
}

__weak k_timeout_t k_usleep(int64_t us)
{
	return K_USEC(us);
}

__weak void k_busy_wait(uint32_t usec_to_wait)
{
	ARG_UNUSED(usec_to_wait);
}

/* ------------------------------------------------------------------ */
/* Events                                                              */
/* ------------------------------------------------------------------ */

__weak uint32_t k_event_post(struct k_event *event, uint32_t events)
{
	event->events |= events;
	return event->events;
}

__weak uint32_t k_event_set(struct k_event *event, uint32_t events)
{
	event->events = events;
	return event->events;
}

__weak uint32_t k_event_clear(struct k_event *event, uint32_t events)
{
	event->events &= ~events;
	return event->events;
}

__weak uint32_t k_event_test(struct k_event *event, uint32_t events)
{
	return event->events & events;
}

__weak uint32_t k_event_wait(struct k_event *event, uint32_t events, bool reset,
			     k_timeout_t timeout)
{
	uint32_t matched = event->events & events;

	if (matched == 0 && timeout != K_FOREVER) {
		/* Poll until timeout expires (single-threaded approximation:
		 * time may have advanced via the clock hook). */
		k_timepoint_t tp = sys_timepoint_calc(timeout);

		while (!sys_timepoint_expired(tp)) {
			matched = event->events & events;
			if (matched != 0) {
				break;
			}
		}
	}

	if (reset && matched != 0) {
		event->events &= ~matched;
	}
	return matched;
}

__weak uint32_t k_event_wait_all(struct k_event *event, uint32_t events,
				 bool reset, k_timeout_t timeout)
{
	if ((event->events & events) != events) {
		return 0;
	}
	if (reset) {
		event->events &= ~events;
	}
	return events;
}

/* ------------------------------------------------------------------ */
/* Semaphores                                                          */
/* ------------------------------------------------------------------ */

__weak int k_sem_init(struct k_sem *sem, unsigned int initial_count,
		      unsigned int limit)
{
	__ASSERT_NO_MSG(sem != NULL);
	if (initial_count > limit) {
		return -EINVAL;
	}
	sem->count = initial_count;
	sem->limit = limit;
	return 0;
}

__weak int k_sem_take(struct k_sem *sem, k_timeout_t timeout)
{
	if (sem->count == 0) {
		if (timeout == K_NO_WAIT) {
			return -EBUSY;
		}
		/* Without an OS, blocking can never be satisfied. */
		return -EAGAIN;
	}
	sem->count--;
	return 0;
}

__weak void k_sem_give(struct k_sem *sem)
{
	if (sem->count < sem->limit) {
		sem->count++;
	}
}

__weak void k_sem_reset(struct k_sem *sem)
{
	sem->count = 0;
}

/* ------------------------------------------------------------------ */
/* Threads                                                             */
/* ------------------------------------------------------------------ */

/* Storage for the not-started thread entries (default threading model:
 * threads are never started; the application overrides k_thread_create
 * when running on an RTOS). */
static struct k_thread zep_dummy_thread;
static k_tid_t zep_created_threads[4];
static unsigned int zep_created_thread_count;

__weak k_tid_t k_thread_create(struct k_thread *thread, k_thread_stack_t *stack,
			       size_t stack_size, k_thread_entry_t entry,
			       void *p1, void *p2, void *p3, int prio,
			       uint32_t options, k_timeout_t delay)
{
	ARG_UNUSED(stack);
	ARG_UNUSED(stack_size);
	ARG_UNUSED(prio);
	ARG_UNUSED(options);
	ARG_UNUSED(delay);

	if (thread == NULL) {
		thread = &zep_dummy_thread;
	}
	if (zep_created_thread_count < ARRAY_SIZE(zep_created_threads)) {
		zep_created_threads[zep_created_thread_count++] = thread;
	}
	/* Remember the entry for a host-side scheduler shim, never start it. */
	(void)entry;
	(void)p1;
	(void)p2;
	(void)p3;
	return thread;
}

__weak int k_thread_name_set(k_tid_t thread, const char *str)
{
	ARG_UNUSED(thread);
	ARG_UNUSED(str);
	return 0;
}

__weak int k_thread_name_copy(k_tid_t thread, char *buf, size_t size)
{
	ARG_UNUSED(thread);
	if (size == 0) {
		return -EINVAL;
	}
	buf[0] = '\0';
	return 0;
}

__weak const char *k_thread_name_get(k_tid_t thread)
{
	ARG_UNUSED(thread);
	return "";
}

__weak void k_panic(void)
{
	__builtin_trap();
}

__weak void k_thread_abort(k_tid_t thread)
{
	ARG_UNUSED(thread);
}

__weak k_tid_t k_current_get(void)
{
	return &zep_dummy_thread;
}

/* ------------------------------------------------------------------ */
/* Timers                                                              */
/* ------------------------------------------------------------------ */

__weak void k_timer_init(struct k_timer *timer, k_timer_expiry_t expiry,
			 k_timer_expiry_t stop)
{
	ARG_UNUSED(expiry);
	ARG_UNUSED(stop);
	timer->deadline_ms = 0;
}

__weak void k_timer_start(struct k_timer *timer, k_timeout_t duration,
			  k_timeout_t period)
{
	ARG_UNUSED(period);
	if (duration == K_FOREVER || duration == 0) {
		timer->deadline_ms = 0;
		return;
	}
	timer->deadline_ms = (uint64_t)zep_os_time_ms() + (uint64_t)duration;
}

__weak void k_timer_stop(struct k_timer *timer)
{
	timer->deadline_ms = 0;
}

/* ------------------------------------------------------------------ */
/* Interrupts                                                          */
/* ------------------------------------------------------------------ */

__weak int arch_irq_lock(void)
{
	return 0;
}

__weak void arch_irq_unlock(int key)
{
	ARG_UNUSED(key);
}

__weak bool arch_irq_unlocked(int key)
{
	return key == 0;
}

/* ------------------------------------------------------------------ */
/* Cache maintenance (no-ops without cache-aware hardware or OS)       */
/* ------------------------------------------------------------------ */

__weak void sys_cache_data_flush_range(void *addr, size_t size)
{
	ARG_UNUSED(addr);
	ARG_UNUSED(size);
}

__weak void sys_cache_data_invd_range(void *addr, size_t size)
{
	ARG_UNUSED(addr);
	ARG_UNUSED(size);
}

__weak void sys_cache_data_flush_and_invd_range(void *addr, size_t size)
{
	ARG_UNUSED(addr);
	ARG_UNUSED(size);
}

/* ------------------------------------------------------------------ */
/* Heaps / allocation                                                  */
/* ------------------------------------------------------------------ */

static void k_heap_lazy_init(struct k_heap *heap)
{
	if (heap->heap.heap == NULL && heap->heap.init_mem != NULL) {
		sys_heap_init(&heap->heap, heap->heap.init_mem, heap->heap.init_bytes);
	}
}

__weak void *k_heap_alloc(struct k_heap *heap, size_t bytes, k_timeout_t timeout)
{
	ARG_UNUSED(timeout);
	__ASSERT_NO_MSG(heap != NULL);
	k_heap_lazy_init(heap);
	return sys_heap_alloc(&heap->heap, bytes);
}

__weak void *k_heap_aligned_alloc(struct k_heap *heap, size_t align,
				  size_t bytes, k_timeout_t timeout)
{
	ARG_UNUSED(timeout);
	__ASSERT_NO_MSG(heap != NULL);
	k_heap_lazy_init(heap);
	return sys_heap_aligned_alloc(&heap->heap, align, bytes);
}

__weak void k_heap_free(struct k_heap *heap, void *mem)
{
	__ASSERT_NO_MSG(heap != NULL);
	sys_heap_free(&heap->heap, mem);
}

__weak void *k_malloc(size_t size)
{
	return malloc(size);
}

__weak void *k_calloc(size_t n, size_t size)
{
	return calloc(n, size);
}

__weak void k_free(void *ptr)
{
	free(ptr);
}
