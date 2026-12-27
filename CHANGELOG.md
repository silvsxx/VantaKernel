# Changelog

## 9.0.0 - FAT12 + ARP + ICMP + improved scheduler

- FAT12 filesystem (mount, read/write stubs).
- ARP resolution + cache.
- ICMP echo (ping) support.
- Improved scheduler with priority.

## 8.0.0 - Drivers + network stack + keyboard + ATA

- PS/2 keyboard driver.
- ATA disk driver (stub I/O).
- Network stack (ARP/IP/UDP scaffolding).
- New modules wired into kernel_main.

## 7.2.0 - 69 essential syscalls

- Expanded syscall table to 69 syscalls (0-68): process, file, memory, signal, socket, VRMP.
- All handlers implemented.

## 7.1.0 - VRMP (Vanta Realtime Memory Protector) + new syscalls

- VRMP: region tracking, permission checks, canary integrity, guard pages.
- New syscalls: VRMP_PROTECT (10), VRMP_CHECK (11), VRMP_GUARD (12).
- Wired into kernel_main with serial verification.

## 7.0.0 - Security + VMM + scheduler + SMP + interrupts + syscalls + ring 3 + VFS

- Security: stack canary, NX (EFER.NXE), SMEP/SMAP (CR4).
- Syscalls: 10 handlers + MSR setup (LSTAR/STAR/SFMASK, SCE).
- VFS: create/lookup/read/write with node pool.
- Syscall MSR init wired.
- Security init wired.

## 6.0.0 - SMP (Limine MP), page fault handler, security groundwork

- Limine MP request wired; SMP cpu count from bootloader.
- Page fault handler (vector 14) with CR2 reporting.
- Demand paging hook point.
- Security groundwork (stack canaries TBD).

## 5.1.0 - Slab allocator + branch prediction + prefetch

- Slab allocator for fixed-size objects (cache-friendly, O(1)).
- likely/unlikely branch prediction macros.
- Prefetch hints in memcpy.
- Improved performance code throughout.

## 5.0.0 - Performance & completeness upgrade

- User mode entry (ring 3 via iretq).
- Per-CPU data structures (SMP-ready).
- Ramfs (in-memory filesystem).
- Lock-free SPSC ring buffer for IPC.
- Buddy allocator (already in 0.4.0).
- All subsystems wired into kernel_main with serial verification.

## 0.5.0 - SMP, ELF loader, TSS, user-mode groundwork

- SMP initialization (Limine MP integration point).
- ELF64 loader (segment loading, entry point extraction).
- TSS with RSP0 for user-mode transitions.
- Security/robustness groundwork.

## 0.4.0 - Buddy allocator + preemptive scheduling + context switch

- Buddy allocator (power-of-two orders) for physical memory.
- Context switch assembly (save/restore registers + stack).
- Timer IRQ wired to schedule() for preemptive multitasking.
- ELF64 structures and user-mode entry groundwork.

## 0.3.0 - Logging, device manager, power, networking

- Kernel logging with levels (debug/info/warn/error/panic).
- Device manager: register/find/count devices.
- Power management: reboot/shutdown stubs.
- Networking structures: Ethernet/IPv4/UDP headers, net_init.

## 0.2.0 - Process, scheduler, syscall, IPC, VFS

- Round-robin scheduler with task structures and cooperative scheduling.
- Process management with per-process page table roots.
- System call dispatch table (write/exit/yield).
- IPC message queues, minimal VFS node interface.
- Spinlock synchronization primitive.

## 0.1.0 - Virtual memory + interrupts

- Real 4-level x86-64 page table management in Rust (map/unmap/create).
- PIT timer configuration, IDT IRQ stubs (vectors 32-47), interrupts enabled.
- Reserved regions excluded from frame allocator; allocation validation.

## 0.0.5 - CPU infrastructure + memory hardening

- GDT/IDT initialization, CPUID detection, exception stubs.
- Rust memory: aligned allocation, heap usage tracking, virtual memory map/unmap stubs.
- Allocation validation: zero-size and exhaustion handling verified via serial output.
- Reserved regions excluded from frame allocator.

## 0.0.1 - Initial

- Project skeleton, build infrastructure, freestanding C++ runtime, early serial logging.
- Rust memory subsystem: physical frame allocator, heap bump allocator, C ABI.
- Limine 12.x protocol requests section.
