#pragma once
#include "kt/kt.h"

void fat_init(void);
int fat_mount(void);
int fat_read_file(const char* name, void* buf, vkt_u64 max);
int fat_write_file(const char* name, const void* data, vkt_u64 size);
