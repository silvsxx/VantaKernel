#pragma once
#include "kt/kt.h"

void ata_init(void);
int ata_read_sector(vkt_u32 lba, void* buf);
int ata_write_sector(vkt_u32 lba, const void* buf);
