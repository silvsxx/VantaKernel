#include "kt/kt.h"

/*
 * Early serial logging on COM1 (x86-64 legacy I/O ports).
 *
 * The kernel uses COM1 for early boot messages because it is available in
 * every x86-64 environment (UEFI, Limine, QEMU) before any driver init.
 */

#define SERIAL_PORT_OUT 0x3E
#define SERIAL_PORT_IN 0x3F

static inline void serial_outb(unsigned short port, unsigned char value)
{
    __asm__ volatile("outb %[value], %[port]"
                      : : [value] "a"(value), [port] "Nd"(port));
}

static inline unsigned char serial_inb(unsigned short port)
{
    unsigned char value;
    __asm__ volatile("inb %[port]"
                      : "=a"(value) : [port] "Nd"(port));
    return value;
}

static void serial_wait_thr_empty(void)
{
    for (;;) {
        unsigned char lsr = serial_inb(SERIAL_PORT_IN);
        if ((lsr & 0x20) != 0) { /* THR empty */
            break;
        }
    }
}

static void serial_set_baud(unsigned short divisor)
{
    unsigned char divisor_low = static_cast<unsigned char>(divisor & 0xFF);
    unsigned char divisor_high = static_cast<unsigned char>((divisor >> 8) & 0xFF);
    serial_outb(SERIAL_PORT_OUT, 0x00);
    serial_outb(SERIAL_PORT_IN, 0x00);
    serial_outb(SERIAL_PORT_OUT, 0x01); /* DLAB = 1 */
    serial_outb(SERIAL_PORT_OUT, divisor_low);
    serial_outb(SERIAL_PORT_OUT, divisor_high);
    serial_outb(SERIAL_PORT_OUT, 0x00); /* DLAB = 0 */
}

void serial_init(void)
{
    /* Disable interrupts while configuring. */
    __asm__ volatile("cli");

    serial_outb(SERIAL_PORT_OUT, 0x00);
    serial_outb(SERIAL_PORT_IN, 0x00);
    serial_wait_thr_empty();
    serial_set_baud(1);
    /* LCR: 8 data bits, no parity, one stop bit. */
    serial_outb(SERIAL_PORT_OUT, 0x03);
    /* Disable interrupts on the serial port. */
    serial_outb(SERIAL_PORT_OUT, 0x00);

    __asm__ volatile("sti");
}

static void serial_emit(unsigned char c)
{
    serial_outb(SERIAL_PORT_OUT, c);
}

void serial_write(const char* text)
{
    if (!text) {
        return;
    }
    while (*text != '\0') {
        serial_emit(static_cast<unsigned char>(*text));
        ++text;
    }
}

void serial_write_hex(vkt_u64 value)
{
    static const char digits[] = "0123456789abcdef";
    char buffer[19];
    int i = 0;
    buffer[i++] = '0';
    buffer[i++] = 'x';
    for (int shift = 60; shift >= 0; shift -= 4) {
        buffer[i++] = digits[(value >> shift) & 0xF];
    }
    buffer[i++] = '\r';
    buffer[i++] = '\n';
    for (int j = 0; j < i; ++j) {
        serial_emit(static_cast<unsigned char>(buffer[j]));
    }
}
