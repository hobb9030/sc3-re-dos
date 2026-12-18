/* The Kohr-Ah ship (weapons module), SC3.EXE 0x4EE90-0x4F40F: sub_04ee90, sub_04eef0,
   sub_04efd0, sub_04f050, sub_04f060, sub_04f0c0, sub_04f0f0, sub_04f160, sub_04f210, sub_04f3a0,
   sub_04f3d0. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9b0c[];
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
char ship_ai_weapon_would_hit(struct mobj *o, struct mobj *t, short r);

void sub_04ee90(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if (s->crew && ++s->special_reload > 8) {
        o->life = 1;
        o->flags |= 0x10;
        return;
    }
    o->life++;
    if (o->wait) {
        o->wait--;
        return;
    }
    entity_next_frame(o);
    o->flags |= 0x20;
    o->wait = 0;
}

void sub_04eef0(struct mobj *o)
{
    struct mobj *t;
    unsigned char a;
    int dx, dy;
    unsigned ax, ay;

    if (o->wait2 != 0) {
        o->wait2--;
    } else {
        if (!o->f43 && sub_049660(o, &a) < 0) {
            vec_zero(&o->vel);
            sub_04ee90(o);
            return;
        }
        t = o->f43;
        dx = t->old.x - o->old.x;
        dy = t->old.y - o->old.y;
        dx = coord_delta_wrap_x(dx);
        dy = coord_delta_wrap_y(dy);
        a = vec_angle_from_xy(dy, dx);
        ax = abs(dx) >> 16;
        ax *= ax;
        ay = abs(dy) >> 16;
        ay *= ay;
        if (ax + ay >= 0x100000) {
            vec_zero(&o->vel);
            sub_04ee90(o);
            return;
        }
        o->wait2 = 4;
        vec_set_polar(&o->vel, 0x80000, a);
    }
    sub_04ee90(o);
}

void sub_04efd0(struct mobj *o)
{
    int vx, vy;

    vec_get(&o->vel, &vx, &vy);
    vx /= 2;
    vy /= 2;
    vec_set_xy(&o->vel, vx, vy);
    if (abs(vx) < 0x10000 && abs(vy) < 0x10000)
        o->update = sub_04eef0;
    sub_04ee90(o);
}

void sub_04f050(struct mobj *o)
{
    entity_next_frame(o);
    o->flags |= 0x20;
}

void sub_04f060(struct mobj *o, struct mobj *by, struct hitpt at)
{
    projectile_impact(o, by, at);
    if (o->flags & 0x10) {
        o->flags &= ~0x70;
        o->flags |= 0x60;
        o->life = 5;
        entity_set_class(o, 4);
        entity_set_sprite_set(o, 0x30);
        o->update = sub_04f050;
    }
}

void sub_04f0c0(struct mobj *o)
{
    if (!(SHIP_STATE(o->owner) & 8)) {
        o->update = sub_04efd0;
        o->life >>= 1;
    }
    sub_04ee90(o);
}

void sub_04f0f0(struct mobj *o)
{
    struct mobj *g;

    o->commit = 0;
    g = melee_object_new(dat_0a9b0c);
    *g = *o;
    g->old = g->pos;
    g->flags = g->flags & 0xF7D7 | 0x1000;
    melee_object_insert_before(g, o->owner->ent ? o->owner->ent->next : 0);
    o->life = 0;
}

unsigned char sub_04f160(struct mobj *o, struct mobj **out)
{
    struct missile m;
    struct mobj *e;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x50;
    m.speed = o->owner->f1c ? 0x40 : 0x40;
    m.hp = 10;
    m.mass = 4;
    m.life = 0x40;
    m.update = sub_04f0c0;
    m.wait2 = 9;
    m.sprite = 0x2F;
    m.f47 = 0;
    e = weapon_spawn_missile(&m);
    *out = e;
    if (e) {
        e->commit = sub_04f0f0;
        e->hit = sub_04f060;
        e->wait = 0;
        e->wait2 = 0;
    }
    return 1;
}

void sub_04f210(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;
    struct aitgt *t;
    struct mobj *p, *next;

    t = &a->threat;
    if (t->obj && t->mode == (char)2 && (t->obj->flags & 0x4000) && t->dist <= 8)
        t->mode = 0;
    sub_048c00(o, a, x);
    s = o->owner;
    s->keys &= ~0x10;
    if (s->special_wait == 0 && s->energy >= 0x15 && t->obj && t->dist <= 8)
        s->keys |= 0x10;
    t = &a->ship;
    if (!t->obj)
        return;
    for (p = (SHIP_STATE(s) & 8) ? o->next : 0; p; p = next) {
        next = p ? p->next : 0;
        if (p->life > 0x30 && (p->flags & 3) == (o->flags & 3)) {
            if (sub_0480a0(p, t->obj, p->life, 0x140) == 0)
                s->keys &= ~8;
            else if (s->weapon_wait == 0)
                s->keys |= 8;
            break;
        }
    }
    if (p)
        return;
    if (SHIP_STATE(s) & 8)
        s->keys &= ~8;
    else if (s->weapon_wait == 0 && ship_ai_weapon_would_hit(o, t->obj, 0x140))
        s->keys |= 8;
    if (s->special_wait == 0 && !(s->keys & 8) && t->dist <= 8 && (s->keys & 3) && s->energy >= 0x15)
        s->keys |= 0x10;
}

void sub_04f3a0(struct mobj *o)
{
    if (o->wait) {
        o->wait--;
        return;
    }
    entity_next_frame(o);
    o->wait = 2;
    o->flags |= 0x20;
}

void sub_04f3d0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    if (by->flags & 4)
        o->mass = 3;
    else
        o->mass = 0x32;
    projectile_impact(o, by, at);
}
