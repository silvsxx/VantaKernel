#include "kernel/ipc/ringbuf.h"
#include "kt/kt.h"

void ring_init(RingBuffer* r) {
    r->head = 0; r->tail = 0;
    for (int i = 0; i < RING_SIZE; ++i) r->buffer[i] = 0;
}

int ring_push(RingBuffer* r, vkt_u64 value) {
    vkt_u64 next = (r->head + 1) % RING_SIZE;
    if (next == r->tail) return -1; /* full */
    r->buffer[r->head] = value;
    __sync_synchronize();
    r->head = next;
    return 0;
}

int ring_pop(RingBuffer* r, vkt_u64* value) {
    if (r->head == r->tail) return -1; /* empty */
    *value = r->buffer[r->tail];
    __sync_synchronize();
    r->tail = (r->tail + 1) % RING_SIZE;
    return 0;
}
