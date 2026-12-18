/* SC3.EXE 0x2C6A0-0x2C87F: fleet_meet. */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

void fleet_meet(int a, int b)
{
    struct fleet *fa, *fb, *g;
    signed char sa, sb;
    int from, to, n;

    fa = &fleet_array[a];
    sa = fa->side;
    fb = &fleet_array[b];
    sb = fb->side;
    g = fb;
    fa->target = -1;
    fa->flags.b.moving = 0;
    if (fb->flags.b.at_planet) {
        fa->flags.b.at_planet = 1;
        fa->planet = fleet_array[b].planet;
    }
    if (fa->side == 0 && g->side == 0) {
        g->target = -1;
        g->flags.b.moving = 0;
        if (!g->flags.b.at_planet)
            g->planet = -1;
    }
    if (!fleet_test_flag(0, 0x40))
        system_view_sfx_stop();
    if (a == 0 && fa->flags.b.at_planet)
        orbit_enter_planet(fa->planet);
    encounter_mark(b, a);
    if (g->on_meet && g->on_meet(b, a))
        return;
    encounter_mark(a, b);
    if (fa->on_meet && fa->on_meet(a, b))
        return;
    if (fleet_hook_c && fleet_hook_c(a, b))
        return;
    encounter_fleet = -1;
    if (fa->flags.b.at_planet) {
        if (fa->on_arrive && fa->on_arrive(a, fa->planet))
            return;
        if (fleet_hook_d && fleet_hook_d(a, fa->planet))
            return;
    }
    if (a == 0)
        encounter_start_dialog(b);
    else if (sa != 0 && b == 0)
        encounter_start_dialog(a);
    else if (dat_0b4880 && (sa == 0 && sb == (signed char)2 || sa == (signed char)2 && sb == 0))
        battle_autoresolve(a, b);
    if (sa == sb) {
        n = 25;
        from = a;
        to = b;
        a = b ? a : a;      /* the original's dead `test ecx, ecx` */
        if (a == 0) {
            n = 25;
            from = b;
            to = a;
        }
        fleet_transfer_ships(from, to, n);
    }
}
