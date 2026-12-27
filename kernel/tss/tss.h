#pragma once
#include "kt/kt.h"

/* TSS for user-mode transitions. */
struct Tss {
    vkt_u32 reserved0;
    vkt_u64 rsp0;
    vkt_u64 rsp1;
    vkt_u64 rsp2;
    vkt_u64 reserved1;
    vkt_u64 ist[7];
    vkt_u64 reserved2;
    vkt_u16 reserved3;
    vkt_u16 iomap_base;
} __attribute__((packed));

void tss_init(void);
void tss_set_rsp0(vkt_u64 rsp0);
