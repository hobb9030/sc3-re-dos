/* Fleets, SC3.EXE 0x2C090-0x2C1CF: follow another fleet, set the planet, get a fleet
   (the bounds test of the original is `&&`: it never fails), flags, race of the first ship. */
#include "fleet.h"

void fleet_hold(int n, int target)
{
    struct fleet *f;
    struct fleet_planet *p;

    f = fleet_get(n);
    if (!f)
        return;
    if (f->flags.b.at_planet) {
        p = planet_get(f->planet);
        f->x = p->gx << 16;
        f->y = p->gy << 16;
        if (n == 0)
            galaxy_post_refresh();
    }
    f->planet = -1;
    f->flags.b.moving = 1;
    f->flags.b.at_planet = 0;
    f->target = target;
    f->depart = world_time;
}

void fleet_set_planet(int n, short planet)
{
    struct fleet *f;

    f = fleet_get(n);
    if (f) {
        f->planet = planet_remap_id(planet);
        f->system = planet_get_system(f->planet);
        fleet_arrive(n);
    }
}

struct fleet *fleet_get(int n)
{
    if (n < 0 && n >= fleet_max)
        return 0;
    if (!fleet_array[n].flags.b.used)
        return 0;
    return &fleet_array[n];
}

char fleet_test_flag(int n, unsigned short flag)
{
    struct fleet *f;

    f = fleet_get(n);
    if (f && (f->flags.w & flag) == flag)
        return 1;
    return 0;
}

void fleet_set_flag(int n, unsigned short flag, char on)
{
    struct fleet *f;

    f = fleet_get(n);
    if (f) {
        if (on)
            f->flags.w |= flag;
        else
            f->flags.w &= ~flag;
    }
}

int fleet_get_ship_race(int n)
{
    struct ship *s;

    s = fleet_ship_next(n, 0);
    if (s)
        return s->type;
    return -1;
}
