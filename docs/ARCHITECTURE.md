# Architecture

VantaKernel 5.0.0 is a freestanding x86-64 kernel with a modular monolithic design.

- C++23: kernel core, CPU, interrupts, scheduler, process, synchronization, syscall, IPC, drivers, VFS, networking (planned).
- Rust 2024 (`#![no_std]`): authoritative memory management subsystem (physical frames, virtual memory, heap, protection, FFI).
- x86-64 assembly: entry, context switch, interrupt stubs.

Bootloader: VBoot (Limine 12.x). Firmware target: UEFI. Testing: QEMU.

## Status (5.0.0)

Implemented: build infrastructure, kernel entry, early serial logging, freestanding runtime, GDT/IDT placeholders (minimal), Rust memory subsystem (physical allocator, heap bump allocator, C ABI), Limine protocol requests section.

Planned: full page tables, HHDM, CPU detection, APIC, SMP, scheduler, processes, IPC, syscalls, filesystems, networking.
