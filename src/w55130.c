/* The eleventh ship of the second weapons module, SC3.EXE 0x55130-0x554BF: sub_055130,
   sub_0551c0, sub_055270, sub_0553a0, sub_0553c0, sub_0553f0, sub_055470, sub_055490. */
#include <stdlib.h>
#include "mship.h"

/* (hi:lo) / d: the 64-bit division of the original */
int div64(int lo, int hi, int d);
#pragma aux div64 = "idiv ebx" parm [eax] [edx] [ebx] value [eax] modify [edx];

void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void melee_object_free(struct mobj *o);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_0553c0(struct mobj *o);
void sub_0553f0(struct mobj *o);
void sub_055470(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_055490(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_0554c0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_055710(struct mobj *o);

unsigned char sub_055130(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0;
    m.speed = 0;
    m.hp = 0x64;
    m.mass = 4;
    m.life = 4;
    m.update = sub_0553c0;
    m.wait2 = 0;
    m.sprite = 0x58;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    (*out)->hit = sub_055490;
    return 1;
}

void sub_0551c0(struct mobj *o)
{
    struct mship *s;
    struct missile m;
    struct mobj *p;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing + 0x80;
    m.flags = o->flags & 3 | 0x2000;
    m.dist = 0x64;
    m.speed = 0;
    m.hp = 0x64;
    m.mass = 6;
    m.life = 0xC8;
    m.update = sub_0553f0;
    m.wait2 = 0;
    m.sprite = 0x59;
    m.f47 = 0;
    p = weapon_spawn_missile(&m);
    p->hit = sub_0554c0;
    p->commit = sub_055710;
    p->wait = 0;
    p->owner = s;
    melee_object_insert_before(p, melee_object_first());
}

void sub_055270(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;
    struct aitgt *t;
    struct mobj *e;
    unsigned char ang;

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
    if (a->ship.obj && !(a->ship.obj->owner->side & 0x20))
        a->ship.mode = 0;
    sub_048c00(o, a, x);
    s->keys &= ~0x10;
    if (s->special_wait == 0 && (e = a->ship.obj) && a->ship.dist < 0x32) {
        ang = vec_angle_from_xy(coord_delta_wrap_y(o->pos.y - a->ship.obj->pos.y), coord_delta_wrap_x(o->pos.x - e->pos.x));
        if ((a->ship.dist < 15 || ang - a->ship.obj->vel.angle + 0x20 < 0x40) && ang - o->facing + 0x20 < 0x40)
            s->keys |= 0x10;
    }
}

void sub_0553a0(struct mobj *o)
{
    if (o->flags & 8)
        o->hit = sub_055470;
}

void sub_0553c0(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if (s && s->ent) {
        o->pos = s->ent->pos;
        o->facing = o->owner->ent->facing;
    }
}

void sub_0553f0(struct mobj *o)
{
    if (o->f43)
        ((struct mobj *)o->f43)->vel = o->vel;
    if (o->wait) {
        o->wait--;
        return;
    }
    if (o->life < 0x14) {
        entity_next_frame(o);
        o->wait = 0;
        o->flags |= 0x20;
        return;
    }
    if ((signed char)++o->frame > 0x17)
        o->frame = 0x14;
    o->wait = 0;
    o->flags |= 0x20;
}

void sub_055470(struct mobj *o, struct mobj *by, struct hitpt at)
{
    ship_on_hit(o, by, at);
}

void sub_055490(struct mobj *o, struct mobj *by, struct hitpt at)
{
    struct mobj *p;

    if (p = projectile_impact(o, by, at)) {
        melee_object_free(p);
        o->flags &= ~0x10;
    }
}
