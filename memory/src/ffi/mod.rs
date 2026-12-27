//! FFI: C ABI for the Rust memory subsystem.

use crate::physical;

use crate::virtual_memory;
use crate::heap;

/// Limine memory map entry type values (subset).
pub const MEMMAP_USABLE: u32 = 0;
pub const MEMMAP_RESERVED: u32 = 1;
pub const MEMMAP_ACPI_RECLAIMABLE: u32 = 2;
pub const MEMMAP_ACPI_NVS: u32 = 3;
pub const MEMMAP_BAD_MEMORY: u32 = 4;
pub const MEMMAP_BOOTLOADER_RECLAIMABLE: u32 = 5;
pub const MEMMAP_EXECUTABLE_AND_MODULES: u32 = 6;
pub const MEMMAP_FRAMEBUFFER: u32 = 7;
pub const MEMMAP_RESERVED_MAPPED: u32 = 8;

#[repr(C)]
pub struct VktMemmapEntry {
    pub base: u64,
    pub length: u64,
    pub type_: u32,
}

#[repr(C)]
pub struct VktMemmap {
    pub entries: *const VktMemmapEntry,
    pub count: u64,
}

/// Initialize the memory subsystem from a validated memory map.
///
/// Returns 0 on success, negative on failure.
#[unsafe(no_mangle)]
pub extern "C" fn vanta_memory_init(map: *const VktMemmap) -> i32 {
    if map.is_null() {
        return -1;
    }
    let map = unsafe { &*map };
    if map.entries.is_null() || map.count == 0 {
        return -2;
    }

    // Find the largest usable physical region for the frame allocator.
    let mut usable_start: u64 = 0;
    let mut usable_end: u64 = 0;
    let mut largest: u64 = 0;
    for i in 0..map.count as usize {
        let entry = unsafe { &*map.entries.add(i) };
        if entry.type_ == MEMMAP_USABLE {
            let len = entry.length;
            if len > largest {
                largest = len;
                usable_start = entry.base;
                usable_end = entry.base + entry.length;
            }
        }
    }
    if largest == 0 {
        return -3;
    }

    // Reserve the kernel image region: mark it as not allocatable by
    // starting the usable region after the kernel image. We approximate by
    // keeping the first usable region but excluding the first 1 MiB (which
    // holds the kernel image and bootloader data).
    if usable_start < 0x100000 {
        usable_start = 0x100000;
    }
    if usable_end <= usable_start {
        return -4;
    }

    physical::init_allocator(usable_start, usable_end);

    // Place the kernel heap immediately after the (approximated) kernel
    // image, in the first usable region. We use a fixed 1 MiB heap.
    let heap_base = 0x200000u64;
    heap::init(heap_base);

    0
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_alloc(size: u64) -> *mut u8 {
    match heap::alloc(size) {
        Some(addr) => addr as *mut u8,
        None => core::ptr::null_mut(),
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_alloc_aligned(size: u64, align: u64) -> *mut u8 {
    match heap::alloc_aligned(size, align) {
        Some(addr) => addr as *mut u8,
        None => core::ptr::null_mut(),
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_heap_used() -> u64 {
    heap::used()
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_free(pointer: *mut u8, size: u64) {
    heap::free(pointer as u64, size);
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_frame_alloc() -> *mut u8 {
    match physical::alloc_frame() {
        Some(addr) => addr as *mut u8,
        None => core::ptr::null_mut(),
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_alloc_pages(order: u64) -> *mut u8 {
    match physical::allocator::alloc_pages(order as usize) {
        Some(addr) => addr as *mut u8,
        None => core::ptr::null_mut(),
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_frame_free(frame: *mut u8) {
    physical::free_frame(frame as u64);
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_frame_count() -> u64 {
    physical::free_count()
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_page_table_create() -> *mut u8 {
    match physical::alloc_frame() {
        Some(addr) => {
            unsafe { core::ptr::write_bytes(addr as *mut u8, 0, virtual_memory::PAGE_SIZE as usize) };
            addr as *mut u8
        }
        None => core::ptr::null_mut(),
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_map_page(root: *mut u8, virtual_address: u64, physical_address: u64, flags: u64) -> i32 {
    virtual_memory::map_page(root as *mut virtual_memory::PageTable, virtual_address, physical_address, flags)
}

#[unsafe(no_mangle)]
pub extern "C" fn vanta_unmap_page(root: *mut u8, virtual_address: u64) -> i32 {
    virtual_memory::unmap_page(root as *mut virtual_memory::PageTable, virtual_address)
}
