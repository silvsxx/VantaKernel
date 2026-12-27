#include "kernel/ramfs/ramfs.h"
#include "kt/kt.h"
#include "ffi/vanta_memory.h"

#define RAMFS_MAX_FILES 32
#define RAMFS_NAME_LEN 32

struct RamFile {
    char name[RAMFS_NAME_LEN];
    void* data;
    vkt_u64 size;
    int used;
};

static RamFile files[RAMFS_MAX_FILES];

void ramfs_init(void) {
    for (int i = 0; i < RAMFS_MAX_FILES; ++i) files[i].used = 0;
}

int ramfs_create(const char* name, vkt_u64 size) {
    for (int i = 0; i < RAMFS_MAX_FILES; ++i) {
        if (!files[i].used) {
            int j = 0;
            while (name[j] && j < RAMFS_NAME_LEN - 1) { files[i].name[j] = name[j]; ++j; }
            files[i].name[j] = 0;
            files[i].data = vanta_alloc(size ? size : 1);
            files[i].size = size;
            files[i].used = 1;
            return 0;
        }
    }
    return -1;
}

void* ramfs_read(const char* name) {
    for (int i = 0; i < RAMFS_MAX_FILES; ++i) {
        if (files[i].used) {
            int j = 0;
            while (name[j] && name[j] == files[i].name[j]) ++j;
            if (!name[j] && !files[i].name[j]) return files[i].data;
        }
    }
    return 0;
}

int ramfs_write(const char* name, const void* data, vkt_u64 size) {
    for (int i = 0; i < RAMFS_MAX_FILES; ++i) {
        if (files[i].used) {
            int j = 0;
            while (name[j] && name[j] == files[i].name[j]) ++j;
            if (!name[j] && !files[i].name[j]) {
                if (size > files[i].size) return -1;
                for (vkt_u64 k = 0; k < size; ++k) ((unsigned char*)files[i].data)[k] = ((const unsigned char*)data)[k];
                return 0;
            }
        }
    }
    return -1;
}
