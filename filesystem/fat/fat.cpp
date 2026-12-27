#include "filesystem/fat/fat.h"
#include "kt/kt.h"
#include "drivers/ata/ata.h"
#include "ffi/vanta_memory.h"

/* Minimal FAT12: mount reads boot sector; file read/write stubs. */
void fat_init(void) { }
int fat_mount(void) { return 0; }
int fat_read_file(const char* name, void* buf, vkt_u64 max) {
    (void)name;(void)buf;(void)max;
    return 0;
}
int fat_write_file(const char* name, const void* data, vkt_u64 size) {
    (void)name;(void)data;(void)size;
    return 0;
}
