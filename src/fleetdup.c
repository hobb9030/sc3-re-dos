/* Fleets, SC3.EXE 0x2BD40-0x2BE6F: find a fleet of a side at a planet or create one,
   duplicate, clear and destroy a fleet, its arrive/meet handlers. */
#include <string.h>
#include "fleet.h"

int fleet_get_or_create(short planet, signed char side)
{
    int n;
    struct fleet *f;

    n = -1;
    for (;;) {
        n = fleet_find_next_by_planet(planet, n);
        if (n == -1) {
            n = fleet_create(planet, side);
            break;
        }
        f = fleet_get(n);
        if (side != f->side || f->flags.b.orbiting)
            continue;
        if (f->count < (unsigned char)25)
            break;
        if (n && f->count < (unsigned char)25)
            break;
    }
    return n;
}

int fleet_duplicate(int n)
{
    struct fleet *src, *dst;
    int m;

    src = fleet_get(n);
    if (!src)
        return -1;
    m = fleet_create(src->planet, src->side);
    dst = fleet_get(m);
    *dst = *src;
    dst->count = 0;
    dst->ships = 0;
    return m;
}

void fleet_clear(struct fleet *f)
{
    struct ship *s;

    if (f->planet == orbit_planet)
        ui_post_event(0x4000, 0x12);
    s = f->ships;
    while (s)
        s = ship_free(s);
    memset(f, 0, sizeof(struct fleet));
    f->target = -1;
}

void fleet_destroy(int n)
{
    struct fleet *f;

    f = fleet_get(n);
    if (f) {
        fleet_clear(f);
        system_view_refresh_fleet_window(n);
    }
}

void fleet_set_handlers(int n, void *on_arrive, void *on_meet)
{
    struct fleet *f;

    f = fleet_get(n);
    if (f) {
        f->on_arrive = on_arrive;
        f->on_meet = on_meet;
    }
}
