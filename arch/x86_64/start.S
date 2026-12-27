/*
 * x86-64 kernel entry point.
 *
 * The entry is reached with the stack pointer unspecified (the bootloader
 * may or may not have set one up). We load the stack top from the linker
 * script, align it, and call the C++ kernel entry point.
 */

    .text
    .globl _start
_start:
    xor  %rbp, %rbp
    mov  _stack_top(%rip), %rsp
    and  $-16, %rsp
    call kernel_main
1:
    hlt
    jmp 1b

