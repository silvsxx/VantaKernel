#include "kernel/syscall/syscall.h"
#include "kt/kt.h"

static syscall_handler_t handlers[256];

static vkt_u64 sys_write(vkt_u64 fd, vkt_u64 buf, vkt_u64 len, vkt_u64, vkt_u64) {
    (void)fd; (void)buf; (void)len;
    return len;
}
static vkt_u64 sys_exit(vkt_u64 code, vkt_u64, vkt_u64, vkt_u64, vkt_u64) {
    return code;
}
static vkt_u64 sys_yield(vkt_u64, vkt_u64, vkt_u64, vkt_u64, vkt_u64) {
    return 0;
}

void syscall_init(void) {
    for (int i = 0; i < 256; ++i) handlers[i] = 0;
    handlers[SYS_WRITE] = sys_write;
    handlers[SYS_EXIT] = sys_exit;
    handlers[SYS_YIELD] = sys_yield;
}

vkt_u64 syscall_dispatch(vkt_u64 num, vkt_u64 a1, vkt_u64 a2, vkt_u64 a3, vkt_u64 a4, vkt_u64 a5) {
    if (num >= 256 || !handlers[num]) return (vkt_u64)-1;
    return handlers[num](a1, a2, a3, a4, a5);
}
