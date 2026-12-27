#pragma once
#include "kt/kt.h"
#include "boot/limine/include/limine.h"

void smp_init(void);
int smp_cpu_count(void);
int smp_current_cpu(void);
