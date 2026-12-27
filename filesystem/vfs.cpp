#include "filesystem/vfs.h"
#include "kt/kt.h"
#include "ffi/vanta_memory.h"

static VfsNode root_node;
static VfsNode pool[VFS_MAX_NODES];
static int pool_used = 0;

static VfsNode* alloc_node(void) {
    if (pool_used >= VFS_MAX_NODES) return 0;
    VfsNode* n = &pool[pool_used++];
    for (int i = 0; i < VFS_NAME_LEN; ++i) n->name[i] = 0;
    n->type = VFS_FILE;
    n->size = 0;
    n->data = 0;
    n->parent = 0;
    n->children = 0;
    n->next = 0;
    return n;
}

void vfs_init(void) {
    pool_used = 0;
    for (int i = 0; i < VFS_NAME_LEN; ++i) root_node.name[i] = 0;
    root_node.name[0] = '/';
    root_node.type = VFS_DIR;
    root_node.size = 0;
    root_node.data = 0;
    root_node.parent = 0;
    root_node.children = 0;
    root_node.next = 0;
}

VfsNode* vfs_create(const char* name, VfsType type, VfsNode* parent) {
    VfsNode* n = alloc_node();
    if (!n) return 0;
    int i = 0;
    while (name[i] && i < VFS_NAME_LEN - 1) { n->name[i] = name[i]; ++i; }
    n->name[i] = 0;
    n->type = type;
    n->parent = parent ? parent : &root_node;
    if (parent) {
        if (!parent->children) parent->children = n;
        else {
            VfsNode* c = parent->children;
            while (c->next) c = c->next;
            c->next = n;
        }
    }
    return n;
}

VfsNode* vfs_lookup(const char* path) {
    if (!path || path[0] != '/') return 0;
    VfsNode* cur = &root_node;
    /* skip leading slash */
    int i = 1;
    while (path[i]) {
        /* parse one component */
        char comp[VFS_NAME_LEN];
        int ci = 0;
        while (path[i] && path[i] != '/' && ci < VFS_NAME_LEN - 1) comp[ci++] = path[i++];
        comp[ci] = 0;
        if (path[i] == '/') ++i;
        if (ci == 0) continue;
        /* search children */
        VfsNode* c = cur->children;
        VfsNode* found = 0;
        while (c) {
            int j = 0;
            while (comp[j] && comp[j] == c->name[j]) ++j;
            if (!comp[j] && !c->name[j]) { found = c; break; }
            c = c->next;
        }
        if (!found) return 0;
        cur = found;
    }
    return cur;
}

int vfs_write(VfsNode* node, const void* data, vkt_u64 size) {
    if (!node || node->type != VFS_FILE) return -1;
    if (!node->data) {
        node->data = vanta_alloc(size ? size : 1);
        if (!node->data) return -1;
    }
    if (size > node->size && node->size > 0) {
        /* realloc not supported; truncate */
    }
    for (vkt_u64 k = 0; k < size; ++k) ((unsigned char*)node->data)[k] = ((const unsigned char*)data)[k];
    node->size = size;
    return 0;
}

vkt_u64 vfs_read(VfsNode* node, void* buf, vkt_u64 size) {
    if (!node || node->type != VFS_FILE || !node->data) return 0;
    vkt_u64 n = size < node->size ? size : node->size;
    for (vkt_u64 k = 0; k < n; ++k) ((unsigned char*)buf)[k] = ((const unsigned char*)node->data)[k];
    return n;
}
