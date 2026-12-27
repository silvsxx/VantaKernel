#include "kernel/syscall/syscall.h"
#include "kt/kt.h"

void syscall_msr_init(void) {
    /* STAR: kernel CS/SS in high 32, user in low (but we keep simple). */
    vkt_u64 star = (0x08ULL << 32) | (0x18ULL << 48);
    __asm__ volatile("wrmsr" : : "a"(star), "d"(star >> 32), "c"(0xC0000081));
    /* LSTAR: entry point. */
    vkt_u64 lstar = (vkt_u64)syscall_entry;
    __asm__ volatile("wrmsr" : : "a"(lstar), "d"(lstar >> 32), "c"(0xC0000082));
    /* SFMASK: clear IF. */
    vkt_u64 sfmask = 0x200;
    __asm__ volatile("wrmsr" : : "a"(sfmask), "d"(sfmask >> 32), "c"(0xC0000084));
    /* Enable SCE in EFER. */
    vkt_u64 efer;
    __asm__ volatile("rdmsr" : "=a"(efer) : "c"(0xC0000080) : "rdx");
    efer |= 1;
    __asm__ volatile("wrmsr" : : "a"(efer), "d"(efer >> 32), "c"(0xC0000080));
}
