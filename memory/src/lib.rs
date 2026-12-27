#![no_std]

//! VantaKernel Rust memory subsystem (edition 2024).
//!
//! This crate is the authoritative memory management subsystem of
//! VantaKernel. It is compiled `#![no_std]` and exposes only a strict C ABI
//! (`extern "C"`) to the C++ kernel. Rust-native collections are never
//! exposed through FFI.

pub mod physical;
pub mod virtual_memory;
pub mod heap;
pub mod protection;
pub mod ffi;

use core::panic::PanicInfo;

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}
