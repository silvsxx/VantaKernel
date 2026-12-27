#pragma once
#include "kt/kt.h"

#define VRMP_MAX_REGIONS 256
#define VRMP_PERM_READ    (1 << 0)
#define VRMP_PERM_WRITE   (1 << 1)
#define VRMP_PERM_EXEC    (1 << 2)
#define VRMP_PERM_GUARD   (1 << 3)

struct VrmpRegion {
    vkt_u64 base;
    vkt_u64 size;
    vkt_u32 perms;
    vkt_u64 canary;
    int active;
};

void vrmp_init(void);
int vrmp_protect(vkt_u64 base, vkt_u64 size, vkt_u32 perms);
int vrmp_check(vkt_u64 addr, vkt_u32 access);
int vrmp_guard(vkt_u64 base, vkt_u64 size);
vkt_u64 vrmp_canary(vkt_u64 addr);
