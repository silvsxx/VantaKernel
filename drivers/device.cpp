#include "drivers/device.h"
#include "kt/kt.h"

static Device* devices[MAX_DEVICES];
static int device_total = 0;
static vkt_u64 next_dev_id = 1;

void device_manager_init(void) {
    for (int i = 0; i < MAX_DEVICES; ++i) devices[i] = 0;
    device_total = 0;
}

int device_register(Device* dev) {
    for (int i = 0; i < MAX_DEVICES; ++i) {
        if (!devices[i]) {
            dev->id = next_dev_id++;
            devices[i] = dev;
            ++device_total;
            return 0;
        }
    }
    return -1;
}

Device* device_find(const char* name) {
    if (!name) return 0;
    for (int i = 0; i < MAX_DEVICES; ++i) {
        if (devices[i]) {
            int j = 0;
            while (name[j] && devices[i]->name[j] && name[j] == devices[i]->name[j]) ++j;
            if (!name[j] && !devices[i]->name[j]) return devices[i];
        }
    }
    return 0;
}

int device_count(void) { return device_total; }
