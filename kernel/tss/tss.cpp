#include "kernel/tss/tss.h"
#include "kt/kt.h"

static Tss tss;

void tss_init(void) {
    for (int i = 0; i < (int)sizeof(tss); ++i) ((unsigned char*)&tss)[i] = 0;
    tss.iomap_base = sizeof(tss);
}

void tss_set_rsp0(vkt_u64 rsp0) { tss.rsp0 = rsp0; }
