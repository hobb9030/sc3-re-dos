/* Colonies, SC3.EXE 0x2D990-0x2D9BF: delete the colony of a planet. */
#include "colony.h"

void colony_clear(short planet)
{
    struct colony *c;

    c = colony_find(planet);
    if (c) {
        c->planet = -1;
        c->race = -1;
        planet_set_flag(planet, 0x10, 0);
    }
}
