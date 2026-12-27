#include "kernel/slab/slab.h"
#include "kt/kt.h"

void slab_init(Slab* s) {
    s->used_count = 0;
    for (int i = 0; i < SLAB_CAPACITY / 32; ++i) s->free_mask[i] = 0;
    /* All free: set all bits. */
    for (int i = 0; i < SLAB_CAPACITY / 32; ++i) s->free_mask[i] = ~0u;
}

void* slab_alloc(Slab* s) {
    if (unlikely(s->used_count >= SLAB_CAPACITY)) return 0;
    for (int w = 0; w < SLAB_CAPACITY / 32; ++w) {
        if (s->free_mask[w]) {
            int bit = __builtin_ctz(s->free_mask[w]);
            s->free_mask[w] &= ~(1u << bit);
            ++s->used_count;
            return &s->objects[w * 32 + bit][0];
        }
    }
    return 0;
}

void slab_free(Slab* s, void* ptr) {
    if (unlikely(!ptr)) return;
    vkt_u64 off = (unsigned char*)ptr - (unsigned char*)s->objects;
    int idx = off / SLAB_OBJ_SIZE;
    if (idx < 0 || idx >= SLAB_CAPACITY) return;
    int w = idx / 32, b = idx % 32;
    s->free_mask[w] |= (1u << b);
    --s->used_count;
}
