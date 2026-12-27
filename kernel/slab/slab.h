#pragma once
#include "kt/kt.h"
#include "ffi/vanta_memory.h"

/* Slab allocator for fixed-size objects (cache-friendly). */
#define SLAB_OBJ_SIZE 64
#define SLAB_CAPACITY 64

struct Slab {
    unsigned char objects[SLAB_CAPACITY][SLAB_OBJ_SIZE];
    vkt_u32 free_mask[SLAB_CAPACITY / 32];
    vkt_u32 used_count;
};

void slab_init(Slab* s);
void* slab_alloc(Slab* s);
void slab_free(Slab* s, void* ptr);
