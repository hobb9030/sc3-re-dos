/* Colonies, SC3.EXE 0x2DA10-0x2DA8F: is the colony at the orbited planet the player's and
   working, colony flags. */
#include "colony.h"

char colony_is_player_active(void)
{
    struct colony *c;

    c = colony_find(orbit_planet);
    if (c && c->side == 0 && c->rate[0] > 0)
        return 1;
    return 0;
}

char colony_test_flag(short planet, unsigned short flag)
{
    struct colony *c;

    c = colony_find(planet);
    if (c && (c->flags & flag))
        return 1;
    return 0;
}

void colony_set_flag(short planet, unsigned short flag, char on)
{
    struct colony *c;

    c = colony_find(planet);
    if (c) {
        if (on)
            c->flags |= flag;
        else
            c->flags &= ~flag;
    }
}
