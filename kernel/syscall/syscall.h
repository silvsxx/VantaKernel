#pragma once
#include "kt/kt.h"

#define SYS_READ    0
#define SYS_WRITE   1
#define SYS_OPEN    2
#define SYS_CLOSE   3
#define SYS_FORK    4
#define SYS_EXEC    5
#define SYS_EXIT    6
#define SYS_YIELD   7
#define SYS_MMAP    8
#define SYS_MUNMAP  9
#define SYS_VRMP_PROTECT 10
#define SYS_VRMP_CHECK   11
#define SYS_VRMP_GUARD   12

typedef vkt_u64 (*syscall_handler_t)(vkt_u64, vkt_u64, vkt_u64, vkt_u64, vkt_u64);

void syscall_init(void);
vkt_u64 syscall_dispatch(vkt_u64 num, vkt_u64 a1, vkt_u64 a2, vkt_u64 a3, vkt_u64 a4, vkt_u64 a5);
void syscall_entry(void);
void syscall_msr_init(void); /* assembly entry point */
