#include "kt/kt.h"

/*
 * Freestanding runtime: memory set/copy/compare operations.
 *
 * C++ (and Rust) code compiled freestanding may still emit calls to these
 * four functions (for example for zero-initialization of aggregates), so
 * they must be provided by the kernel.
 */

void* memset(void* destination, int value, vkt_size count)
{
    unsigned char* d = static_cast<unsigned char*>(destination);
    for (vkt_size i = 0; i < count; ++i) {
        d[i] = static_cast<unsigned char>(value);
    }
    return destination;
}

void* memcpy(void* destination, const void* source, vkt_size count)
{
    unsigned char* d = static_cast<unsigned char*>(destination);
    const unsigned char* s = static_cast<const unsigned char*>(source);
    for (vkt_size i = 0; i < count; ++i) {
        d[i] = s[i];
    }
    return destination;
}

void* memmove(void* destination, const void* source, vkt_size count)
{
    unsigned char* d = static_cast<unsigned char*>(destination);
    const unsigned char* s = static_cast<const unsigned char*>(source);
    if (d < s) {
        for (vkt_size i = 0; i < count; ++i) {
            d[i] = s[i];
        }
    } else if (d > s) {
        for (vkt_size i = count; i > 0; --i) {
            d[i - 1] = s[i - 1];
        }
    }
    return destination;
}

int memcmp(const void* left, const void* right, vkt_size count)
{
    const unsigned char* l = static_cast<const unsigned char*>(left);
    const unsigned char* r = static_cast<const unsigned char*>(right);
    for (vkt_size i = 0; i < count; ++i) {
        if (l[i] != r[i]) {
            return static_cast<int>(l[i]) - static_cast<int>(r[i]);
        }
    }
    return 0;
}

void kernel_panic(const char* message)
{
    serial_write(message ? message : "kernel panic");
    /* Halt. The CPU is left in a protected mode with interrupts disabled. */
    for (;;) {
        __asm__ volatile("" ::: "memory");
    }
}
