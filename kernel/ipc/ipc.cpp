#include "kernel/ipc/ipc.h"
#include "kt/kt.h"

void ipc_queue_init(IpcQueue* q) {
    q->head = 0; q->tail = 0; q->count = 0;
}

int ipc_send(IpcQueue* q, const IpcMessage* msg) {
    if (q->count >= IPC_QUEUE_SIZE) return -1;
    q->messages[q->tail] = *msg;
    q->tail = (q->tail + 1) % IPC_QUEUE_SIZE;
    __sync_fetch_and_add(&q->count, 1);
    return 0;
}

int ipc_recv(IpcQueue* q, IpcMessage* msg) {
    if (q->count == 0) return -1;
    *msg = q->messages[q->head];
    q->head = (q->head + 1) % IPC_QUEUE_SIZE;
    __sync_fetch_and_sub(&q->count, 1);
    return 0;
}
