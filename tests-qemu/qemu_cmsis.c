/*
 * Minimal Cortex-M startup for the QEMU test images (mps2-an386).
 */

#include <stdint.h>

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;
extern int main(void);

void Reset_Handler(void)
{
	uint32_t *src = &_sidata;
	uint32_t *dst = &_sdata;

	while (dst < &_edata) {
		*dst++ = *src++;
	}
	dst = &_sbss;
	while (dst < &_ebss) {
		*dst++ = 0;
	}

	(void)main();

	/* semihost exit with success if main returns. */
	extern void qemu_exit(int code);

	qemu_exit(0);
	for (;;) {
	}
}

void Default_Handler(void)
{
	extern void qemu_exit(int code);

	qemu_exit(2);
	for (;;) {
	}
}

void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));

typedef void (*isr_handler_t)(void);

__attribute__((section(".vectors"), used))
const isr_handler_t vector_table[] = {
	(isr_handler_t)&_estack, /* initial MSP: top of RAM */
	Reset_Handler,
	Default_Handler, /* NMI */
	Default_Handler, /* HardFault */
	Default_Handler, /* MemManage */
	Default_Handler, /* BusFault */
	Default_Handler, /* UsageFault */
	0, 0, 0, 0,
	SVC_Handler,	   /* SVCall */
	Default_Handler, /* DebugMonitor */
	0,
	PendSV_Handler,
	SysTick_Handler,
};
