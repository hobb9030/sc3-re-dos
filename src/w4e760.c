/* The ninth ship of the weapons module, SC3.EXE 0x4E760-0x4E8EF: sub_04e760, sub_04e7f0. */
#include "mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_object_clear_owner(struct mobj *o);

unsigned char sub_04e760(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x50;
    m.speed = 0x78;
    m.hp = 0xC;
    m.mass = 4;
    m.life = 0xF;
    m.update = 0;
    m.wait2 = 1;
    m.sprite = 0x2A;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    return 1;
}

void sub_04e7f0(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
    struct aitgt *t;
    int ok;

    s = o->owner;
    t = &a->threat;
    if (t->obj && t->mode == (char)2) {
        if (!(t->obj->flags & 0x400)) {
            t->mode = 0;
        } else if (t->obj->mass || (t->obj->flags & 0x4000)) {
            t->dist >>= 1;
            if (t->dist == 0)
                t->dist = 1;
            if (t->obj->mass)
                t->obj = 0;
            else
                t->mode = 0;
        }
    }
    if (a->ship.obj && (q = a->ship.obj->owner) && !(q->side & 0x20)) {
        if (!(q->side & 0x2000))
            a->ship.mode = 0;
        else
            a->ship.mode = 2;
    }
    sub_048c00(o, a, x);
    if (s->special_wait == 0) {
        s->keys &= ~0x10;
        if (!(s->keys & 8)) {
            ok = entity_get_class(o) != (char)3 || entity_get_color(o);
            if (ok)
                s->keys |= 0x10;
        }
    }
}
