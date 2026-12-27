#pragma once
#include "kt/kt.h"

#define SYS_WRITE 1
#define SYS_EXIT  2
#define SYS_YIELD 3

typedef vkt_u64 (*syscall_handler_t)(vkt_u64, vkt_u64, vkt_u64, vkt_u64, vkt_u64);

void syscall_init(void);
vkt_u64 syscall_dispatch(vkt_u64 num, vkt_u64 a1, vkt_u64 a2, vkt_u64 a3, vkt_u64 a4, vkt_u64 a5);
