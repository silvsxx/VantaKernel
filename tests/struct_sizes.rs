// Standalone (host) check of FFI struct sizes; run with: rustc --edition 2024 tests/struct_sizes.rs -o /tmp/ss && /tmp/ss
use std::mem::size_of;
#[repr(C)]
struct VktMemmapEntry { base: u64, length: u64, type_: u32 }
#[repr(C)]
struct VktMemmap { entries: *const VktMemmapEntry, count: u64 }
fn main() {
    assert_eq!(size_of::<VktMemmapEntry>(), 24);
    assert_eq!(size_of::<VktMemmap>(), 16);
    println!("OK: VktMemmapEntry={} VktMemmap={}", size_of::<VktMemmapEntry>(), size_of::<VktMemmap>());
}
