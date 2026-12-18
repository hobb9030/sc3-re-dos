/* The second ship of the weapons module, SC3.EXE 0x4B420-0x4B8FF: sub_04b420, sub_04b4f0,
   sub_04b710, sub_04b720, sub_04b870, sub_04b8c0, sub_04b8e0, sub_04b8f0. */
#include "mship.h"

void vec_add(struct mvec *v, int x, int y);
void vec_get(struct mvec *v, int *x, int *y);
void sub_04b720(struct mobj *o);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void sub_04b420(struct mobj *o);

void sub_04b420(struct mobj *o)
{
    struct mship *s;
    struct missile m;
    struct mobj *e;
    int vx, vy;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing + 0x80;
    m.flags = o->flags & 3;
    m.dist = 0x4E;
    m.speed = 0x1E;
    m.hp = 2;
    m.mass = 0;
    m.life = 0x40;
    m.wait2 = 0;
    m.update = sub_04b720;
    m.sprite = 0x16;
    m.f47 = 0;
    e = weapon_spawn_missile(&m);
    e->owner = s;
    vec_get(&o->vel, &vx, &vy);
    vec_add(&e->vel, vx, vy);
    e->old.x -= vx;
    e->old.y -= vy;
    melee_object_append(e);
}

void sub_04b4f0(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
    struct aitgt *t;
    struct mobj *e;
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
    } else if (t->obj && (t->obj->flags & 0x4000)) {
        e = t->obj;
        if ((s->keys & 0x10) && sub_0480a0(e, o, 2, 0))
            s->keys &= ~0x10;
        else if (sub_0480a0(t->obj, o, t->obj->life / 2, 0))
            s->keys |= 0x10;
        t->dist >>= 1;
        if (t->dist == 0)
            t->dist = 1;
        v = 0;
    }
    if (s->keys & 0x10) {
        if (v) {
            if (o->life <= 2 && (v > 0 || t->obj) && t->dist <= 2
                    && (v > 0 || (t->obj->flags & 4) || sub_0480a0(t->obj, o, 2, 0))
                    && (unsigned)melee_rand(0) / 0x147 <= 0x32)
                s->keys &= ~0x10;
            t->obj = 0;
        }
    } else if (s->special_wait == 0) {
        s->keys |= 0x10;
    }
    t = &a->ship;
    if (t->obj && (q = t->obj->owner) && !(q->side & 0x20)) {
        if (!(q->side & 0x2000))
            t->mode = 0;
        else
            t->mode = 2;
    }
    sub_048c00(o, a, x);
}

void sub_04b710(void)
{
}

void sub_04b720(struct mobj *o)
{
    struct mship *s;
    struct mobj *ship;
    unsigned char d;
    int vx, vy;

    s = o->owner;
    ship = s->ent;
    if (!(SHIP_STATE(s) & 0x10)) {
        d = o->facing - ship->vel.angle;
        vec_get(&ship->vel, &vx, &vy);
        ship->facing = o->facing;
        ship->vel.angle = o->facing;
        ship->pos = o->pos;
        ship->vel.x = fixmul(vx, fcos(d)) - fixmul(vy, fsin(d));
        ship->vel.y = fixmul(vx, fsin(d)) + fixmul(vy, fcos(d));
        o->life = 0;
        o->flags |= 0x10;
        play_sfx(s->sfx[3], 1, 0);
        return;
    }
    if (++o->wait > 0x32) {
        o->wait = 0;
        play_sfx(0xE81, 1, 0);
    }
    o->life++;
    s->special_wait++;
}

void sub_04b870(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -4)) {
        play_sfx(s->sfx[2], 1, 0);
        sub_04b420(o);
        s->special_wait = s->special_reload;
    }
}

void sub_04b8c0(struct mobj *o)
{
    o->owner->weapon_cost = 3;
    o->owner->weapon_reload = 5;
}

char sub_04b8e0(void)
{
    return 0x28;
}

int sub_04b8f0(void)
{
    return 1000;
}
