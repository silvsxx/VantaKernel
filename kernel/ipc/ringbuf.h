#pragma once
#include "kt/kt.h"

/* Lock-free SPSC ring buffer for IPC/performance. */
#define RING_SIZE 256

struct RingBuffer {
    vkt_u64 buffer[RING_SIZE];
    volatile vkt_u64 head;
    volatile vkt_u64 tail;
};

void ring_init(RingBuffer* r);
int ring_push(RingBuffer* r, vkt_u64 value);
int ring_pop(RingBuffer* r, vkt_u64* value);
