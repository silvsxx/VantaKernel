# Memory

Rust memory subsystem is authoritative. C++ allocation (vanta_alloc/vanta_free) delegates to Rust heap.

- Physical frame allocator: bitmap, 4 KiB frames, over largest usable region. Reserved regions excluded.
- Kernel heap: 1 MiB bump allocator with aligned allocation support.
- Virtual memory: 4-level x86-64 page table management (map/unmap/create) in Rust; map_page/unmap_page C ABI.
- FFI: strict C ABI in ffi/vanta_memory.h with #[repr(C)] Rust structs.
