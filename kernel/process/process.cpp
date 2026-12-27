#include "kernel/process/process.h"
#include "kt/kt.h"
#include "ffi/vanta_memory.h"

static Process processes[MAX_PROCESSES];
static int process_total = 0;
static vkt_u64 next_pid = 1;

void process_init(void) {
    for (int i = 0; i < MAX_PROCESSES; ++i) processes[i].pid = 0;
    process_total = 0;
}

int process_create(void) {
    for (int i = 0; i < MAX_PROCESSES; ++i) {
        if (processes[i].pid == 0) {
            processes[i].pid = next_pid++;
            processes[i].page_table_root = (vkt_u64*)vanta_page_table_create();
            processes[i].heap_base = 0;
            processes[i].heap_top = 0;
            ++process_total;
            return (int)processes[i].pid;
        }
    }
    return -1;
}

void process_destroy(vkt_u64 pid) {
    for (int i = 0; i < MAX_PROCESSES; ++i) {
        if (processes[i].pid == pid) {
            processes[i].pid = 0;
            --process_total;
            return;
        }
    }
}
