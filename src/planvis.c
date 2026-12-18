/* SC3.EXE 0x2B8F0-0x2B9AF: planet_reset_visit, save_chunk_plan, load_chunk_plan. */
#include "planet.h"

void planet_reset_visit(short n)
{
    if (planet_get(n)) {
        colony_clear(n);
        digsite_reset_planet(n);
        planet_set_flag(n, 1, 1);
    }
}

void save_chunk_plan(void)
{
    unsigned i;

    for (i = 0; i < 1028; i++)
        save_write_raw(&planet_table[i].flags, 2);
}

void load_chunk_plan(void)
{
    unsigned i;

    for (i = 0; i < 1028; i++)
        load_read_raw(&planet_table[i].flags, 2);
}
