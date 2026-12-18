/* Fleets, SC3.EXE 0x2D050-0x2D1DF: load_chunk_flee (the else arm of on_arrive stores the loaded
   value: `rec.on_arrive ? base + rec.on_arrive : (void *)rec.on_arrive`). */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

void load_chunk_flee(void)
{
    struct fleet_save rec;
    int i;
    struct ship_save srec;
    struct fleet *f;
    struct ship *s;

    for (i = 0; i < fleet_max; i++)
        fleet_destroy(i);
    free(fleet_array);
    load_read_raw(&fleet_max, 4);
    fleet_array = malloc(fleet_max * sizeof(struct fleet));
    memset(fleet_array, 0, fleet_max * sizeof(struct fleet));
    for (;;) {
        load_read_raw(&i, 4);
        if (i == -1)
            break;
        f = &fleet_array[i];
        load_read_raw(&rec, sizeof(rec));
        f->system = rec.system;
        f->planet = rec.planet;
        f->flags.w = rec.flags;
        f->target = rec.target;
        f->x = rec.x;
        f->y = rec.y;
        f->dx = rec.dx;
        f->dy = rec.dy;
        f->arrive = rec.arrive;
        f->depart = rec.depart;
        f->side = rec.side;
        f->on_arrive = rec.on_arrive ? (void *)((int)sub_010010 + rec.on_arrive) : (void *)rec.on_arrive;
        f->on_meet = rec.on_meet ? (void *)((int)sub_010010 + rec.on_meet) : 0;
    }
    for (;;) {
        load_read_raw(&i, 4);
        if (i == -1)
            break;
        load_read_raw(&srec, 4);
        s = fleet_add_ship(i, srec.type, srec.crew);
        s->b2 = srec.b2;
        s->kind = srec.kind;
    }
}
