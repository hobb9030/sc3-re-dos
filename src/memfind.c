/* Memory manager, SC3.EXE 0x6B780 (see mem.h): the record of a block. */
#include "mem.h"

struct mblock *mem_find_block(unsigned addr)
{
    int i;
    struct mblock *r;

    r = 0;
    if (addr)
        for (i = 1; i < mem_nblocks; i++)
            if (addr == mem_blocks[i].addr) {
                r = &mem_blocks[i];
                break;
            }
    return r;
}
