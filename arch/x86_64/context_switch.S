/* context_switch(prev: rdi, next: rsi) */
    .text
    .globl context_switch
context_switch:
    /* Save prev */
    movq %r15, 0(%rdi)
    movq %r14, 8(%rdi)
    movq %r13, 16(%rdi)
    movq %r12, 24(%rdi)
    movq %r11, 32(%rdi)
    movq %r10, 40(%rdi)
    movq %r9,  48(%rdi)
    movq %r8,  56(%rdi)
    movq %rbp, 64(%rdi)
    movq %rbx, 72(%rdi)
    movq %rax, 80(%rdi)
    movq (%rsp), %rax
    movq %rax, 88(%rdi)   /* rip */
    movq %rsp, 112(%rdi)  /* rsp */

    /* Restore next */
    movq 0(%rsi), %r15
    movq 8(%rsi), %r14
    movq 16(%rsi), %r13
    movq 24(%rsi), %r12
    movq 32(%rsi), %r11
    movq 40(%rsi), %r10
    movq 48(%rsi), %r9
    movq 56(%rsi), %r8
    movq 64(%rsi), %rbp
    movq 72(%rsi), %rbx
    movq 112(%rsi), %rsp  /* rsp */
    movq 88(%rsi), %rax   /* rip */
    pushq %rax
    movq 80(%rsi), %rax
    ret
