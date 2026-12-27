#pragma once
#include "kt/kt.h"

/* Simple ramfs (in-memory filesystem). */
void ramfs_init(void);
int ramfs_create(const char* name, vkt_u64 size);
void* ramfs_read(const char* name);
int ramfs_write(const char* name, const void* data, vkt_u64 size);
