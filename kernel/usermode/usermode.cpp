#include "kernel/usermode/usermode.h"
#include "kt/kt.h"

void usermode_init(void) { }

void usermode_enter(vkt_u64 entry, vkt_u64 user_stack) {
    /* Set up iretq frame for ring 3. */
    __asm__ volatile(
        "mov $0x23, %%ax\n"   /* user data selector */
        "mov %%ax, %%ds\n"
        "mov %%ax, %%es\n"
        "mov %%ax, %%fs\n"
        "mov %%ax, %%gs\n"
        "pushq $0x23\n"        /* SS */
        "pushq %0\n"           /* RSP */
        "pushfq\n"
        "popq %%rax\n"
        "orq $0x200, %%rax\n"  /* enable interrupts */
        "pushq %%rax\n"        /* RFLAGS */
        "pushq $0x1B\n"        /* CS (user code) */
        "pushq %1\n"           /* RIP */
        "iretq\n"
        :
        : "r"(user_stack), "r"(entry)
        : "rax", "memory");
}
