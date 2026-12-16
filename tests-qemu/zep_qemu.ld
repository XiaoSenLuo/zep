/*
 * Linker script for the zep QEMU tests (Cortex-M4, mps2-an386).
 *
 * This file doubles as the TEMPLATE for applications integrating zep
 * logging/shell: it consumes the generated iterable-section fragments
 * via GNU ld's INCLUDE directive. The fragments are produced from
 * linker/zep_iterable_{rom,ram}.ld.in by the zep build (gcc -E) and
 * land in <build>/linker/; the link adds -L<build>/linker so INCLUDE
 * can find them.
 */

ENTRY(Reset_Handler)

MEMORY
{
	FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 4M
	RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 4M
}

SECTIONS
{
	.text :
	{
		. = ALIGN(4);
		KEEP(*(.vectors .vectors.*))
		*(.text .text.*)
		*(.rodata .rodata.*)

		/* zep logging/shell ROM iterable sections (generated). */
		INCLUDE zep_iterable_rom.ld

		. = ALIGN(4);
	} > FLASH

	/* rodata bounds for CBPRINTF_PACKAGE_CONVERT_PTR_CHECK
	 * (enabled via -DZEP_LINKER_RODATA_BOUNDS). */
	__rodata_region_start = ORIGIN(FLASH);
	__rodata_region_end = ORIGIN(FLASH) + LENGTH(FLASH);

	.ARM.exidx :
	{
		*(.ARM.exidx*)
	} > FLASH

	.data :
	{
		. = ALIGN(8);
		_sdata = .;
		*(.data .data.*)

		/* zep logging RAM iterable sections (generated): dynamic
		 * filters and message buffers mutated at runtime. */
		INCLUDE zep_iterable_ram.ld

		. = ALIGN(8);
		_edata = .;
	} > RAM AT > FLASH

	.bss (NOLOAD) :
	{
		. = ALIGN(8);
		_sbss = .;
		*(.bss .bss.* COMMON)
		. = ALIGN(8);
		_ebss = .;
	} > RAM

	_noinit (NOLOAD) :
	{
		*(.noinit .noinit.*)
	} > RAM

	_end = .;
	_sidata = LOADADDR(.data);
	_estack = ORIGIN(RAM) + LENGTH(RAM);

	/DISCARD/ :
	{
		*(.comment*)
		*(.note*)
	}
}
