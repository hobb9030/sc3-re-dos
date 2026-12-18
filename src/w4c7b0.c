/* The fifth ship of the weapons module, SC3.EXE 0x4C7B0-0x4CACF: sub_04c7b0, sub_04c8e0,
   sub_04c9f0, sub_04ca30, sub_04ca90, sub_04cab0, sub_04cac0. */
#include "mship.h"

int sub_0497f0(struct mobj *o, unsigned char *ang);
void sub_048c00(struct mobj *o, struct ai *a, int x);

unsigned char sub_04c7b0(struct mobj *o, struct mobj **out)
{
    struct missile m;
    struct mobj t;
    unsigned char a;
    int r;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x2A;
    m.speed = 0x50;
    m.hp = 1;
    m.mass = 1;
    m.life = o->owner->f1c ? 15 : 10;
    m.update = 0;
    m.wait2 = 1;
    m.sprite = 0x23;
    m.f47 = 0;
    t = *o;
    t.life = 10;
    a = t.facing;
    t.vel.x = fixmul(0xA00000, fcos(a));
    t.vel.y = fixmul(0xA00000, fsin(a));
    r = sub_0497f0(&t, &a);
    if (r > 0)
        m.facing += r;
    *out = weapon_spawn_missile(&m);
    return 1;
}

void sub_04c8e0(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
    struct aitgt *t;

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
    if (a->ship.obj && (q = a->ship.obj->owner)) {
        if (!(q->side & 0x20)) {
            if (!(q->side & 0x2000))
                a->ship.mode = 0;
            else
                a->ship.mode = 2;
        }
    }
    sub_048c00(o, a, x);
    if (s->special_wait == 0) {
        s->keys &= ~0x10;
        if (s->crew < s->max_crew && s->energy >= 2 && (!a->ship.obj || a->ship.dist > 24) && !(s->keys & 8))
            s->keys |= 0x10;
        else
            s->keys &= ~0x10;
    }
}

void sub_04c9f0(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->crew < s->max_crew || s->special_wait > 0) {
        s->flags &= ~8;
        s->keys &= ~8;
    }
}

void sub_04ca30(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && s->crew < s->max_crew && ship_add_energy(s, -2)) {
        play_sfx(s->sfx[2], 1, 0);
        ship_add_crew(s, 1);
        s->special_wait = s->special_reload;
    }
}

void sub_04ca90(struct mobj *o)
{
    o->owner->regen_reload = 5;
    o->owner->max_energy = o->owner->energy = 0x14;
}

char sub_04cab0(void)
{
    return 0x28;
}

int sub_04cac0(void)
{
    return 1000;
}
