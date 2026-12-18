/* Ships, SC3.EXE 0x2D1E0-0x2D6CC: a pool of 4000 ship records (type 0 = free, malloc when it
   is full), the list of ships of a fleet: add, move between fleets, split off a race,
   remove, walk, and the count of ships per side, system and race for the galaxy map. */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

void ship_pool_init(void)
{
    ship_pool_size = 4000;
    ship_pool = malloc(32000);
    memset(ship_pool, 0, ship_pool_size * sizeof(struct ship));
}

void ship_pool_free(void)
{
    free(ship_pool);
    ship_pool = 0;
    ship_pool_size = 0;
}

struct ship *ship_alloc(void)
{
    int i;
    struct ship *s;

    for (i = 0; i < ship_pool_size; i++)
        if (ship_pool[i].type == 0)
            break;
    if (i < ship_pool_size)
        s = &ship_pool[i];
    else
        s = malloc(sizeof(struct ship));
    memset(s, 0, sizeof(struct ship));
    return s;
}

struct ship *ship_free(struct ship *s)
{
    struct ship *next;

    next = s->next;
    memset(s, 0, sizeof(struct ship));
    return next;
}

void fleet_append_ship(struct fleet *f, struct ship *s)
{
    struct ship *p;

    p = f->ships;
    if (p) {
        while (p->next)
            p = p->next;
        p->next = s;
    } else {
        f->ships = s;
    }
    f->count++;
}

struct ship *fleet_add_ship(int n, signed char type, int crew)
{
    struct fleet *f;
    struct ship *s;

    s = 0;
    f = fleet_get(n);
    if (f) {
        s = ship_alloc();
        s->type = type;
        if (crew == -1)
            s->crew = res_dispatch(type, 0);
        else
            s->crew = crew;
        fleet_append_ship(f, s);
        if (f->planet == orbit_planet && orbit_planet != -1)
            ui_post_event(0x4000, 0x12);
    }
    return s;
}

void fleet_set_ships_race(int n, signed char race)
{
    struct ship *s;

    for (s = fleet_ship_next(n, 0); s; s = s->next)
        s->type = race;
}

int fleet_split_race(int n, signed char race)
{
    struct fleet *f, *g;
    struct ship *s, *next;
    int count, m;

    f = fleet_get(n);
    if (!f)
        return -1;
    count = 0;
    for (s = f->ships; s; s = s->next)
        if (s->type == race)
            count++;
    if (count == 0)
        return -1;
    if (count == f->count)
        return n;
    m = fleet_duplicate(n);
    g = fleet_get(m);
    if (!g)
        return n;
    for (s = f->ships; s; s = next) {
        next = s->next;
        if (s->type == race)
            ship_transfer(f, g, s);
    }
    return m;
}

void ship_transfer(struct fleet *from, struct fleet *to, struct ship *s)
{
    struct ship *p;

    p = to->ships;
    if (p) {
        while (p->next)
            p = p->next;
        p->next = s;
    } else {
        to->ships = s;
    }
    to->count++;
    if (s == from->ships) {
        from->ships = from->ships->next;
        from->count--;
    } else {
        for (p = from->ships; p; p = p->next)
            if (s == p->next) {
                p->next = p->next->next;
                from->count--;
                break;
            }
    }
    s->next = 0;
}

void fleet_move_ship(int from, int to, struct ship *s)
{
    struct fleet *f, *t;

    f = fleet_get(from);
    t = fleet_get(to);
    if (f && t)
        ship_transfer(f, t, s);
}

void ship_remove(int n, struct ship *s)
{
    struct fleet *f;
    struct ship *p;

    f = fleet_get(n);
    if (!f || !s)
        return;
    if (f->planet == orbit_planet && orbit_planet != -1)
        ui_post_event(0x4000, 0x12);
    if (s == f->ships) {
        f->ships = s->next;
        ship_free(s);
        f->count--;
    } else {
        for (p = f->ships; p; p = p->next)
            if (s == p->next)
                break;
        if (s == p->next) {
            p->next = s->next;
            ship_free(s);
            f->count--;
        }
    }
    if (f->count <= 0)
        fleet_destroy(n);
}

struct ship *fleet_ship_next(int n, struct ship *prev)
{
    struct fleet *f;

    f = fleet_get(n);
    if (!f)
        return 0;
    if (prev)
        return prev->next;
    return f->ships;
}

struct ship *fleet_find_ship_type3(void)
{
    struct ship *s;

    for (s = fleet_ship_next(0, 0); s; s = s->next)
        if (s->type == (signed char)3)
            break;
    return s;
}

char fleet_has_ship_of_race(int n, signed char race)
{
    struct ship *s;

    for (s = fleet_get(n)->ships; s; s = s->next)
        if (race == s->type && s->crew > (signed char)0)
            return 1;
    return 0;
}

unsigned char *fleet_tally_ships(void)
{
    unsigned char (*t)[132][29];
    int i;
    struct fleet *f;
    struct ship *s;
    unsigned char side;
    signed char race;
    short sys;

    t = malloc(4 * 132 * 29);
    if (t) {
        memset(t, 0, 4 * 132 * 29);
        for (i = 0; i < fleet_count(); i++) {
            f = fleet_get(i);
            if (!f)
                continue;
            side = f->side;
            s = f->ships;
            sys = f->system;
            for (; s; s = s->next) {
                race = s->type;
                switch (side) {
                case 0:
                    t[2][sys][race]++;
                    break;
                case 1:
                    t[1][sys][race]++;
                    break;
                case 2:
                    t[0][sys][race]++;
                    break;
                case 3:
                    t[3][sys][race]++;
                    break;
                }
            }
        }
    }
    return (unsigned char *)t;
}
