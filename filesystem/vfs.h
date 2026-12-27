#pragma once
#include "kt/kt.h"

#define VFS_MAX_NODES 64
#define VFS_NAME_LEN 32

typedef enum { VFS_FILE, VFS_DIR } VfsType;

struct VfsNode {
    char name[VFS_NAME_LEN];
    VfsType type;
    vkt_u64 size;
    void* data;
    struct VfsNode* parent;
    struct VfsNode* children;
    struct VfsNode* next;
};

void vfs_init(void);
VfsNode* vfs_create(const char* name, VfsType type, VfsNode* parent);
VfsNode* vfs_lookup(const char* path);
int vfs_write(VfsNode* node, const void* data, vkt_u64 size);
vkt_u64 vfs_read(VfsNode* node, void* buf, vkt_u64 size);
