/* A ship of the weapons module, SC3.EXE 0x4FE10-0x4FF8F: sub_04fe10. */
#include "mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);

void sub_04fe10(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
    struct aitgt *t;
    short v;

    s = o->owner;
    t = &a->threat;
    v = -1;
    if (t->obj && t->mode == (char)2) {
        v = 0;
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
            v = 1;
        }
    }
    if (s->special_wait == 0 && v) {
        if (o->life <= 2 && (v > 0 || t->obj) && t->dist <= 2
                && (v > 0 || (t->obj->flags & 4) || sub_0480a0(t->obj, o, 2, 0))
                && (melee_rand(0) & 3))
            s->keys |= 0x10;
        else
            s->keys &= ~0x10;
        t->obj = 0;
    }
    if (a->ship.obj && (q = a->ship.obj->owner) && !(q->side & 0x20)) {
        if (!(q->side & 0x2000))
            a->ship.mode = 0;
        else
            a->ship.mode = 2;
    }
    sub_048c00(o, a, x);
    if ((s->keys & 0x10) || s->energy < 3)
        s->keys &= ~8;
}
