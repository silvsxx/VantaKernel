#pragma once
#include "kt/kt.h"

#define MAX_DEVICES 32

typedef enum { DEV_CHAR, DEV_BLOCK, DEV_NET } DeviceType;

struct Device {
    char name[32];
    DeviceType type;
    vkt_u64 id;
    int (*read)(struct Device*, void* buf, vkt_u64 len);
    int (*write)(struct Device*, const void* buf, vkt_u64 len);
};

void device_manager_init(void);
int device_register(Device* dev);
Device* device_find(const char* name);
int device_count(void);
