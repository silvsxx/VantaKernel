# FFI

Strict C ABI between Rust and C++. extern "C" on both sides, #[repr(C)] structs,
explicitly sized integers. No unwinding across boundary. No Rust collections
exposed. See ffi/vanta_memory.h.
