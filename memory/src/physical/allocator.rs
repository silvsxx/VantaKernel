//! Physical frame allocator: buddy allocator (power-of-two orders).

use core::sync::atomic::{AtomicU64, Ordering};

use super::PAGE_SIZE;

pub const MAX_ORDER: usize = 11; // up to 2^11 pages = 4 MiB blocks
pub const MAX_PHYSICAL_BYTES: u64 = 256 * 1024 * 1024; // 256 MiB
pub const MAX_FRAMES: usize = (MAX_PHYSICAL_BYTES / PAGE_SIZE) as usize;

// Free lists per order (linked via next pointer stored in page).
static mut FREE_LISTS: [*mut u8; MAX_ORDER + 1] = [core::ptr::null_mut(); MAX_ORDER + 1];
static BUDDY_BASE: AtomicU64 = AtomicU64::new(0);
static BUDDY_END: AtomicU64 = AtomicU64::new(0);
static FREE_COUNT: AtomicU64 = AtomicU64::new(0);

pub fn init(usable_start: u64, usable_end: u64) {
    let base = (usable_start + PAGE_SIZE - 1) & !(PAGE_SIZE - 1);
    let end = usable_end & !(PAGE_SIZE - 1);
    if end <= base { return; }
    // Round size down to power of two for buddy simplicity.
    let mut size = end - base;
    let mut order = 0;
    while (1u64 << (order + 1)) * PAGE_SIZE <= size && order < MAX_ORDER {
        order += 1;
    }
    size = (1u64 << order) * PAGE_SIZE;
    unsafe {
        BUDDY_BASE.store(base, Ordering::SeqCst);
        BUDDY_END.store(base + size, Ordering::SeqCst);
        FREE_COUNT.store(size / PAGE_SIZE, Ordering::SeqCst);
        // Whole region as one block at highest order.
        unsafe { (*(&raw mut FREE_LISTS))[order] = base as *mut u8; }
        core::ptr::write(base as *mut u64, 0);
    }
}

fn block_size(order: usize) -> u64 {
    (1u64 << order) * PAGE_SIZE
}

pub fn alloc_order(order: usize) -> Option<u64> {
    if order > MAX_ORDER { return None; }
    unsafe {
        // Find a free block at this or higher order.
        let mut o = order;
        while o <= MAX_ORDER && unsafe { (*(&raw const FREE_LISTS))[o].is_null() } { o += 1; }
        if o > MAX_ORDER { return None; }
        // Pop block
        let block = unsafe { (*(&raw const FREE_LISTS))[o] };
        let next = core::ptr::read(block as *const u64);
        unsafe { (*(&raw mut FREE_LISTS))[o] = next as *mut u8; }
        // Split down to requested order
        let mut cur = block as u64;
        let mut cur_order = o;
        while cur_order > order {
            cur_order -= 1;
            let buddy = cur + block_size(cur_order);
            // push buddy to free list cur_order
            unsafe { core::ptr::write(buddy as *mut u64, (*(&raw const FREE_LISTS))[cur_order] as u64); }
            unsafe { (*(&raw mut FREE_LISTS))[cur_order] = buddy as *mut u8; }
        }
        FREE_COUNT.fetch_sub(1u64 << order, Ordering::SeqCst);
        Some(cur)
    }
}

pub fn alloc_frame() -> Option<u64> {
    alloc_order(0)
}

pub fn free_frame(address: u64) {
    // Coalesce buddy.
    unsafe {
        let base = BUDDY_BASE.load(Ordering::SeqCst);
        let end = BUDDY_END.load(Ordering::SeqCst);
        if address < base || address >= end { return; }
        let mut addr = address;
        let mut order = 0usize;
        // Try to merge
        loop {
            if order >= MAX_ORDER { break; }
            let buddy = addr ^ block_size(order);
            if buddy < base || buddy >= end { break; }
            // Check if buddy is in free list of this order; simple: assume free if not allocated. We'll just push merged.
            // Remove buddy from free list (linear scan).
            let mut prev: *mut u8 = core::ptr::null_mut();
            let mut cur = unsafe { (*(&raw const FREE_LISTS))[order] };
            let mut found = false;
            while !cur.is_null() {
                if cur as u64 == buddy {
                    found = true;
                    break;
                }
                prev = cur;
                cur = core::ptr::read(cur as *const u64) as *mut u8;
            }
            if !found { break; }
            // remove buddy
            let buddy_next = core::ptr::read(buddy as *const u64) as *mut u8;
            if prev.is_null() {
                FREE_LISTS[order] = buddy_next;
            } else {
                core::ptr::write(prev as *mut u64, buddy_next as u64);
            }
            // merge
            addr = addr & !(block_size(order + 1) - 1);
            order += 1;
        }
        // push merged block
        unsafe { core::ptr::write(addr as *mut u64, (*(&raw const FREE_LISTS))[order] as u64); }
        unsafe { (*(&raw mut FREE_LISTS))[order] = addr as *mut u8; }
        FREE_COUNT.fetch_add(1u64 << order, Ordering::SeqCst);
    }
}

pub fn free_count() -> u64 {
    unsafe { FREE_COUNT.load(Ordering::SeqCst) }
}

pub fn alloc_pages(order: usize) -> Option<u64> {
    alloc_order(order)
}
