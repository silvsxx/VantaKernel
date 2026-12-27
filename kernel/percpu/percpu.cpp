#include "kernel/percpu/percpu.h"
#include "kt/kt.h"

static PerCpu bsp;

PerCpu* percpu_get(void) { return &bsp; }

void percpu_init(void) {
    bsp.cpu_id = 0;
    bsp.current_task = 0;
    bsp.current_thread = 0;
    bsp.kernel_stack_top = 0x100000;
    bsp.user_stack_top = 0;
    bsp.tss = 0;
}
