#include "kt/kt.h"
#include "kt/cpu.h"
#include "kernel/scheduler/scheduler.h"
#include "kernel/process/process.h"
#include "kernel/syscall/syscall.h"
#include "kernel/ipc/ipc.h"
#include "filesystem/vfs.h"
#include "ffi/vanta_memory.h"

extern "C" vkt_u64 _kernel_image_start;
extern "C" vkt_u64 _kernel_image_end;

void kernel_main(void)
{
    serial_init();
    serial_write("VantaKernel 0.0.1 (x86-64)\r\n");
    serial_write("Freestanding C++23 + Rust 2024 memory subsystem\r\n");

    /* Build a minimal memory map: one usable region covering 16 MiB..256 MiB. */
    static vkt_memmap_entry entries[1];
    entries[0].base = 0x1000000;
    entries[0].length = 0xF000000;
    entries[0].type = 0; /* LIMINE_MEMMAP_USABLE */

    static vkt_memmap map;
    map.entries = entries;
    map.count = 1;

    int rc = vanta_memory_init(&map);
    serial_write("vanta_memory_init -> ");
    serial_write_hex(static_cast<vkt_u64>(rc));

    /* Allocate and free a small heap block. */
    void* p = vanta_alloc(64);
    serial_write("heap alloc -> ");
    serial_write_hex(reinterpret_cast<vkt_u64>(p));
    vanta_free(p, 64);

    void* ap = vanta_alloc_aligned(128, 64);
    serial_write("aligned alloc -> ");
    serial_write_hex(reinterpret_cast<vkt_u64>(ap));
    serial_write("heap used -> ");
    serial_write_hex(vanta_heap_used());

    /* Allocate and free a physical frame. */
    void* f = vanta_frame_alloc();
    serial_write("frame alloc -> ");
    serial_write_hex(reinterpret_cast<vkt_u64>(f));
    serial_write("free frames -> ");
    serial_write_hex(vanta_frame_count());
    vanta_frame_free(f);
    serial_write("free frames after free -> ");
    serial_write_hex(vanta_frame_count());

    serial_write("VantaKernel init complete.\r\n");

    for (;;) {
        __asm__ volatile("hlt");
    }
}
