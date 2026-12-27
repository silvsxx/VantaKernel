#include "kernel/power/power.h"
#include "kt/kt.h"

void power_init(void) { }

void power_reboot(void) {
    /* 8042 keyboard controller reset. */
    __asm__ volatile("outb %0, $0x64" : : "a"((unsigned char)0xFE));
    for (;;) __asm__ volatile("hlt");
}

void power_shutdown(void) {
    /* ACPI shutdown not implemented; halt. */
    for (;;) __asm__ volatile("hlt");
}
