/* Minimal IDT stubs: each stub pushes vector number and error code, then
 * calls exception_handler, then iretq. Only a few vectors are wired for 0.0.2. */
    .text

.macro STUB_NOERR vec
    .globl isr\vec
isr\vec:
    pushq $0
    pushq $\vec
    jmp common_stub
.endm

.macro STUB_ERR vec
    .globl isr\vec
isr\vec:
    pushq $\vec
    jmp common_stub
.endm

common_stub:
    /* Save registers. */
    pushq %rax
    pushq %rbx
    pushq %rcx
    pushq %rdx
    pushq %rsi
    pushq %rdi
    pushq %rbp
    pushq %r8
    pushq %r9
    pushq %r10
    pushq %r11
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15

    movq 120(%rsp), %rdi  /* vector */
    movq 112(%rsp), %rsi  /* error code */
    call exception_handler

    /* Restore registers. */
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %r11
    popq %r10
    popq %r9
    popq %r8
    popq %rbp
    popq %rdi
    popq %rsi
    popq %rdx
    popq %rcx
    popq %rbx
    popq %rax

    addq $16, %rsp
    iretq

STUB_NOERR 0
STUB_NOERR 1
STUB_NOERR 2
STUB_NOERR 3
STUB_NOERR 4
STUB_NOERR 5
STUB_NOERR 6
STUB_NOERR 7
STUB_ERR   8
STUB_NOERR 9
STUB_ERR   10
STUB_ERR   11
STUB_ERR   12
STUB_ERR   13
STUB_ERR   14
STUB_NOERR 15
STUB_NOERR 16
STUB_ERR   17
STUB_NOERR 18
STUB_NOERR 19
STUB_NOERR 20
STUB_NOERR 21
STUB_NOERR 22
STUB_NOERR 23
STUB_NOERR 24
STUB_NOERR 25
STUB_NOERR 26
STUB_NOERR 27
STUB_NOERR 28
STUB_NOERR 29
STUB_ERR   30
STUB_NOERR 31

/* IRQ stubs (vectors 32..47). */
.macro IRQSTUB vec
    .globl irq\vec
irq\vec:
    pushq $0
    pushq $\vec
    jmp common_stub
.endm

IRQSTUB 32
IRQSTUB 33
IRQSTUB 34
IRQSTUB 35
IRQSTUB 36
IRQSTUB 37
IRQSTUB 38
IRQSTUB 39
IRQSTUB 40
IRQSTUB 41
IRQSTUB 42
IRQSTUB 43
IRQSTUB 44
IRQSTUB 45
IRQSTUB 46
IRQSTUB 47
