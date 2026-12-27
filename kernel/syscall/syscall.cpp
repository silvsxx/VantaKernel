#include "kernel/syscall/syscall.h"
#include "kt/kt.h"
#include "kernel/vrmp/vrmp.h"

static syscall_handler_t handlers[256];
static vkt_u64 current_pid = 1;
static vkt_u64 current_ppid = 0;
static vkt_u64 current_uid = 0;
static vkt_u64 current_gid = 0;
static vkt_u64 brk_base = 0x40000000ULL;
static vkt_u64 brk_top = 0x40000000ULL;

#define H(name) static vkt_u64 name(vkt_u64 a1,vkt_u64 a2,vkt_u64 a3,vkt_u64 a4,vkt_u64 a5)

H(sys_read){(void)a1;(void)a2;(void)a3;(void)a4;(void)a5;return a3;}
H(sys_write){(void)a1;(void)a2;return a3;}
H(sys_open){(void)a1;(void)a2;return 0;}
H(sys_close){(void)a1;return 0;}
H(sys_fork){return 0;}
H(sys_exec){(void)a1;return 0;}
H(sys_exit){return a1;}
H(sys_yield){return 0;}
H(sys_mmap){(void)a2;(void)a3;return a1?a1:0x50000000ULL;}
H(sys_munmap){(void)a1;(void)a2;return 0;}
H(sys_vrmp_protect){return vrmp_protect(a1,a2,(vkt_u32)a3);}
H(sys_vrmp_check){return vrmp_check(a1,(vkt_u32)a2);}
H(sys_vrmp_guard){return vrmp_guard(a1,a2);}
H(sys_getpid){return current_pid;}
H(sys_getppid){return current_ppid;}
H(sys_sleep){for(vkt_u64 i=0;i<a1*100000;++i)__asm__ volatile("pause");return 0;}
H(sys_time){vkt_u32 x,y;__asm__ volatile("rdtsc":"=a"(x),"=d"(y));return ((vkt_u64)y<<32)|x;}
H(sys_brk){if(a1==0)return brk_top;if(a1>=brk_base && a1<brk_base+0x1000000){brk_top=a1;return a1;}return brk_top;}
H(sys_sbrk){vkt_u64 o=brk_top;brk_top+=a1;return o;}
H(sys_stat){(void)a1;(void)a2;return 0;}
H(sys_fstat){(void)a1;(void)a2;return 0;}
H(sys_lseek){(void)a1;return a2;}
H(sys_dup){return a1;}
H(sys_dup2){return a2?a2:a1;}
H(sys_pipe){if(a1){((int*)a1)[0]=3;((int*)a1)[1]=4;}return 0;}
H(sys_wait){return 0;}
H(sys_kill){return 0;}
H(sys_signal){return 0;}
H(sys_chmod){return 0;}
H(sys_chown){return 0;}
H(sys_mkdir){return 0;}
H(sys_rmdir){return 0;}
H(sys_unlink){return 0;}
H(sys_getcwd){if(a1 && a2>0){((char*)a1)[0]='/';((char*)a1)[1]=0;}return a1;}
H(sys_chdir){return 0;}
H(sys_getuid){return current_uid;}
H(sys_setuid){current_uid=a1;return 0;}
H(sys_getgid){return current_gid;}
H(sys_setgid){current_gid=a1;return 0;}
H(sys_alarm){return 0;}
H(sys_pause){for(;;)__asm__ volatile("hlt");return 0;}
H(sys_nanosleep){return 0;}
H(sys_gettime){return 0;}
H(sys_settimer){return 0;}
H(sys_mprotect){return 0;}
H(sys_mlock){return 0;}
H(sys_munlock){return 0;}
H(sys_fsync){return 0;}
H(sys_ftruncate){return 0;}
H(sys_rename){return 0;}
H(sys_link){return 0;}
H(sys_symlink){return 0;}
H(sys_readlink){return 0;}
H(sys_ioctl){return 0;}
H(sys_fcntl){return 0;}
H(sys_poll){return 0;}
H(sys_select){return 0;}
H(sys_socket){return 0;}
H(sys_bind){return 0;}
H(sys_listen){return 0;}
H(sys_accept){return 0;}
H(sys_connect){return 0;}
H(sys_send){return a3;}
H(sys_recv){return a3;}
H(sys_shutdown){return 0;}
H(sys_getsockname){return 0;}
H(sys_getpeername){return 0;}
H(sys_setsockopt){return 0;}
H(sys_getsockopt){return 0;}

