#include "kt/cpu.h"
#include "kt/kt.h"
#include "kernel/scheduler/scheduler.h"

namespace vanta { namespace cpu {

static GdtEntry gdt[6];
static GdtPointer gdt_ptr;

static void set_gdt_entry(int i, vkt_u64 base, vkt_u64 limit, vkt_u8 access, vkt_u8 flags) {
    gdt[i].limit_low = limit & 0xFFFF;
    gdt[i].base_low = base & 0xFFFF;
    gdt[i].base_mid = (base >> 16) & 0xFF;
    gdt[i].access = access;
    gdt[i].limit_high = (limit >> 16) & 0x0F;
    gdt[i].flags = flags & 0x0F;
    gdt[i].base_high = (base >> 24) & 0xFF;
}

void gdt_init(void) {
    /* Null descriptor. */
    set_gdt_entry(0, 0, 0, 0, 0);
    /* Kernel code segment (64-bit). */
    set_gdt_entry(1, 0, 0xFFFFFFFF, 0x9A, 0x0A); /* access: present, ring0, code, exec/read; flags: long mode */
    /* Kernel data segment. */
    set_gdt_entry(2, 0, 0xFFFFFFFF, 0x92, 0x0C); /* access: present, ring0, data, read/write */
    /* User code segment (placeholder). */
    set_gdt_entry(3, 0, 0xFFFFFFFF, 0xFA, 0x0A);
    /* User data segment (placeholder). */
    set_gdt_entry(4, 0, 0xFFFFFFFF, 0xF2, 0x0C);
    /* TSS placeholder (not fully set up in 0.0.2). */
    set_gdt_entry(5, 0, 0, 0x89, 0x00);

    gdt_ptr.limit = sizeof(gdt) - 1;
    gdt_ptr.base = reinterpret_cast<vkt_u64>(&gdt[0]);

    __asm__ volatile("lgdt %0" : : "m"(gdt_ptr));
    /* Reload segment registers. */
    __asm__ volatile(
        "mov $0x10, %%ax\n"
        "mov %%ax, %%ds\n"
        "mov %%ax, %%es\n"
        "mov %%ax, %%fs\n"
        "mov %%ax, %%gs\n"
        "mov %%ax, %%ss\n"
        "pushq $0x08\n"
        "lea 1f(%%rip), %%rax\n"
        "pushq %%rax\n"
        "lretq\n"
        "1:\n"
        ::: "rax", "memory");
}

/* IDT. */
struct IdtEntry {
    vkt_u16 offset_low;
    vkt_u16 selector;
    vkt_u8 ist;
    vkt_u8 type_attr;
    vkt_u16 offset_mid;
    vkt_u32 offset_high;
    vkt_u32 reserved;
} __attribute__((packed));

struct IdtPointer {
    vkt_u16 limit;
    vkt_u64 base;
} __attribute__((packed));

static IdtEntry idt[256];
static IdtPointer idt_ptr;

/* Generic exception stubs (C handlers). */
extern "C" void exception_handler(vkt_u64 vector, vkt_u64 error_code) {
    if (vector == 32) {
        __asm__ volatile("outb %0, $0x20" : : "a"((unsigned char)0x20));
        schedule();
        return;
    }
    if (vector == 14) {
        vkt_u64 cr2;
        __asm__ volatile("mov %%cr2, %0" : "=r"(cr2));
        serial_write("PAGE FAULT at ");
        serial_write_hex(cr2);
        serial_write("err=");
        serial_write_hex(error_code);
        /* Demand paging: not implemented in 6.0.0; halt. */
        for (;;) __asm__ volatile("hlt");
    }
    serial_write("EXCEPTION vector=");
    serial_write_hex(vector);
    serial_write("error=");
    serial_write_hex(error_code);
    for (;;) { __asm__ volatile("hlt"); }
}

/* Assembly stubs are generated via a macro in idt.S; here we just set entries. */
static void set_idt_entry(int i, void (*handler)(void)) {
    vkt_u64 addr = reinterpret_cast<vkt_u64>(handler);
    idt[i].offset_low = addr & 0xFFFF;
    idt[i].selector = 0x08;
    idt[i].ist = 0;
    idt[i].type_attr = 0x8E; /* present, ring0, interrupt gate */
    idt[i].offset_mid = (addr >> 16) & 0xFFFF;
    idt[i].offset_high = (addr >> 32) & 0xFFFFFFFF;
    idt[i].reserved = 0;
}

extern "C" void isr0(void); extern "C" void isr1(void); extern "C" void isr2(void);
extern "C" void isr3(void); extern "C" void isr4(void); extern "C" void isr5(void);
extern "C" void isr6(void); extern "C" void isr7(void); extern "C" void isr8(void);
extern "C" void isr9(void); extern "C" void isr10(void); extern "C" void isr11(void);
extern "C" void isr12(void); extern "C" void isr13(void); extern "C" void isr14(void);
extern "C" void isr15(void); extern "C" void isr16(void); extern "C" void isr17(void);
extern "C" void isr18(void); extern "C" void isr19(void); extern "C" void isr20(void);
extern "C" void isr21(void); extern "C" void isr22(void); extern "C" void isr23(void);
extern "C" void isr24(void); extern "C" void isr25(void); extern "C" void isr26(void);
extern "C" void isr27(void); extern "C" void isr28(void); extern "C" void isr29(void);
extern "C" void isr30(void); extern "C" void isr31(void);
extern "C" void irq32(void); extern "C" void irq33(void); extern "C" void irq34(void); extern "C" void irq35(void);
extern "C" void irq36(void); extern "C" void irq37(void); extern "C" void irq38(void); extern "C" void irq39(void);
extern "C" void irq40(void); extern "C" void irq41(void); extern "C" void irq42(void); extern "C" void irq43(void);
extern "C" void irq44(void); extern "C" void irq45(void); extern "C" void irq46(void); extern "C" void irq47(void);

void idt_init(void) {
    void (*stubs[32])(void) = {
        isr0,isr1,isr2,isr3,isr4,isr5,isr6,isr7,isr8,isr9,isr10,isr11,isr12,isr13,isr14,isr15,
        isr16,isr17,isr18,isr19,isr20,isr21,isr22,isr23,isr24,isr25,isr26,isr27,isr28,isr29,isr30,isr31
    };
    for (int i = 0; i < 32; ++i) {
        set_idt_entry(i, stubs[i]);
    }
    void (*irqs[16])(void) = { irq32,irq33,irq34,irq35,irq36,irq37,irq38,irq39,irq40,irq41,irq42,irq43,irq44,irq45,irq46,irq47 };
    for (int i = 0; i < 16; ++i) {
        set_idt_entry(32 + i, irqs[i]);
    }
    idt_ptr.limit = sizeof(idt) - 1;
    idt_ptr.base = reinterpret_cast<vkt_u64>(&idt[0]);
    __asm__ volatile("lidt %0" : : "m"(idt_ptr));
}

void cpuid(vkt_u32 leaf, vkt_u32 subleaf, vkt_u32* eax, vkt_u32* ebx, vkt_u32* ecx, vkt_u32* edx) {
    vkt_u32 a, b, c, d;
    __asm__ volatile("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "a"(leaf), "c"(subleaf));
    if (eax) *eax = a;
    if (ebx) *ebx = b;
    if (ecx) *ecx = c;
    if (edx) *edx = d;
}

} } // namespace
