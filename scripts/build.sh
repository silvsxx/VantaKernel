#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="$ROOT/build"
RUST_TOOLCHAIN="${RUSTUP_TOOLCHAIN:-1.95.0-x86_64-pc-windows-msvc}"
mkdir -p "$BUILD_DIR"
CLANG="${CLANG:-$(command -v clang || command -v clang.exe)}"
CLANGXX="${CLANGXX:-$(command -v clang++ || command -v clang++.exe)}"
LD="${LD:-$(command -v ld.lld || command -v lld || command -v ld)}"
OBJCOPY="${OBJCOPY:-$(command -v objcopy || command -v llvm-objcopy)}"
CARGO="${CARGO:-$(command -v cargo || command -v cargo.exe)}"
RUSTC="${RUSTC:-$(command -v rustc || command -v rustc.exe)}"
for t in "$CLANG" "$CLANGXX" "$LD" "$OBJCOPY" "$CARGO" "$RUSTC"; do
  if [ -z "$t" ] || ! command -v "$t" >/dev/null 2>&1; then echo "ERROR: missing $t" >&2; exit 1; fi
done
TARGET="x86_64-unknown-none"
echo "[1/4] Building Rust memory subsystem..."
cd "$ROOT/memory"
RUSTUP_TOOLCHAIN="$RUST_TOOLCHAIN" "$CARGO" build --target "$TARGET" --release 2>&1 | tail -2
RUST_LIB="$ROOT/memory/target/$TARGET/release/libvanta_memory.a"
cd "$ROOT"
echo "[2/4] Compiling..."
CFLAGS="-ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector -mno-red-zone -mcmodel=kernel -O1 -Wall -Wextra -I$ROOT -I$ROOT/include -I$ROOT/ffi -I$ROOT/boot/limine/include"
$CLANG --target=x86_64-unknown-none -x assembler-with-cpp -c arch/x86_64/start.S -o "$BUILD_DIR/start.o"
$CLANG --target=x86_64-unknown-none -x assembler-with-cpp -c arch/x86_64/idt_stubs.S -o "$BUILD_DIR/idt_stubs.o"
$CLANG --target=x86_64-unknown-none -x assembler-with-cpp -c arch/x86_64/context_switch.S -o "$BUILD_DIR/context_switch.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/core/main.cpp -o "$BUILD_DIR/main.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/core/serial.cpp -o "$BUILD_DIR/serial.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/core/runtime.cpp -o "$BUILD_DIR/runtime.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/core/limine_requests.cpp -o "$BUILD_DIR/limine_requests.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/cpu/gdt_idt.cpp -o "$BUILD_DIR/gdt_idt.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/scheduler/scheduler.cpp -o "$BUILD_DIR/scheduler.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/process/process.cpp -o "$BUILD_DIR/process.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/syscall/syscall.cpp -o "$BUILD_DIR/syscall.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/ipc/ipc.cpp -o "$BUILD_DIR/ipc.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/ipc/ringbuf.cpp -o "$BUILD_DIR/ringbuf.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c filesystem/vfs.cpp -o "$BUILD_DIR/vfs.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/logging/klog.cpp -o "$BUILD_DIR/klog.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c drivers/device.cpp -o "$BUILD_DIR/device.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/power/power.cpp -o "$BUILD_DIR/power.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/security/security.cpp -o "$BUILD_DIR/security.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/vrmp/vrmp.cpp -o "$BUILD_DIR/vrmp.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c networking/net.cpp -o "$BUILD_DIR/net.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c networking/stack/netstack.cpp -o "$BUILD_DIR/netstack.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c networking/arp/arp.cpp -o "$BUILD_DIR/arp.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c networking/icmp/icmp.cpp -o "$BUILD_DIR/icmp.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c filesystem/fat/fat.cpp -o "$BUILD_DIR/fat.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c drivers/keyboard/keyboard.cpp -o "$BUILD_DIR/keyboard.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c drivers/ata/ata.cpp -o "$BUILD_DIR/ata.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/smp/smp.cpp -o "$BUILD_DIR/smp.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/elf/elf.cpp -o "$BUILD_DIR/elf.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/tss/tss.cpp -o "$BUILD_DIR/tss.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/usermode/usermode.cpp -o "$BUILD_DIR/usermode.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/percpu/percpu.cpp -o "$BUILD_DIR/percpu.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/ramfs/ramfs.cpp -o "$BUILD_DIR/ramfs.o"
$CLANGXX --target=x86_64-unknown-none $CFLAGS -c kernel/slab/slab.cpp -o "$BUILD_DIR/slab.o"
echo "[3/4] Linking..."
$LD -T linker.ld -o "$BUILD_DIR/vantakernel.elf" \
  "$BUILD_DIR/start.o" "$BUILD_DIR/main.o" "$BUILD_DIR/serial.o" "$BUILD_DIR/runtime.o" \
  "$BUILD_DIR/gdt_idt.o" "$BUILD_DIR/idt_stubs.o" "$BUILD_DIR/context_switch.o" \
  "$BUILD_DIR/scheduler.o" "$BUILD_DIR/process.o" "$BUILD_DIR/syscall.o" \
  "$BUILD_DIR/ipc.o" "$BUILD_DIR/ringbuf.o" "$BUILD_DIR/vfs.o" "$BUILD_DIR/klog.o" \
  "$BUILD_DIR/device.o" "$BUILD_DIR/power.o" "$BUILD_DIR/net.o" \
  "$BUILD_DIR/netstack.o" "$BUILD_DIR/keyboard.o" "$BUILD_DIR/ata.o" \
  "$BUILD_DIR/arp.o" "$BUILD_DIR/icmp.o" "$BUILD_DIR/fat.o" \
  "$BUILD_DIR/smp.o" "$BUILD_DIR/elf.o" "$BUILD_DIR/tss.o" \
  "$BUILD_DIR/vrmp.o" \
  "$BUILD_DIR/usermode.o" "$BUILD_DIR/percpu.o" "$BUILD_DIR/ramfs.o" \
  "$BUILD_DIR/slab.o" \
  "$BUILD_DIR/limine_requests.o" "$RUST_LIB"
echo "[4/4] Verifying..."
$OBJCOPY --only-keep-debug "$BUILD_DIR/vantakernel.elf" "$BUILD_DIR/vantakernel.debug" 2>/dev/null || true
echo "Build complete: $BUILD_DIR/vantakernel.elf"
ls -la "$BUILD_DIR/vantakernel.elf"
timeout 120 bash scripts/build.sh 2>&1 | tail -4
