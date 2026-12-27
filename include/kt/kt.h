#pragma once

/*
 * VantaKernel freestanding type definitions and core C ABI declarations.
 *
 * The kernel is compiled freestanding (-ffreestanding, no hosted C++
 * library). Only the compiler-provided built-in types are used here; no
 * standard headers are included.
 */

typedef unsigned long long vkt_u64;
typedef unsigned int vkt_u32;
typedef unsigned short vkt_u16;
typedef unsigned char vkt_u8;
typedef unsigned long long vkt_size;

#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#define prefetch_r(addr) __builtin_prefetch((addr), 0, 3)
#define prefetch_w(addr) __builtin_prefetch((addr), 1, 3)

#ifdef __cplusplus
extern "C" {
#endif

/* Kernel entry (called from arch/x86_64/start.S). */
void kernel_main(void);

/* Kernel panic: prints the message over serial and halts. */
void kernel_panic(const char* message);

/* Serial (COM1) early logging. */
void serial_init(void);
void serial_write(const char* text);
void serial_write_hex(vkt_u64 value);

/* Freestanding runtime (memset/memcpy/memmove/memcmp). */
void* memset(void* destination, int value, vkt_size count);
void* memcpy(void* destination, const void* source, vkt_size count);
void* memmove(void* destination, const void* source, vkt_size count);
int memcmp(const void* left, const void* right, vkt_size count);

#ifdef __cplusplus
}
#endif
