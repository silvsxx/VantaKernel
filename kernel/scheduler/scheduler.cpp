#include "kernel/scheduler/scheduler.h"
#include "kt/kt.h"
#include "kt/spinlock.h"
#include "ffi/vanta_memory.h"

static Task tasks[MAX_TASKS];
static int task_total = 0;
static int current = -1;
static Spinlock sched_lock;

static vkt_u64 next_task_id = 1;

void scheduler_init(void) {
    spinlock_init(&sched_lock);
    for (int i = 0; i < MAX_TASKS; ++i) {
        tasks[i].state = TASK_TERMINATED;
        tasks[i].id = 0;
    }
    task_total = 0;
    current = -1;
}

int task_create(void (*entry)(void), vkt_u64 stack_size) {
    spinlock_acquire(&sched_lock);
    if (task_total >= MAX_TASKS) { spinlock_release(&sched_lock); return -1; }
    int slot = -1;
    for (int i = 0; i < MAX_TASKS; ++i) {
        if (tasks[i].state == TASK_TERMINATED) { slot = i; break; }
    }
    if (slot < 0) { spinlock_release(&sched_lock); return -1; }
    tasks[slot].id = next_task_id++;
    tasks[slot].state = TASK_READY;
    tasks[slot].stack_size = stack_size;
    tasks[slot].stack_base = (vkt_u64*)vanta_alloc(stack_size);
    if (!tasks[slot].stack_base) { tasks[slot].state = TASK_TERMINATED; spinlock_release(&sched_lock); return -1; }
    /* Set up initial context: stack top, entry point. */
    vkt_u64 stack_top = (vkt_u64)tasks[slot].stack_base + stack_size;
    stack_top &= ~0xFULL;
    tasks[slot].context.rsp = stack_top;
    tasks[slot].context.rip = (vkt_u64)entry;
    tasks[slot].context.rflags = 0x202; /* interrupts enabled */
    tasks[slot].context.cs = 0x08;
    tasks[slot].context.ss = 0x10;
    tasks[slot].priority = 1;
    tasks[slot].time_slice = 10;
    ++task_total;
    int id = (int)tasks[slot].id;
    spinlock_release(&sched_lock);
    return id;
}

void task_exit(void) {
    if (current >= 0 && current < MAX_TASKS) {
        tasks[current].state = TASK_TERMINATED;
        --task_total;
    }
    schedule();
}

Task* current_task(void) {
    if (current < 0 || current >= MAX_TASKS) return 0;
    return &tasks[current];
}

vkt_u64 task_count(void) { return (vkt_u64)task_total; }

/* Round-robin schedule (cooperative: caller yields). */
void schedule(void) {
    spinlock_acquire(&sched_lock);
    int start = (current < 0) ? 0 : (current + 1) % MAX_TASKS;
    int next = -1;
    for (int i = 0; i < MAX_TASKS; ++i) {
        int idx = (start + i) % MAX_TASKS;
        if (tasks[idx].state == TASK_READY || tasks[idx].state == TASK_RUNNING) {
            next = idx;
            break;
        }
    }
    if (next < 0) { spinlock_release(&sched_lock); return; }
    if (current >= 0 && tasks[current].state == TASK_RUNNING) {
        tasks[current].state = TASK_READY;
    }
    int prev_idx = current;
    current = next;
    tasks[current].state = TASK_RUNNING;
    spinlock_release(&sched_lock);
    if (prev_idx >= 0 && prev_idx != current) {
        context_switch(&tasks[prev_idx].context, &tasks[current].context);
    }
    /* Context switch would happen here via assembly (not wired in 0.2.0). */
}
