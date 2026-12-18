/* SC3.EXE 0x2B700-0x2B82F: planet_index_in_system, planet_same_system, planet_format_name,
   planet_get_x, planet_remap_id, planet_is_visited. */
#include "planet.h"

int planet_index_in_system(short n)
{
    if (n < 0)
        return -1;
    return n - planet_prev_visible(n);
}

char planet_same_system(short a, short b)
{
    if (a >= 0 && b >= 0 && planet_prev_visible(a) == planet_prev_visible(b))
        return 1;
    return 0;
}

char *planet_format_name(short n)
{
    short sys;
    int idx;

    sys = planet_get_system(n);
    if (sys >= 0) {
        sprintf(planet_name_buf, dat_0a8914, *system_get(sys), planet_ordinal_in_system(n),
                (idx = planet_index_in_system(n)) ? idx + 0x60 : 0);
    } else
        *(struct err8 *)planet_name_buf = dat_0a891c;
    return planet_name_buf;
}

int planet_get_x(short n)
{
    if (n < 0 || n >= 1028u)
        return 0;
    return planet_table[n].x;
}

short planet_remap_id(short id)
{
    int i;

    for (i = 0; 7 > i; i++)
        if (id == planet_remap[i].from)
            return planet_remap[i].to;
    return id;
}

char planet_is_visited(short n)
{
    return planet_test_flag(n, 0x100);
}
