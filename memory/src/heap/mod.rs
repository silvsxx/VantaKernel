//! Kernel heap (bump allocator over a fixed physical region).

use core::sync::atomic::{AtomicU64, Ordering};

const HEAP_SIZE: u64 = 1 * 1024 * 1024; // 1 MiB

static HEAP_BASE: AtomicU64 = AtomicU64::new(0);
static HEAP_TOP: AtomicU64 = AtomicU64::new(0);
static HEAP_CURSOR: AtomicU64 = AtomicU64::new(0);

pub fn init(base: u64) {
    HEAP_BASE.store(base, Ordering::SeqCst);
        HEAP_TOP.store(base + HEAP_SIZE, Ordering::SeqCst);
        HEAP_CURSOR.store(base, Ordering::SeqCst);
}

pub fn alloc(size: u64) -> Option<u64> {
    if size == 0 {
        return None;
    }
    let aligned = (size + 7) & !7;
    let cursor = HEAP_CURSOR.load(Ordering::SeqCst);
        let new_cursor = cursor + aligned;
        if new_cursor > HEAP_TOP.load(Ordering::SeqCst) {
            return None;
        }
        HEAP_CURSOR.store(new_cursor, Ordering::SeqCst);
        Some(cursor)
}

pub fn alloc_aligned(size: u64, align: u64) -> Option<u64> {
    if size == 0 || align == 0 || (align & (align - 1)) != 0 {
        return None;
    }
    unsafe {
        let cursor = HEAP_CURSOR.load(Ordering::SeqCst);
        let aligned_cursor = (cursor + align - 1) & !(align - 1);
        let new_cursor = aligned_cursor + ((size + 7) & !7);
        if new_cursor > HEAP_TOP.load(Ordering::SeqCst) {
            return None;
        }
        HEAP_CURSOR.store(new_cursor, Ordering::SeqCst);
        Some(aligned_cursor)
    }
}

pub fn free(_pointer: u64, _size: u64) {
    // Bump allocator: individual frees are not reclaimed in 0.0.1.
}

pub fn base() -> u64 {
    HEAP_BASE.load(Ordering::SeqCst)
}
pub fn top() -> u64 {
    HEAP_TOP.load(Ordering::SeqCst)
}
pub fn used() -> u64 {
    HEAP_CURSOR.load(Ordering::SeqCst) - HEAP_BASE.load(Ordering::SeqCst)
}
