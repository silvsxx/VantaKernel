#ifndef VANTA_MEMORY_ABI_H
#define VANTA_MEMORY_ABI_H

/*
 * C ABI for the Rust memory management subsystem (VantaKernel 0.0.1).
 *
 * This header is the single source of truth for the interface between the
 * C++ kernel and the Rust memory subsystem. It is intentionally freestanding
 * friendly: no hosted headers are used, and all 64-bit values are 8 bytes
 * and all 32-bit values are 4 bytes.
 *
 * Structure layouts (validated at build time by the Rust side with
 * #[repr(C)] + static assertions):
 *   - vkt_memmap_entry: u64 base, u64 length, u32 type (sizeof 24)
 *   - vkt_memmap: pointer to entries + u64 count
 */

typedef unsigned long long vkt_u64;
typedef unsigned int vkt_u32;

#ifdef __cplusplus
extern "C" {
#endif

struct vkt_memmap_entry {
    vkt_u64 base;
    vkt_u64 length;
    vkt_u32 type;
};

struct vkt_memmap {
    const struct vkt_memmap_entry* entries;
    vkt_u64 count;
};

/*
 * Rust memory subsystem C ABI.
 * All functions are extern "C"; the Rust side never unwinds and never
 * throws, so no exception handling crosses the boundary.
 */

/* Initialize the physical frame allocator and the kernel heap from a
 * validated memory map. Returns 0 on success, negative on failure. */
int vanta_memory_init(const struct vkt_memmap* map);

/* Allocate `size` bytes from the kernel heap. Returns NULL on failure
 * (invalid size or exhaustion). Never traps. */
void* vanta_alloc(vkt_u64 size);
void* vanta_alloc_aligned(vkt_u64 size, vkt_u64 align);
vkt_u64 vanta_heap_used(void);

/* Release a pointer previously returned by vanta_alloc. The size must
 * match the value passed to vanta_alloc; mismatch is a contract violation
 * and is ignored (the Rust implementation tracks only the last
 * allocation and does not free anything for foreign pointers). */
void vanta_free(void* pointer, vkt_u64 size);

/* Physical frame allocation (4 KiB aligned). Returns NULL on failure. */
void* vanta_frame_alloc(void);
void* vanta_alloc_pages(vkt_u64 order);

/* Release a frame previously returned by vanta_frame_alloc. */
void vanta_frame_free(void* frame);

/* Number of physical frames in the frame allocator's free set. */
vkt_u64 vanta_frame_count(void);

void* vanta_page_table_create(void);
int vanta_map_page(void* root, vkt_u64 virtual_address, vkt_u64 physical_address, vkt_u64 flags);
int vanta_unmap_page(void* root, vkt_u64 virtual_address);

#ifdef __cplusplus
}
#endif

#endif /* VANTA_MEMORY_ABI_H */
