#include "kernel/security/security.h"
#include "kt/kt.h"

static vkt_u64 canary_value = 0x0000DEADBEEFCAFEULL;

void security_init(void) {
    /* Generate canary from TSC if available; fallback constant. */
    vkt_u32 a, b, c, d;
    __asm__ volatile("rdtsc" : "=a"(a), "=d"(d));
    canary_value = ((vkt_u64)a << 32) | d;
    if (canary_value == 0) canary_value = 0x0000DEADBEEFCAFEULL;
}

void security_enable_nx(void) {
    /* Set NXE bit in EFER (bit 11). */
    vkt_u64 efer;
    __asm__ volatile("rdmsr" : "=a"(efer) : "c"(0xC0000080) : "rdx");
    efer |= (1ULL << 11);
    __asm__ volatile("wrmsr" : : "a"(efer), "d"(efer >> 32), "c"(0xC0000080));
}

void security_enable_smep_smap(void) {
    /* CR4: SMEP (bit 20), SMAP (bit 21). */
    vkt_u64 cr4;
    __asm__ volatile("mov %%cr4, %0" : "=r"(cr4));
    cr4 |= (1ULL << 20) | (1ULL << 21);
    __asm__ volatile("mov %0, %%cr4" : : "r"(cr4));
}

vkt_u64 security_canary(void) { return canary_value; }

void security_check_canary(vkt_u64 canary) {
    if (canary != canary_value) {
        serial_write("STACK CANARY CORRUPTED\r\n");
        for (;;) __asm__ volatile("hlt");
    }
}
