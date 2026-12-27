cmake_minimum_required(VERSION 3.16)
project(vantakernel VERSION 5.0.0 LANGUAGES NONE)

# ---------------------------------------------------------------------------
# Toolchain discovery.
#
# No absolute paths are hardcoded: every tool is looked up in PATH (and, on
# Windows, with the .exe suffix). The authoritative build is performed by
# scripts/build.sh; this file validates the toolchain and drives that script.
# ---------------------------------------------------------------------------

find_program(VANTA_CLANG   NAMES clang clang.exe)
find_program(VANTA_CLANGXX NAMES clang++ clang++.exe)
find_program(VANTA_LLD     NAMES ld.lld lld ld)
find_program(VANTA_OBJCOPY NAMES objcopy objcopy.exe llvm-objcopy)
find_program(VANTA_CARGO   NAMES cargo cargo.exe)
find_program(VANTA_RUSTC   NAMES rustc rustc.exe)
find_program(VANTA_RUSTUP  NAMES rustup rustup.exe)

foreach(_tool VANTA_CLANG VANTA_CLANGXX VANTA_LLD VANTA_OBJCOPY VANTA_CARGO VANTA_RUSTC VANTA_RUSTUP)
  if(NOT ${_tool})
    message(FATAL_ERROR "Required tool not found: ${_tool}")
  endif()
endforeach()

message(STATUS "VantaKernel 0.0.1")
message(STATUS "clang:        ${VANTA_CLANG}")
message(STATUS "clang++:      ${VANTA_CLANGXX}")
message(STATUS "lld:          ${VANTA_LLD}")
message(STATUS "objcopy:      ${VANTA_OBJCOPY}")
message(STATUS "cargo:        ${VANTA_CARGO}")
message(STATUS "rustc:        ${VANTA_RUSTC}")
message(STATUS "rustup:       ${VANTA_RUSTUP}")

# The build script discovers the Rust toolchain (the default rustup toolchain
# may not be installed; it uses an installed toolchain via RUSTUP_TOOLCHAIN).
add_custom_target(vantakernel ALL
  COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/scripts/build.sh
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  COMMENT "Building VantaKernel"
  VERBATIM
)

# Convenience: expose the toolchain for the verification steps.
set(VANTA_CLANG ${VANTA_CLANG} CACHE FILEPATH "clang")
set(VANTA_CLANGXX ${VANTA_CLANGXX} CACHE FILEPATH "clang++")
set(VANTA_LLD ${VANTA_LLD} CACHE FILEPATH "ld.lld")
set(VANTA_OBJCOPY ${VANTA_OBJCOPY} CACHE FILEPATH "objcopy")
set(VANTA_CARGO ${VANTA_CARGO} CACHE FILEPATH "cargo")
set(VANTA_RUSTC ${VANTA_RUSTC} CACHE FILEPATH "rustc")
