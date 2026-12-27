#include "kt/kt.h"

void* memset(void* destination, int value, vkt_size count)
{
    unsigned char* d = static_cast<unsigned char*>(destination);
    unsigned char v = static_cast<unsigned char>(value);
    /* Fast path: fill 8 bytes at a time. */
    if (count >= 8) {
        vkt_u64 word = (vkt_u64)v * 0x0101010101010101ULL;
        while (reinterpret_cast<vkt_u64>(d) & 7) {
            *d++ = v; --count;
        }
        vkt_u64* w = reinterpret_cast<vkt_u64*>(d);
        vkt_size nw = count / 8;
        for (vkt_size i = 0; i < nw; ++i) w[i] = word;
        d += nw * 8; count -= nw * 8;
    }
    for (vkt_size i = 0; i < count; ++i) d[i] = v;
    return destination;
}

void* memcpy(void* destination, const void* source, vkt_size count)
{
    unsigned char* d = static_cast<unsigned char*>(destination);
    const unsigned char* s = static_cast<const unsigned char*>(source);
    if (count >= 8) {
        while (reinterpret_cast<vkt_u64>(d) & 7) {
            if (count == 0) return destination;
            *d++ = *s++; --count;
        }
        /* Align source if possible. */
        const vkt_u64* sw = reinterpret_cast<const vkt_u64*>(s);
        vkt_u64* dw = reinterpret_cast<vkt_u64*>(d);
        vkt_size nw = count / 8;
        for (vkt_size i = 0; i < nw; ++i) dw[i] = sw[i];
        d += nw * 8; s += nw * 8; count -= nw * 8;
    }
    for (vkt_size i = 0; i < count; ++i) d[i] = s[i];
    return destination;
}

void* memmove(void* destination, const void* source, vkt_size count)
{
    unsigned char* d = static_cast<unsigned char*>(destination);
    const unsigned char* s = static_cast<const unsigned char*>(source);
    if (d < s || d >= s + count) {
        return memcpy(destination, source, count);
    }
    /* Backward copy. */
    for (vkt_size i = count; i > 0; --i) d[i - 1] = s[i - 1];
    return destination;
}

int memcmp(const void* left, const void* right, vkt_size count)
{
    const unsigned char* l = static_cast<const unsigned char*>(left);
    const unsigned char* r = static_cast<const unsigned char*>(right);
    vkt_size i = 0;
    while (i + 8 <= count) {
        vkt_u64 a, b;
        __builtin_memcpy(&a, l + i, 8);
        __builtin_memcpy(&b, r + i, 8);
        if (a != b) {
            for (int k = 0; k < 8; ++k) {
                if (l[i + k] != r[i + k]) return (int)l[i + k] - (int)r[i + k];
            }
        }
        i += 8;
    }
    for (; i < count; ++i) {
        if (l[i] != r[i]) return (int)l[i] - (int)r[i];
    }
    return 0;
}

void kernel_panic(const char* message)
{
    serial_write(message ? message : "kernel panic");
    for (;;) { __asm__ volatile("hlt"); }
}
