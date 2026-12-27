#include "kernel/smp/smp.h"
#include "kt/kt.h"
#include "boot/limine/include/limine.h"

extern volatile struct limine_mp_request mp_request;

static int cpu_count = 1;

void smp_init(void) {
    if (mp_request.response) {
        cpu_count = (int)mp_request.response->cpu_count;
        if (cpu_count < 1) cpu_count = 1;
    } else {
        cpu_count = 1;
    }
}

int smp_cpu_count(void) { return cpu_count; }
int smp_current_cpu(void) { return 0; }
