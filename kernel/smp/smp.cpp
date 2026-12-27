#include "kernel/smp/smp.h"
#include "kt/kt.h"

static int cpu_count = 1;

void smp_init(void) {
    /* Limine MP request would be queried here; for 0.5.0 we assume BSP only
       until the Limine MP response is wired. */
    cpu_count = 1;
}

int smp_cpu_count(void) { return cpu_count; }
int smp_current_cpu(void) { return 0; }
