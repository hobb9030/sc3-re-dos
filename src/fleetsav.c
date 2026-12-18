/* Fleets, SC3.EXE 0x2CEB0-0x2D04F: the FLEE save chunk (fleets, then their ships;
   handlers relative to the start of the code). */
#include "fleet.h"

void save_chunk_flee(void)
{
    struct fleet_save rec;
    int i;
    struct ship_save srec;
    struct fleet *f;
    struct ship *s;

    save_write_raw(&fleet_max, 4);
    for (i = 0; i < fleet_max; i++) {
        f = fleet_get(i);
        if (f) {
            save_write_raw(&i, 4);
            rec.system = f->system;
            rec.planet = f->planet;
            rec.flags = f->flags.w;
            rec.target = f->target;
            rec.x = f->x;
            rec.y = f->y;
            rec.dx = f->dx;
            rec.dy = f->dy;
            rec.arrive = f->arrive;
            rec.depart = f->depart;
            rec.side = f->side;
            rec.on_arrive = f->on_arrive ? (int)f->on_arrive - (int)sub_010010 : 0;
            rec.on_meet = f->on_meet ? (int)f->on_meet - (int)sub_010010 : 0;
            save_write_raw(&rec, sizeof(rec));
        }
    }
    i = -1;
    save_write_raw(&i, 4);
    for (i = 0; i < fleet_max; i++) {
        for (s = 0; (s = fleet_ship_next(i, s)) != 0;) {
            save_write_raw(&i, 4);
            srec.type = s->type;
            srec.crew = s->crew;
            srec.b2 = s->b2;
            srec.kind = s->kind;
            save_write_raw(&srec, 4);
        }
    }
    i = -1;
    save_write_raw(&i, 4);
}
