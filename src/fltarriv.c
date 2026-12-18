/* Fleets: fleet_transfer_ships (moves ships from one fleet to another up to a limit; an
   emptied fleet is destroyed) and fleet_arrive (a fleet reaches its planet: who else is there,
   the meeting hooks, the encounter, the first contact with a colony, the automatic battle).
   One file: the jump table of fleet_arrive's switch lies after fleet_transfer_ships. */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

/* The original tests and sets these flags through 16-bit bit-fields (`test byte ptr [m], imm`
   with ecx left free for the loop limit: the 8-bit bit-fields of fleet.h make wcc386 keep a
   byte register free and push the temporaries into esi/edi); fleet_update_all and fleet_meet
   (matched) use the 8-bit ones. */
union fleet_flags16 {
    unsigned short w;
    struct {
        unsigned short b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1;
        unsigned short orbiting : 1;    /* 0x0020 */
        unsigned short moving : 1;      /* 0x0040 */
        unsigned short at_planet : 1;   /* 0x0080 */
        unsigned short h0 : 7;
        unsigned short used : 1;        /* 0x8000 */
    } b;
};
#define FLAGS16(f) (((union fleet_flags16 *)&(f).flags)->b)


void fleet_transfer_ships(int from, int to, int max)
{
    struct fleet *f, *t;

    f = &fleet_array[from];
    t = &fleet_array[to];
    while (f->count > 0 && t->count < max)
        ship_transfer(f, t, f->ships);
    if (f->count == 0)
        fleet_destroy(from);
    else
        system_view_refresh_fleet_window(from);
    system_view_refresh_fleet_window(to);
}

void fleet_arrive(int n)
{
    struct fleet *g;
    int i;
    struct fleet *f;
    int player;
    int ally;
    int last;
    int enemy;
    short planet;
    struct fleet_colony *c;

    f = fleet_get(n);
    last = enemy = ally = player = -1;
    planet = f->planet;
    FLAGS16(fleet_array[n]).moving = 0;
    FLAGS16(fleet_array[n]).at_planet = 1;
    if (!fleet_test_flag(0, 0x40))
        system_view_sfx_stop();
    if (n == 0)
        orbit_enter_planet(planet);
    encounter_flag = 0;
    for (i = 0; i < fleet_max; i++) {
        g = &fleet_array[i];
        if (!FLAGS16(*g).used || FLAGS16(*g).orbiting || !FLAGS16(*g).at_planet)
            continue;
        if (!planet_same_system(g->planet, planet))
            continue;
        switch ((unsigned char)g->side) {
        case 0:
            player = i;
            break;
        case 1:
            ally = i;
            break;
        case 2:
        case 9:
            enemy = i;
            break;
        }
        last = i;
        if (i != n) {
            encounter_mark(i, n);
            if (g->on_meet && g->on_meet(i, n))
                return;
            encounter_mark(n, i);
            if (f->on_meet && f->on_meet(n, i))
                return;
            if (fleet_hook_c && fleet_hook_c(n, i))
                return;
        }
        if (player >= 0 && enemy >= 0)
            break;
    }
    encounter_fleet = -1;
    if (f->on_arrive && f->on_arrive(n, planet))
        return;
    if (fleet_hook_d && fleet_hook_d(n, planet))
        return;
    if (n == 0 && (c = colony_find(planet)) != 0) {
        first_contact_colony(c);
        return;
    }
    if (n == 0 && last > 0) {
        if (enemy > 0)
            last = enemy;
        else if (ally > 0)
            last = ally;
        encounter_start_dialog(last);
        return;
    }
    if (planet == fleet_array[0].planet && n != 0) {
        encounter_start_dialog(n);
        return;
    }
    if (dat_0b4880 && player > 0 && enemy > 0)
        battle_autoresolve(player, enemy);
}
