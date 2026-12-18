/* Colonies (see colony.h), SC3.EXE 0x2D6D0-0x2D7CF: the hook that may veto a new ship, the
   26 starting colonies (their planets get the race's values, three planets a flag). */
#include "colony.h"

void colony_set_hook(int (*hook)(struct colony *c))
{
    colony_hook = hook;
}

void colonies_init_scenario(void)
{
    unsigned i;
    struct colony *c;
    struct col_race *r;
    struct col_planet *p;

    colony_count = 0;
    for (i = 0; i < 26; i++) {
        c = colony_create(colony_init_table[i].planet, colony_init_table[i].race, colony_init_table[i].pop);
        c->a = colony_init_table[i].a;
        c->b = colony_init_table[i].b;
        if (colony_init_table[i].planet == 0x1CD)
            c->level[3] = 1;
        if (colony_init_table[i].pop > 0x78)
            c->level[0] = 2;
        r = race_get(colony_init_table[i].race);
        p = planet_get(colony_init_table[i].planet);
        p->p10 = r->r9;
        p->p14 = r->rd;
        p->p18 = r->r5;
    }
    planet_set_flag(0x147, 0x800, 1);
    planet_set_flag(0x1A2, 0x800, 1);
    planet_set_flag(0x389, 0x800, 1);
}
