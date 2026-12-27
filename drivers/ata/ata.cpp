#include "drivers/ata/ata.h"
#include "kt/kt.h"

void ata_init(void) { }

int ata_read_sector(vkt_u32 lba, void* buf) {
    (void)lba; (void)buf;
    return 0;
}

int ata_write_sector(vkt_u32 lba, const void* buf) {
    (void)lba; (void)buf;
    return 0;
}
