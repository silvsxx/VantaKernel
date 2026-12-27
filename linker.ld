# VantaKernel linker script for the freestanding x86-64 kernel.
#
# The kernel image is linked at identity-mapped low addresses (0x1000) so that
# it can be loaded by a Limine-compatible bootloader (which maps the image
# and provides identity mapping for the first 4 GiB) or by QEMU's multiboot
# kernel loader.

OUTPUT_FORMAT(elf64-x86-64)
ENTRY(_start)

SECTIONS
{
  /* Kernel image starts at 0x1000 (the first identity-mapped page). */
  . = 0x1000;

  /* Bounds of the loaded kernel image; used to reserve image pages from the
   * physical frame allocator. */
  _kernel_image_start = .;

  .text : ALIGN(16)
  {
    *(.text .text.*)
  }

  .rodata : ALIGN(16)
  {
    *(.rodata .rodata.*)
  }

  .data : ALIGN(16)
  {
    *(.data .data.*)
  }

  .bss : ALIGN(16)
  {
    *(.bss .bss.*)
    *(COMMON)
  }

  _kernel_image_end = .;

  /* Stack top used by the entry code when no bootloader stack is provided. */
  _stack_top = 0x100000;

  /DISCARD/ :
  {
    *(.comment)
    *(.note*)
    *(.eh_frame*)
    *(.gcc_except*)
    *(.rust_debug*)
  }
}
