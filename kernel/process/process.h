#pragma once
#include "kt/kt.h"

#define MAX_PROCESSES 16

struct Process {
    vkt_u64 pid;
    vkt_u64* page_table_root;
    vkt_u64 heap_base;
    vkt_u64 heap_top;
};

void process_init(void);
int process_create(void);
void process_destroy(vkt_u64 pid);
