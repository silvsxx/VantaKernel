#pragma once
#include "kt/kt.h"
#include "kt/spinlock.h"

#define MAX_TASKS 64

typedef enum { TASK_READY, TASK_RUNNING, TASK_BLOCKED, TASK_TERMINATED } TaskState;

struct TaskContext {
    vkt_u64 r15, r14, r13, r12, r11, r10, r9, r8;
    vkt_u64 rbp, rbx, rax;
    vkt_u64 rip;
    vkt_u64 cs, rflags, rsp, ss;
};

struct Task {
    vkt_u64 id;
    TaskState state;
    vkt_u64* stack_base;
    vkt_u64 stack_size;
    TaskContext context;
    vkt_u64 priority;
    vkt_u64 time_slice;
};

void scheduler_init(void);
int task_create(void (*entry)(void), vkt_u64 stack_size);
void task_exit(void);
void schedule(void);
extern "C" void context_switch(TaskContext* prev, TaskContext* next);
Task* current_task(void);
vkt_u64 task_count(void);
