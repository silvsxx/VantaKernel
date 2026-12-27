#pragma once

#include "kt/kt.h"

namespace vanta { namespace cpu {

/* GDT entry (8 bytes). */
struct GdtEntry {
    vkt_u64 limit_low : 16;
    vkt_u64 base_low : 16;
    vkt_u64 base_mid : 8;
    vkt_u64 access : 8;
    vkt_u64 limit_high : 4;
    vkt_u64 flags : 4;
    vkt_u64 base_high : 8;
} __attribute__((packed));

struct GdtPointer {
    vkt_u16 limit;
    vkt_u64 base;
} __attribute__((packed));

void gdt_init(void);
void idt_init(void);

/* CPUID helpers. */
void cpuid(vkt_u32 leaf, vkt_u32 subleaf, vkt_u32* eax, vkt_u32* ebx, vkt_u32* ecx, vkt_u32* edx);

} } // namespace
