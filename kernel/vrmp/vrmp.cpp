#include "kernel/vrmp/vrmp.h"
#include "kt/kt.h"
#include "kt/spinlock.h"

static VrmpRegion regions[VRMP_MAX_REGIONS];
static Spinlock vrmp_lock;
static vkt_u64 canary_seed = 0xA5A5A5A5A5A5A5A5ULL;

void vrmp_init(void) {
    spinlock_init(&vrmp_lock);
    for (int i = 0; i < VRMP_MAX_REGIONS; ++i) regions[i].active = 0;
}

static int find_region(vkt_u64 addr) {
    for (int i = 0; i < VRMP_MAX_REGIONS; ++i) {
        if (regions[i].active && addr >= regions[i].base && addr < regions[i].base + regions[i].size) return i;
    }
    return -1;
}

int vrmp_protect(vkt_u64 base, vkt_u64 size, vkt_u32 perms) {
    spinlock_acquire(&vrmp_lock);
    int slot = -1;
    for (int i = 0; i < VRMP_MAX_REGIONS; ++i) {
        if (!regions[i].active) { slot = i; break; }
    }
    if (slot < 0) { spinlock_release(&vrmp_lock); return -1; }
    regions[slot].base = base;
    regions[slot].size = size;
    regions[slot].perms = perms;
    regions[slot].canary = canary_seed ^ base ^ size;
    regions[slot].active = 1;
    spinlock_release(&vrmp_lock);
    return 0;
}

int vrmp_check(vkt_u64 addr, vkt_u32 access) {
    int idx = find_region(addr);
    if (idx < 0) return -1; /* unknown region */
    if (!(regions[idx].perms & access)) return -2; /* permission denied */
    /* Canary check. */
    vkt_u64 expected = canary_seed ^ regions[idx].base ^ regions[idx].size;
    if (regions[idx].canary != expected) return -3; /* corruption */
    return 0;
}

int vrmp_guard(vkt_u64 base, vkt_u64 size) {
    return vrmp_protect(base, size, VRMP_PERM_GUARD);
}

vkt_u64 vrmp_canary(vkt_u64 addr) {
    int idx = find_region(addr);
    if (idx < 0) return 0;
    return regions[idx].canary;
}
