#include "kernel/syscall/syscall.h"
#include "kt/kt.h"
#include "kernel/vrmp/vrmp.h"

static syscall_handler_t handlers[256];

static vkt_u64 sys_read(vkt_u64 fd, vkt_u64 buf, vkt_u64 len, vkt_u64, vkt_u64) { (void)fd;(void)buf;(void)len; return len; }
static vkt_u64 sys_write(vkt_u64 fd, vkt_u64 buf, vkt_u64 len, vkt_u64, vkt_u64) { (void)fd;(void)buf; return len; }
static vkt_u64 sys_open(vkt_u64 path, vkt_u64 flags, vkt_u64, vkt_u64, vkt_u64) { (void)path;(void)flags; return 0; }
static vkt_u64 sys_close(vkt_u64 fd, vkt_u64, vkt_u64, vkt_u64, vkt_u64) { (void)fd; return 0; }
static vkt_u64 sys_fork(vkt_u64, vkt_u64, vkt_u64, vkt_u64, vkt_u64) { return 0; }
static vkt_u64 sys_exec(vkt_u64 path, vkt_u64, vkt_u64, vkt_u64, vkt_u64) { (void)path; return 0; }
static vkt_u64 sys_exit(vkt_u64 code, vkt_u64, vkt_u64, vkt_u64, vkt_u64) { return code; }
static vkt_u64 sys_yield(vkt_u64, vkt_u64, vkt_u64, vkt_u64, vkt_u64) { return 0; }
static vkt_u64 sys_mmap(vkt_u64 addr, vkt_u64 len, vkt_u64 prot, vkt_u64, vkt_u64) { (void)addr;(void)len;(void)prot; return addr; }
static vkt_u64 sys_munmap(vkt_u64 addr, vkt_u64 len, vkt_u64, vkt_u64, vkt_u64) { (void)addr;(void)len; return 0; }

static vkt_u64 sys_vrmp_protect(vkt_u64 base, vkt_u64 size, vkt_u64 perms, vkt_u64, vkt_u64) { return vrmp_protect(base, size, (vkt_u32)perms); }
static vkt_u64 sys_vrmp_check(vkt_u64 addr, vkt_u64 access, vkt_u64, vkt_u64, vkt_u64) { return vrmp_check(addr, (vkt_u32)access); }
static vkt_u64 sys_vrmp_guard(vkt_u64 base, vkt_u64 size, vkt_u64, vkt_u64, vkt_u64) { return vrmp_guard(base, size); }

void syscall_init(void) {
    for (int i = 0; i < 256; ++i) handlers[i] = 0;
    handlers[SYS_READ] = sys_read;
    handlers[SYS_WRITE] = sys_write;
    handlers[SYS_OPEN] = sys_open;
    handlers[SYS_CLOSE] = sys_close;
    handlers[SYS_FORK] = sys_fork;
    handlers[SYS_EXEC] = sys_exec;
    handlers[SYS_EXIT] = sys_exit;
    handlers[SYS_YIELD] = sys_yield;
    handlers[SYS_MMAP] = sys_mmap;
    handlers[SYS_MUNMAP] = sys_munmap;
    handlers[SYS_VRMP_PROTECT] = sys_vrmp_protect;
    handlers[SYS_VRMP_CHECK] = sys_vrmp_check;
    handlers[SYS_VRMP_GUARD] = sys_vrmp_guard;
}

vkt_u64 syscall_dispatch(vkt_u64 num, vkt_u64 a1, vkt_u64 a2, vkt_u64 a3, vkt_u64 a4, vkt_u64 a5) {
    if (num >= 256 || !handlers[num]) return (vkt_u64)-1;
    return handlers[num](a1, a2, a3, a4, a5);
}

void syscall_entry(void) { }
