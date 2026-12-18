/* Colonies, SC3.EXE 0x2DA90-0x2DB9F: the rates of all colonies of a race adjusted or set, the rate of one colony (colony_adjust_rate_all_race found by permute.py). */
#include <stdlib.h>
#include <string.h>
#include "colony.h"

void colony_adjust_rate_all_race(signed char race, int delta)
{
    int i;
    struct colony *c;

    for (i = 0; colony_count > i; i++) {
        if (colony_list[i].race == race) {
            c = colony_find(colony_list[i].planet);
            if (c)
                colony_set_rate(colony_list[i].planet, 0, c->rate[0] + delta);
        }
    }
}

void colony_set_rate_all_race(signed char race, unsigned char which, unsigned char v)
{
    int i;

    for (i = 0; i < colony_count; i++)
        if (colony_list[i].race == race)
            colony_set_rate(colony_list[i].planet, which, v);
}

void colony_set_rate(short planet, unsigned char which, unsigned char v)
{
    struct colony *c;

    c = colony_find(planet);
    if (c) {
        switch (which) {
        case 0:
            c->rate[0] = v;
            break;
        case 3:
            c->rate[3] = v;
            break;
        case 1:
            c->rate[1] = v;
            break;
        case 2:
            c->rate[2] = v;
            break;
        }
    }
}
