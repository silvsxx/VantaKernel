#pragma once
#include "kt/kt.h"

/* Per-CPU data (single CPU in 5.0.0, SMP-ready structure). */
struct PerCpu {
    vkt_u64 cpu_id;
    vkt_u64* current_task;
    vkt_u64* current_thread;
    vkt_u64 kernel_stack_top;
    vkt_u64 user_stack_top;
    vkt_u64* tss;
};

PerCpu* percpu_get(void);
void percpu_init(void);
