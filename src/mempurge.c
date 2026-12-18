/* SC3.EXE 0x6B4D0-0x6B59F: mem_purge. */
#include "mem.h"

void mem_purge(int level, int need)
{
    int i, o, sz;
    struct mblock *b;
    void *p;

restart:
    for (i = 0; i < mem_nblocks; i++) {
        b = &mem_blocks[i];
        sz = b->size;
        if (sz < need / level)
            continue;
        if (b->flags & 0x10)
            continue;
        if (!(b->flags & 0x20))
            continue;
        o = b->owner;
        if (!mem_purge_fn[o])
            continue;
        if (b->flags & 0x80)
            p = &mem_handles[b->handle];
        else
            p = (void *)b->addr;
        if (mem_purge_fn[o](p)) {
            mem_compact();
            if (mem_largest_free() > need)
                return;
            goto restart;
        }
    }
}
