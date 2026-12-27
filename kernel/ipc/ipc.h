#pragma once
#include "kt/kt.h"

/* IPC message queue (fixed size). */
#define IPC_QUEUE_SIZE 16

struct IpcMessage {
    vkt_u64 sender;
    vkt_u64 type;
    vkt_u64 data[4];
};

struct IpcQueue {
    IpcMessage messages[IPC_QUEUE_SIZE];
    volatile vkt_u32 head;
    volatile vkt_u32 tail;
    volatile vkt_u32 count;
};

void ipc_queue_init(IpcQueue* q);
int ipc_send(IpcQueue* q, const IpcMessage* msg);
int ipc_recv(IpcQueue* q, IpcMessage* msg);
