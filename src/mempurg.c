/* Memory manager, SC3.EXE 0x6B5A0 (see mem.h): purging with a growing level. */
#include "mem.h"

void mem_purge_until(unsigned need, int max_level)
{
    int level;

    for (level = 1; mem_largest_free() < need && level <= max_level; level += level)
        mem_purge(level, need);
}
