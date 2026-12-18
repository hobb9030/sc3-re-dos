/* Fleets, SC3.EXE 0x2C1F0-0x2C27F: set the side, strength (ships x the strength of the
   race), number of fleets of a side in a system. */
#include "fleet.h"

void fleet_set_side(int n, signed char side)
{
    struct fleet *f;

    f = fleet_get(n);
    if (f)
        f->side = side;
}

int fleet_strength(int n)
{
    struct fleet *f;
    signed char race;

    f = fleet_get(n);
    if (f) {
        race = fleet_get_ship_race(n);
        return res_dispatch(race, 0) * f->count;
    }
    return 0;
}

int fleet_count_at_system(short system, signed char side)
{
    int i, count;
    struct fleet *f;

    count = 0;
    for (i = 0; i < fleet_max; i++) {
        f = fleet_get(i);
        if (f && system == f->system && side == f->side)
            count++;
    }
    return count;
}
