/* The fourth ship of the weapons module, SC3.EXE 0x4C050-0x4C41F: sub_04c050, sub_04c290,
   sub_04c310. */
#include <stdlib.h>
#include "mship.h"

char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void vec_add(struct mvec *v, int x, int y);
void vec_get(struct mvec *v, int *x, int *y);
void sub_04c420(struct mobj *o);
void sub_04c5f0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_04be30(struct mobj *o, struct mobj *e);
extern char dat_0a99f4[];
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_draw_world_line(int x1, int y1, int x2, int y2, int color);
int vec_angle_from_xy(int y, int x);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);

void sub_04c050(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
    struct aitgt *t;
    int dx, dy, adx, ady;
    unsigned char ang;

    s = o->owner;
    adx = -1;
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
        } else {
            a->ship.mode = 1;
        }
    }
    sub_048c00(o, a, x);
    s->keys &= ~0x10;
    t = &a->ship;
    q = t->obj ? t->obj->owner : 0;
    if (s->special_wait == 0 && t->obj && t->dist < 50 || q && (q->side & 0x2000)) {
        dx = coord_delta_wrap_x(o->pos.x - t->obj->pos.x);
        adx = abs(dx) >> 16;
        dy = coord_delta_wrap_y(o->pos.y - t->obj->pos.y);
        ady = abs(dy) >> 16;
        ang = vec_angle_from_xy(dy, dx);
        if ((t->dist < 15 || ang - t->obj->vel.angle + 0x20 < 0x40) && ang - o->facing + 0x20 < 0x40)
            s->keys |= 0x10;
    }
    if (s->weapon_wait == 0 && t->obj) {
        if (adx == -1) {
            adx = abs(coord_delta_wrap_x(o->pos.x - t->obj->pos.x)) >> 16;
            ady = abs(coord_delta_wrap_y(o->pos.y - t->obj->pos.y)) >> 16;
        }
        if (adx <= 100 && ady <= 100 && adx * adx + ady * ady <= 10000 && !(q->side & 0x2000)) {
            s->keys |= 8;
            if (s->regen_wait < 8)
                s->keys &= ~0x10;
        }
    }
}

void sub_04c290(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    s->special_reload = 0;
    if (s->weapon_wait == 1 && entity_get_sprite_set_idx(o) == (char)0x1E) {
        o->hit = ship_on_hit;
        entity_set_sprite_set(o, 0x1D);
        play_sfx(s->sfx[0], 1, 0);
    }
    if (s->weapon_wait == 0 && (s->keys & 8) && s->energy >= 5)
        play_sfx(s->sfx[0], 1, 0);
}

void sub_04c310(struct mobj *o)
{
    struct mobj *t, *ship;
    struct mship *s;

    t = o->f43;
    s = o->owner;
    if (t) {
        switch (o->life) {
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
        case 15:
            entity_take_damage(t, 1);
            break;
        case 20:
            if (s)
                play_sfx(s->sfx[1], 1, 0);
            break;
        }
        if (s && (ship = s->ent) && s->crew > 0) {
            ship->pos.x = coord_wrap_x(t->pos.x + o->vel.x);
            ship->pos.y = coord_wrap_y(t->pos.y + o->vel.y);
            ship->facing = t->facing + o->facing;
            s->keys &= ~7;
            if (o->life == 1) {
                ship->hit = ship_on_hit;
                entity_set_sprite_set(ship, 0x1D);
            }
        }
    } else {
        o->life = 0;
        o->flags |= 0x10;
        if (s && (ship = s->ent)) {
            ship->hit = ship_on_hit;
            entity_set_sprite_set(ship, 0x1D);
        }
    }
}
