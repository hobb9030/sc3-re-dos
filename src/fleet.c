/* Fleets (see fleet.h), SC3.EXE 0x2B9B0-0x2BC2F: the starting fleets of the scenario (table
   of 47 + 3 ships at every colony + a guard at every dig site), shutdown, the four hooks
   that the game installs, the size of the array. */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

void fleets_init_scenario(void)
{
    unsigned i;
    int k, fleet;
    short p;
    signed char race, race2;
    struct fleet_colony *c;
    struct fleet_digsite *d;
    short ds;

    fleet_max = 64;
    fleet_array = malloc(0xC00);
    memset(fleet_array, 0, fleet_max * sizeof(struct fleet));
    ship_pool_init();
    for (i = 0; i < 47; i++) {
        race = fleet_init_table[i].race;
        fleet = fleet_create(fleet_init_table[i].planet,
                             fleet_init_table[i].planet == (short)0x3E0 ? 1 : race_get_class(race));
        for (k = 0; k < fleet_init_table[i].count; k++)
            fleet_add_ship(fleet, race, -1);
        if (race == (signed char)0x15)
            fleet_set_handlers(fleet, 0, sub_011e70);
        if (race == (signed char)0x1C)
            fleet_set_handlers(fleet, 0, sub_011e80);
        if (race == (signed char)0x0E)
            fleet_set_flag(fleet, 0x200, 1);
        if (race == (signed char)4 && fleet_init_table[i].planet != (short)0x66)
            fleet_set_flag(fleet, 0x200, 1);
    }
    fleet_enter_system(0, 0x3D);
    for (p = 0; p < (short)0x404; p++) {
        c = colony_find(p);
        if (c) {
            race2 = c->side;
            fleet = fleet_create(p, race_get_class(race2));
            for (k = 0; k < 3; k++) {
                fleet_add_ship(fleet, race2, -1);
                if (race2 == (signed char)0x0D)
                    fleet_set_flag(fleet, 0x200, 1);
            }
        }
        ds = digsite_find_by_planet(p);
        if (ds >= 0) {
            d = digsite_get(ds);
            if (d && !d->collected)
                fleet_add_ship(fleet_create(p, 2), 4, -1);
        }
    }
}

void fleets_shutdown(void)
{
    int i;

    for (i = 0; i < fleet_max; i++)
        fleet_destroy(i);
    ship_pool_free();
}

void fleet_set_hook_a(char (*hook)(int fleet))
{
    fleet_hook_a = hook;
}

void fleet_set_hook_b(void (*hook)(int fleet, short system))
{
    fleet_hook_b = hook;
}

void fleet_set_hook_c(int (*hook)(int a, int b))
{
    fleet_hook_c = hook;
}

void fleet_set_hook_d(int (*hook)(int fleet, short planet))
{
    fleet_hook_d = hook;
}

int fleet_count(void)
{
    return fleet_max;
}
