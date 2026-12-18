/* A ship of the weapons module, SC3.EXE 0x4FF90-0x500EF: sub_04ff90 (the phase shift: colours
   0x18..0x1D, class 3) and sub_0500e0 (its shared ret). `entity_set_class; o->life = 1;
   o->flags &= ~0x60; o->flags |= 0x20;` - flag operations right after another store go through
   a register, as in the original. */
#include "mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);

void sub_04ff90(struct mobj *o)
{
    struct mship *s;
    unsigned char c;

    s = o->owner;
    if (o->flags & 8)
        return;
    if (o->life > 1) {
        if (--o->life == 1) {
            entity_set_class(o, 4);
            o->life = 1;
            o->flags &= ~0x60;
            o->flags |= 0x20;
        } else {
            c = entity_get_color(o);
            if (s->special_reload == 0) {
                if (++c > 0x1D) {
                    c = 0x1C;
                    s->special_reload = 1;
                }
            } else if (--c < 0x18) {
                c = 0x19;
                s->special_reload = 0;
            }
            entity_set_color(o, c);
        }
    }
    if ((s->keys & 8) && s->energy >= 1) {
        entity_set_class(o, 4);
        o->life = 1;
        o->flags &= ~0x60;
        o->flags |= 0x20;
        return;
    }
    if (s->special_wait == 0 && (s->keys & 0x10) && o->life <= 2 && ship_add_energy(s, -2)) {
        if (o->life == 1) {
            o->flags |= 0x60;
            entity_set_color(o, 0x18);
            entity_set_class(o, 3);
            play_sfx(s->sfx[2], 1, 0);
        }
        o->life = 6;
        s->special_wait = 2;
    }
}

void sub_0500e0(void)
{
}
