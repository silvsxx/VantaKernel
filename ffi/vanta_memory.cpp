#include "ffi/vanta_memory.h"
#include "kt/kt.h"

/* Provide the C ABI declarations expected by C++ (already in header). */
extern "C" int vanta_memory_init(const struct vkt_memmap* map);
extern "C" void* vanta_alloc(vkt_u64 size);
extern "C" void vanta_free(void* pointer, vkt_u64 size);
extern "C" void* vanta_frame_alloc(void);
extern "C" void vanta_frame_free(void* frame);
extern "C" vkt_u64 vanta_frame_count(void);

/* The Rust static library provides these; nothing to do here. */
