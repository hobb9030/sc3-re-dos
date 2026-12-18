/* SC3.EXE 0x2C3F0-0x2C5DF: fleet_update_all. */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

void fleet_update_all(void)
{
    int tx, y, x, speed, i, t, ty, dist, k, vx, vy, dx, dy, tgt;
    struct fleet *f, *g;
    struct fleet_planet *p;

    for (i = 0; i < fleet_max; i++) {
        f = fleet_get(i);
        if (!f || !f->flags.b.moving)
            continue;
        tgt = f->target;
        if (tgt == -1) {
            t = world_time - f->depart;
            f->x += fixmul(t, f->dx);
            f->y += fixmul(t, f->dy);
            if (world_time > f->arrive)
                fleet_arrive(i);
            else
                f->depart = world_time;
            continue;
        }
        g = &fleet_array[tgt];
        if (!g->flags.b.used || f->system != g->system) {
            f->target = -1;
            f->flags.b.moving = 0;
            continue;
        }
        speed = fleet_get_speed(i);
        x = f->x;
        y = f->y;
        g = &fleet_array[tgt];
        if (g->flags.b.at_planet) {
            p = planet_get(g->planet);
            tx = p->gx << 16;
            ty = p->gy << 16;
        } else {
            tx = g->x;
            ty = g->y;
        }
        dx = abs(tx - x);
        dy = abs(ty - y);
        if (dx <= 0x80000 && dy <= 0x80000) {
            fleet_meet(i, tgt);
            continue;
        }
        dist = vec_length(x, y, tx, ty);
        if (dist == 0)
            dist = 0x10000;
        k = fixdiv(speed, dist);
        vx = fixmul(tx - x, k);
        vy = fixmul(ty - y, k);
        t = world_time - f->depart;
        f->x += fixmul(t, vx);
        f->y += fixmul(t, vy);
        f->depart = world_time;
    }
}