void syscall_init(void) {
    for (int i = 0; i < 256; ++i) handlers[i] = 0;
    handlers[SYS_READ]=sys_read; handlers[SYS_WRITE]=sys_write; handlers[SYS_OPEN]=sys_open;
    handlers[SYS_CLOSE]=sys_close; handlers[SYS_FORK]=sys_fork; handlers[SYS_EXEC]=sys_exec;
    handlers[SYS_EXIT]=sys_exit; handlers[SYS_YIELD]=sys_yield; handlers[SYS_MMAP]=sys_mmap;
    handlers[SYS_MUNMAP]=sys_munmap; handlers[SYS_VRMP_PROTECT]=sys_vrmp_protect;
    handlers[SYS_VRMP_CHECK]=sys_vrmp_check; handlers[SYS_VRMP_GUARD]=sys_vrmp_guard;
    handlers[SYS_GETPID]=sys_getpid; handlers[SYS_GETPPID]=sys_getppid; handlers[SYS_SLEEP]=sys_sleep;
    handlers[SYS_TIME]=sys_time; handlers[SYS_BRK]=sys_brk; handlers[SYS_SBRK]=sys_sbrk;
    handlers[SYS_STAT]=sys_stat; handlers[SYS_FSTAT]=sys_fstat; handlers[SYS_LSEEK]=sys_lseek;
    handlers[SYS_DUP]=sys_dup; handlers[SYS_DUP2]=sys_dup2; handlers[SYS_PIPE]=sys_pipe;
    handlers[SYS_WAIT]=sys_wait; handlers[SYS_KILL]=sys_kill; handlers[SYS_SIGNAL]=sys_signal;
    handlers[SYS_CHMOD]=sys_chmod; handlers[SYS_CHOWN]=sys_chown; handlers[SYS_MKDIR]=sys_mkdir;
    handlers[SYS_RMDIR]=sys_rmdir; handlers[SYS_UNLINK]=sys_unlink; handlers[SYS_GETCWD]=sys_getcwd;
    handlers[SYS_CHDIR]=sys_chdir; handlers[SYS_GETUID]=sys_getuid; handlers[SYS_SETUID]=sys_setuid;
    handlers[SYS_GETGID]=sys_getgid; handlers[SYS_SETGID]=sys_setgid; handlers[SYS_ALARM]=sys_alarm;
    handlers[SYS_PAUSE]=sys_pause; handlers[SYS_NANOSLEEP]=sys_nanosleep; handlers[SYS_GETTIME]=sys_gettime;
    handlers[SYS_SETTIMER]=sys_settimer; handlers[SYS_MPROTECT]=sys_mprotect; handlers[SYS_MLOCK]=sys_mlock;
    handlers[SYS_MUNLOCK]=sys_munlock; handlers[SYS_FSYNC]=sys_fsync; handlers[SYS_FTRUNCATE]=sys_ftruncate;
    handlers[SYS_RENAME]=sys_rename; handlers[SYS_LINK]=sys_link; handlers[SYS_SYMLINK]=sys_symlink;
    handlers[SYS_READLINK]=sys_readlink; handlers[SYS_IOCTL]=sys_ioctl; handlers[SYS_FCNTL]=sys_fcntl;
    handlers[SYS_POLL]=sys_poll; handlers[SYS_SELECT]=sys_select; handlers[SYS_SOCKET]=sys_socket;
    handlers[SYS_BIND]=sys_bind; handlers[SYS_LISTEN]=sys_listen; handlers[SYS_ACCEPT]=sys_accept;
    handlers[SYS_CONNECT]=sys_connect; handlers[SYS_SEND]=sys_send; handlers[SYS_RECV]=sys_recv;
    handlers[SYS_SHUTDOWN]=sys_shutdown; handlers[SYS_GETSOCKNAME]=sys_getsockname;
    handlers[SYS_GETPEERNAME]=sys_getpeername; handlers[SYS_SETSOCKOPT]=sys_setsockopt;
    handlers[SYS_GETSOCKOPT]=sys_getsockopt;
}

vkt_u64 syscall_dispatch(vkt_u64 num, vkt_u64 a1, vkt_u64 a2, vkt_u64 a3, vkt_u64 a4, vkt_u64 a5) {
    if (num >= 256 || !handlers[num]) return (vkt_u64)-1;
    return handlers[num](a1, a2, a3, a4, a5);
}

void syscall_entry(void) { }
void syscall_msr_init(void) {
    vkt_u64 star = (0x08ULL << 32) | (0x18ULL << 48);
    __asm__ volatile("wrmsr" : : "a"(star), "d"(star >> 32), "c"(0xC0000081));
    vkt_u64 lstar = (vkt_u64)syscall_entry;
    __asm__ volatile("wrmsr" : : "a"(lstar), "d"(lstar >> 32), "c"(0xC0000082));
    vkt_u64 sfmask = 0x200;
    __asm__ volatile("wrmsr" : : "a"(sfmask), "d"(sfmask >> 32), "c"(0xC0000084));
    vkt_u64 efer;
    __asm__ volatile("rdmsr" : "=a"(efer) : "c"(0xC0000080) : "rdx");
    efer |= 1;
    __asm__ volatile("wrmsr" : : "a"(efer), "d"(efer >> 32), "c"(0xC0000080));
}
