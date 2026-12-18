/* The ninth ship of the second weapons module, SC3.EXE 0x54AB0-0x54C7F: sub_054ab0, sub_054b00,
   sub_054c40, sub_054c60, sub_054c70. */
#include "mship.h"

void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void sub_054ab0(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_054ab0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    if (o->life > 1 && (by->flags & 0x400) && by->mass)
        o->life += by->mass;
    ship_on_hit(o, by, at);
}

void sub_054b00(struct mobj *o)
{
    struct mship *s;
    unsigned char c;

    if (o->flags & 8)
        o->hit = sub_054ab0;
    s = o->owner;
    if (o->life > 2) {
        ship_add_energy(s, o->life - 2);
        play_sfx(0xEC8, 1, 0);
    }
    if (!(SHIP_STATE(s) & 0x10)) {
        s->special_wait = 0;
    } else if (s->special_wait % 6 == 0) {
        if (!ship_add_energy(s, -1)) {
            s->side &= 0xF7EF;
        } else if (s->special_wait == 0) {
            s->special_wait = s->special_reload;
            play_sfx(0xEC8, 1, 0);
        }
    }
    if (s->special_wait == 0) {
        entity_set_color(o, 0x78);
        o->life = 1;
        entity_set_class(o, 4);
        return;
    }
    if (s->weapon_wait == 0)
        s->weapon_wait++;
    c = entity_get_color(o);
    if (c >= 0x78) {
        c += 2;
        if (c > 0x7E)
            c = 0x2A;
    } else if (c < 0x2E) {
        if (++c == 0x2B)
            c = 0x2C;
    } else {
        c = 0x78;
    }
    entity_set_color(o, c);
    o->life = 2;
    entity_set_class(o, 3);
}

void sub_054c40(struct mobj *o)
{
    o->owner->energy = 0xF;
    o->owner->max_energy = 0x1E;
}

char sub_054c60(void)
{
    return 0x14;
}

int sub_054c70(void)
{
    return 1000;
}
