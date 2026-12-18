/* SC3.EXE 0x28210-0x283DF: digsite_collect, digsite_reset_planet, save_chunk_digs,
   load_chunk_digs. */
#include "digsite.h"

void digsite_collect(void)
{
    struct digsite *p;
    struct object_rec *o;

    p = digsite_get(digsite_find_by_planet(orbit_planet));
    if (p && p->flags.b.done && p->object != (signed char)-1) {
        object_consume(p->object);
        p->object = -1;
        p->flags.b.collected = 1;
        o = object_get(object_of_kind(p->kind));
        if (o) {
            o->amount += p->amount;
            p->amount = 0;
            ui_post_event(0x4000, 0x13);
        }
        play_sfx(0xF1A, 1, 0);
    }
}

void digsite_reset_planet(short planet)
{
    short n;

    n = digsite_find_by_planet(planet);
    if (n != -1) {
        digsite_set_flag(n, 2, 0);
        digsite_set_flag(n, 4, 0);
        digsite_set_flag(n, 1, 1);
    }
}

void save_chunk_digs(void)
{
    struct digsite_save s;
    int i;

    for (i = 0; i < 28; i++) {
        s.object = digsite_table[i].object;
        s.progress = digsite_table[i].progress;
        s.rate = digsite_table[i].rate;
        s.flags = digsite_table[i].flags.w;
        s.kind = digsite_table[i].kind;
        s.f13 = digsite_table[i].f13;
        s.amount = digsite_table[i].amount;
        save_write_raw(&s, 12);
    }
}

void load_chunk_digs(void)
{
    struct digsite_save s;
    int i;

    for (i = 0; i < 28; i++) {
        load_read_raw(&s, 12);
        digsite_table[i].object = s.object;
        digsite_table[i].progress = s.progress;
        digsite_table[i].rate = s.rate;
        digsite_table[i].flags.w = s.flags;
        digsite_table[i].kind = s.kind;
        digsite_table[i].f13 = s.f13;
        digsite_table[i].amount = s.amount;
    }
}
