/* SC3.EXE 0x2B5C0-0x2B6BF: planet_get_min_y, planet_get_max_z, planet_get, planet_test_flag,
   planet_set_flag, planet_mark_explored, planet_get_system, planet_prev_visible. */
#include "planet.h"

int planet_get_min_y(void)
{
    return planet_min_y;
}

int planet_get_max_z(void)
{
    return planet_max_z;
}

struct planet *planet_get(short n)
{
    if (n < 0 || n > 1028u)
        return 0;
    return &planet_table[n];
}

char planet_test_flag(short n, unsigned short flag)
{
    struct planet *p;

    p = planet_get(n);
    if (p && (p->flags.w & flag))
        return 1;
    return 0;
}

void planet_set_flag(short n, unsigned short flag, char on)
{
    struct planet *p;

    p = planet_get(n);
    if (p) {
        if (on)
            p->flags.w |= flag;
        else
            p->flags.w &= ~flag;
    }
}

void planet_mark_explored(short n)
{
    planet_table[n].flags.b.explored = 1;
    system_mark_visited(planet_table[n].system);
}

int planet_get_system(short n)
{
    if (n < 0 || n >= 1028u)
        return -1;
    return planet_table[n].system;
}

short planet_prev_visible(short n)
{
    while (n > 0) {
        if (!planet_table[n].flags.b.moon)
            break;
        n--;
    }
    return n;
}
