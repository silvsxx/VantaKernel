#include "kernel/elf/elf.h"
#include "kt/kt.h"
#include "ffi/vanta_memory.h"

#define PT_LOAD 1

int elf_load(const void* image, vkt_u64* entry_out) {
    if (!image) return -1;
    const Elf64Header* eh = (const Elf64Header*)image;
    if (eh->e_ident[0] != 0x7F || eh->e_ident[1] != 'E' || eh->e_ident[2] != 'L' || eh->e_ident[3] != 'F') return -2;
    if (eh->e_machine != 0x3E) return -3; /* x86-64 */
    if (entry_out) *entry_out = eh->e_entry;
    /* Load segments. */
    for (int i = 0; i < eh->e_phnum; ++i) {
        const Elf64Phdr* ph = (const Elf64Phdr*)((const char*)image + eh->e_phoff + i * eh->e_phentsize);
        if (ph->p_type == PT_LOAD) {
            void* dst = (void*)ph->p_vaddr;
            const void* src = (const char*)image + ph->p_offset;
            /* Copy file bytes. */
            for (vkt_u64 j = 0; j < ph->p_filesz; ++j) ((unsigned char*)dst)[j] = ((const unsigned char*)src)[j];
            /* Zero bss. */
            for (vkt_u64 j = ph->p_filesz; j < ph->p_memsz; ++j) ((unsigned char*)dst)[j] = 0;
        }
    }
    return 0;
}
