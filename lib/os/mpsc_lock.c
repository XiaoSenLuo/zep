/*
 * Copyright (c) 2021 Nordic Semiconductor
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include <zep/sys/mpsc_pbuf.h>
#include <zep/sys/util.h>

/* Weak no-op critical section hooks. Sufficient when all producers and the
 * consumer of a given buffer run in contexts that cannot preempt each other.
 * Provide strong definitions to serialize preempting producers, e.g.:
 *
 *	void mpsc_pbuf_lock(struct mpsc_pbuf_buffer *buffer)
 *	{
 *		__disable_irq();     / * Cortex-M: PRIMASK * /
 *	}
 *
 *	void mpsc_pbuf_unlock(struct mpsc_pbuf_buffer *buffer)
 *	{
 *		__enable_irq();
 *	}
 */
__weak void mpsc_pbuf_lock(struct mpsc_pbuf_buffer *buffer)
{
	ARG_UNUSED(buffer);
}

__weak void mpsc_pbuf_unlock(struct mpsc_pbuf_buffer *buffer)
{
	ARG_UNUSED(buffer);
}
