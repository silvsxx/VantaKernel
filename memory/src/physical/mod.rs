//! Physical memory management.

pub const PAGE_SIZE: u64 = 4096;
pub const PAGE_SHIFT: u64 = 12;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
#[repr(C)]
pub struct Frame {
    pub number: u64,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Range {
    pub start: u64,
    pub end: u64,
}

impl Range {
    pub const fn new(start: u64, end: u64) -> Self {
        Self { start, end }
    }
    pub fn contains(&self, address: u64) -> bool {
        address >= self.start && address < self.end
    }
    pub fn is_empty(&self) -> bool {
        self.start >= self.end
    }
}

pub mod allocator;

pub use allocator::{alloc_frame, free_frame, free_count, init as init_allocator};
