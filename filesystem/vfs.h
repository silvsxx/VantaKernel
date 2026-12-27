#pragma once
#include "kt/kt.h"

/* Minimal VFS node interface. */
typedef enum { VFS_FILE, VFS_DIR } VfsType;

struct VfsNode {
    char name[64];
    VfsType type;
    vkt_u64 size;
    vkt_u64* data;
};

void vfs_init(void);
