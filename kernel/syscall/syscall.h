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
#define SYS_GETPID       13
#define SYS_GETPPID      14
#define SYS_SLEEP        15
#define SYS_TIME         16
#define SYS_BRK          17
#define SYS_SBRK         18
#define SYS_STAT         19
#define SYS_FSTAT        20
#define SYS_LSEEK        21
#define SYS_DUP          22
#define SYS_DUP2         23
#define SYS_PIPE         24
#define SYS_WAIT         25
#define SYS_KILL         26
#define SYS_SIGNAL       27
#define SYS_CHMOD        28
#define SYS_CHOWN        29
#define SYS_MKDIR        30
#define SYS_RMDIR        31
#define SYS_UNLINK       32
#define SYS_GETCWD       33
#define SYS_CHDIR        34
#define SYS_GETUID       35
#define SYS_SETUID       36
#define SYS_GETGID       37
#define SYS_SETGID       38
#define SYS_ALARM        39
#define SYS_PAUSE        40
#define SYS_NANOSLEEP    41
#define SYS_GETTIME      42
#define SYS_SETTIMER     43
#define SYS_MPROTECT     44
#define SYS_MLOCK        45
#define SYS_MUNLOCK      46
#define SYS_FSYNC        47
#define SYS_FTRUNCATE    48
#define SYS_RENAME       49
#define SYS_LINK         50
#define SYS_SYMLINK      51
#define SYS_READLINK     52
#define SYS_IOCTL        53
#define SYS_FCNTL        54
#define SYS_POLL         55
#define SYS_SELECT       56
#define SYS_SOCKET       57
#define SYS_BIND         58
#define SYS_LISTEN       59
#define SYS_ACCEPT       60
#define SYS_CONNECT      61
#define SYS_SEND         62
#define SYS_RECV         63
#define SYS_SHUTDOWN     64
#define SYS_GETSOCKNAME  65
#define SYS_GETPEERNAME  66
#define SYS_SETSOCKOPT   67
#define SYS_GETSOCKOPT   68

typedef vkt_u64 (*syscall_handler_t)(vkt_u64, vkt_u64, vkt_u64, vkt_u64, vkt_u64);

void syscall_init(void);
vkt_u64 syscall_dispatch(vkt_u64 num, vkt_u64 a1, vkt_u64 a2, vkt_u64 a3, vkt_u64 a4, vkt_u64 a5);
void syscall_entry(void);
void syscall_msr_init(void); /* assembly entry point */
