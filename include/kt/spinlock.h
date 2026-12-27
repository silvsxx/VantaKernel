#pragma once
#include "kt/kt.h"

struct Spinlock {
    volatile vkt_u32 locked;
} __attribute__((aligned(64)));

static inline void spinlock_init(Spinlock* l) { l->locked = 0; }
static inline void spinlock_acquire(Spinlock* l) {
    vkt_u32 backoff = 1;
    while (__sync_lock_test_and_set(&l->locked, 1)) {
        for (vkt_u32 i = 0; i < backoff; ++i) __asm__ volatile("pause");
        if (backoff < 1024) backoff <<= 1;
        while (l->locked) { __asm__ volatile("pause"); }
    }
    __sync_synchronize();
}
static inline void spinlock_release(Spinlock* l) {
    __sync_synchronize();
    __sync_lock_release(&l->locked);
}
static inline int spinlock_try_acquire(Spinlock* l) {
    return __sync_lock_test_and_set(&l->locked, 1) == 0;
}
