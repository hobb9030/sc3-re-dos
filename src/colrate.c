/* Colonies, SC3.EXE 0x2DBA0-0x2DC3F: side with the default priorities, side, race (the race
   of the colony and of its ships). */
#include "colony.h"

void colony_reset_priority(short planet, signed char side)
{
    struct colony *c;
    unsigned i;

    c = colony_find(planet);
    if (c) {
        c->side = side;
        for (i = 0; i < 12; i++)
            c->prio[i] = build_table[i].prio;
    }
}

signed char colony_get_side(short planet)
{
    struct colony *c;

    c = colony_find(planet);
    if (!c)
        return -1;
    return c->side;
}

signed char colony_get_race(short planet)
{
    struct colony *c;

    c = colony_find(planet);
    if (!c)
        return -1;
    return c->race;
}

void colony_set_race(short planet, signed char race)
{
    struct colony *c;

    c = colony_find(planet);
    if (c) {
        c->race = race;
        c->ship_race = race;
    }
}
