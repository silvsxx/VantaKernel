//! Virtual memory management: 4-level x86-64 page tables.

pub const PAGE_SIZE: u64 = 4096;
pub const ENTRIES_PER_TABLE: usize = 512;

#[derive(Clone, Copy)]
#[repr(C, align(4096))]
pub struct PageTable {
    pub entries: [u64; ENTRIES_PER_TABLE],
}

impl PageTable {
    pub const fn new() -> Self {
        Self { entries: [0; ENTRIES_PER_TABLE] }
    }
    pub fn index(virtual_address: u64, level: usize) -> usize {
        ((virtual_address >> (12 + level * 9)) & 0x1FF) as usize
    }
}

pub const PTE_PRESENT: u64 = 1 << 0;
pub const PTE_WRITABLE: u64 = 1 << 1;
pub const PTE_USER: u64 = 1 << 2;
pub const PTE_WRITE_THROUGH: u64 = 1 << 3;
pub const PTE_CACHE_DISABLE: u64 = 1 << 4;
pub const PTE_ACCESSED: u64 = 1 << 5;
pub const PTE_DIRTY: u64 = 1 << 6;
pub const PTE_HUGE: u64 = 1 << 7;
pub const PTE_GLOBAL: u64 = 1 << 8;
pub const PTE_NO_EXECUTE: u64 = 1 << 63;
pub const PTE_ADDR_MASK: u64 = 0x000F_FFFF_FFFF_F000;

/// Map a 4 KiB page. Allocates intermediate tables from the frame allocator
/// on demand. Returns 0 on success, negative on failure.
pub fn map_page(root: *mut PageTable, virtual_address: u64, physical_address: u64, flags: u64) -> i32 {
    if root.is_null() {
        return -1;
    }
    let root = unsafe { &mut *root };
    let p4_idx = PageTable::index(virtual_address, 3);
    let p3_idx = PageTable::index(virtual_address, 2);
    let p2_idx = PageTable::index(virtual_address, 1);
    let p1_idx = PageTable::index(virtual_address, 0);

    // Walk/create P3
    if root.entries[p4_idx] == 0 {
        let frame = crate::physical::alloc_frame();
        match frame {
            Some(addr) => {
                unsafe { core::ptr::write_bytes(addr as *mut u8, 0, PAGE_SIZE as usize) };
                root.entries[p4_idx] = addr | PTE_PRESENT | PTE_WRITABLE | PTE_USER;
            }
            None => return -2,
        }
    }
    let p3_table = (root.entries[p4_idx] & PTE_ADDR_MASK) as *mut PageTable;
    let p3 = unsafe { &mut *p3_table };

    if p3.entries[p3_idx] == 0 {
        let frame = crate::physical::alloc_frame();
        match frame {
            Some(addr) => {
                unsafe { core::ptr::write_bytes(addr as *mut u8, 0, PAGE_SIZE as usize) };
                p3.entries[p3_idx] = addr | PTE_PRESENT | PTE_WRITABLE | PTE_USER;
            }
            None => return -3,
        }
    }
    let p2_table = (p3.entries[p3_idx] & PTE_ADDR_MASK) as *mut PageTable;
    let p2 = unsafe { &mut *p2_table };

    if p2.entries[p2_idx] == 0 {
        let frame = crate::physical::alloc_frame();
        match frame {
            Some(addr) => {
                unsafe { core::ptr::write_bytes(addr as *mut u8, 0, PAGE_SIZE as usize) };
                p2.entries[p2_idx] = addr | PTE_PRESENT | PTE_WRITABLE | PTE_USER;
            }
            None => return -4,
        }
    }
    let p1_table = (p2.entries[p2_idx] & PTE_ADDR_MASK) as *mut PageTable;
    let p1 = unsafe { &mut *p1_table };

    p1.entries[p1_idx] = (physical_address & PTE_ADDR_MASK) | flags | PTE_PRESENT;
    0
}

/// Unmap a 4 KiB page. Returns 0 on success.
pub fn unmap_page(root: *mut PageTable, virtual_address: u64) -> i32 {
    if root.is_null() {
        return -1;
    }
    let root = unsafe { &mut *root };
    let p4_idx = PageTable::index(virtual_address, 3);
    let p3_idx = PageTable::index(virtual_address, 2);
    let p2_idx = PageTable::index(virtual_address, 1);
    let p1_idx = PageTable::index(virtual_address, 0);

    if root.entries[p4_idx] == 0 { return -2; }
    let p3 = unsafe { &mut *((root.entries[p4_idx] & PTE_ADDR_MASK) as *mut PageTable) };
    if p3.entries[p3_idx] == 0 { return -3; }
    let p2 = unsafe { &mut *((p3.entries[p3_idx] & PTE_ADDR_MASK) as *mut PageTable) };
    if p2.entries[p2_idx] == 0 { return -4; }
    let p1 = unsafe { &mut *((p2.entries[p2_idx] & PTE_ADDR_MASK) as *mut PageTable) };
    p1.entries[p1_idx] = 0;
    0
}
