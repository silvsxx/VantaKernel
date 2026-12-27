#include "filesystem/vfs.h"
#include "kt/kt.h"

static VfsNode root;

void vfs_init(void) {
    for (int i = 0; i < 64; ++i) root.name[i] = 0;
    root.name[0] = '/';
    root.type = VFS_DIR;
    root.size = 0;
    root.data = 0;
}
