# VantaKernel

VantaKernel is a freestanding x86-64 kernel written in C++23 (kernel core, CPU,
interrupt, scheduler, process, synchronization, syscall, IPC and driver layers)
with a Rust 2024 (`#![no_std]`) memory management subsystem (physical memory,
virtual memory, page tables, kernel heap and the C ABI allocation interface).

The bootloader integration target is VBoot, which is based on Limine 12.x.
The initial firmware target is UEFI; the produced artifact is a freestanding
ELF64 executable that can be loaded by a Limine-compatible bootloader.

## Status

This is version 0.4.0 — initial development. The following is implemented and
buildable in this workspace:

- Project skeleton, reproducible build scripts (CMake + shell driver),
  linker script and ELF64 output.
- Kernel entry (`arch/x86_64/start.S`), freestanding C++ runtime
  (`memset`/`memcpy`/`memmove`/`memcmp`, panic handling).
- Early serial logging (COM1) and a minimal GDT/IDT with exception stubs.
- Rust memory subsystem: boot memory map parsing, physical frame allocator,
  physical allocation/release, a minimal kernel heap, virtual memory
  abstraction (identity mapping of physical memory), and the validated C ABI
  allocation interfaces used by C++.

Planned (not implemented in 0.4.0): full page-table management, higher-half
direct mapping, CPU detection/APIC, SMP, scheduler, processes, IPC, syscalls,
filesystems and networking.

## Requirements

- clang (LLVM 15+)
- clang++
- ld.lld or lld
- rustc/cargo (Rust 1.85+ for edition 2024, or newer)
- CMake 3.16+
- QEMU (for boot testing; not needed to build)

The build must not assume any absolute paths. Tool locations are discovered
from `PATH` or from the MSYS2/LLVM installation directories.

## Building

```sh
./scripts/build.sh
```

The build produces `build/vantakernel.elf` (ELF64, freestanding).

A CMake project is also provided:

```sh
cmake -S . -B build
cmake --build build
```

The CMake project validates the toolchain and drives the same build script.

## Testing

Boot testing requires QEMU and a Limine-compatible bootloader (or
`qemu-system-x86_64 -kernel build/vantakernel.elf`). The helper script is:

```sh
./scripts/qemu-test.sh
```

If QEMU is not installed, boot testing is not possible in the current
environment; see `docs/TESTING.md`.
