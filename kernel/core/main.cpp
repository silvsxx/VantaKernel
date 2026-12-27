#include "kt/kt.h"
#include "kt/cpu.h"
#include "kernel/scheduler/scheduler.h"
#include "kernel/process/process.h"
#include "kernel/syscall/syscall.h"
#include "kernel/ipc/ipc.h"
#include "kernel/ipc/ringbuf.h"
#include "filesystem/vfs.h"
#include "kernel/logging/klog.h"
#include "drivers/device.h"
#include "kernel/power/power.h"
#include "networking/net.h"
#include "networking/stack/netstack.h"
#include "networking/arp/arp.h"
#include "networking/icmp/icmp.h"
#include "filesystem/fat/fat.h"
#include "drivers/keyboard/keyboard.h"
#include "drivers/ata/ata.h"
#include "kernel/smp/smp.h"
#include "kernel/elf/elf.h"
#include "kernel/tss/tss.h"
#include "kernel/usermode/usermode.h"
#include "kernel/percpu/percpu.h"
#include "kernel/security/security.h"
#include "kernel/vrmp/vrmp.h"
#include "kernel/syscall/syscall.h"
#include "kernel/ramfs/ramfs.h"
#include "kernel/slab/slab.h"
#include "ffi/vanta_memory.h"

extern "C" vkt_u64 _kernel_image_start;
extern "C" vkt_u64 _kernel_image_end;

void kernel_main(void)
{
    serial_init();
    serial_write("VantaKernel 5.0.0 (x86-64)\r\n");

    vanta::cpu::gdt_init();
    serial_write("GDT initialized\r\n");
    vanta::cpu::idt_init();
    serial_write("IDT initialized\r\n");

    klog_init();
    klog(KLOG_INFO, "Kernel logging ready");
    device_manager_init();
    power_init();
    net_init();
    netstack_init();
    arp_init();
    icmp_init();
    fat_init();
    fat_mount();
    keyboard_init();
    ata_init();
    smp_init();
    tss_init();
    percpu_init();
    ramfs_init();
    scheduler_init();
    process_init();
    syscall_init();
    vfs_init();

    /* Memory map. */
    static vkt_memmap_entry entries[1];
    entries[0].base = 0x1000000;
    entries[0].length = 0xF000000;
    entries[0].type = 0;
    static vkt_memmap map;
    map.entries = entries;
    map.count = 1;
    int rc = vanta_memory_init(&map);
    serial_write("vanta_memory_init -> ");
    serial_write_hex(static_cast<vkt_u64>(rc));

    /* Heap tests. */
    void* p = vanta_alloc(64);
    serial_write("heap alloc -> ");
    serial_write_hex(reinterpret_cast<vkt_u64>(p));
    vanta_free(p, 64);
    void* ap = vanta_alloc_aligned(128, 64);
    serial_write("aligned alloc -> ");
    serial_write_hex(reinterpret_cast<vkt_u64>(ap));
    serial_write("heap used -> ");
    serial_write_hex(vanta_heap_used());

    /* Frame tests. */
    void* f = vanta_frame_alloc();
    serial_write("frame alloc -> ");
    serial_write_hex(reinterpret_cast<vkt_u64>(f));
    vanta_frame_free(f);
    serial_write("free frames -> ");
    serial_write_hex(vanta_frame_count());

    /* Buddy. */
    void* pg = vanta_alloc_pages(2);
    serial_write("buddy alloc order2 -> ");
    serial_write_hex(reinterpret_cast<vkt_u64>(pg));

    /* Page table. */
    void* pt = vanta_page_table_create();
    serial_write("page table -> ");
    serial_write_hex(reinterpret_cast<vkt_u64>(pt));
    vanta_map_page(pt, 0x400000, 0x200000, 3);
    vanta_unmap_page(pt, 0x400000);

    /* Process/task. */
    int pid = process_create();
    serial_write("process pid -> ");
    serial_write_hex(pid);
    int tid = task_create(0, 8192);
    serial_write("task id -> ");
    serial_write_hex(tid);
    serial_write("syscall write -> ");
    serial_write_hex(syscall_dispatch(1, 1, 0, 5, 0, 0));

    /* Ramfs. */
    ramfs_create("hello.txt", 64);
    ramfs_write("hello.txt", "VantaKernel 5.0.0", 17);
    void* rd = ramfs_read("hello.txt");
    serial_write("ramfs: ");
    serial_write((const char*)rd);
    serial_write("\r\n");

    /* Ring buffer. */
    RingBuffer rb;
    ring_init(&rb);
    ring_push(&rb, 42);
    vkt_u64 v = 0;
    ring_pop(&rb, &v);
    serial_write("ringbuf -> ");
    serial_write_hex(v);

    serial_write("SMP cpus -> ");
    serial_write_hex(smp_cpu_count());
    serial_write("VantaKernel 5.0.0 init complete.\r\n");

    __asm__ volatile("sti");

    for (;;) {
        __asm__ volatile("hlt");
    }
}
