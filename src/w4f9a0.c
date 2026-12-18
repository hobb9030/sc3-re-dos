/* The K'Tang ship (weapons module), SC3.EXE 0x4F9A0-0x4FD5F: sub_04f9a0, sub_04fae0,
   sub_04faf0, sub_04fc60, sub_04fcb0, sub_04fd20, sub_04fd40, sub_04fd50. */
#include <stdlib.h>
#include "mship.h"

struct offs {
    int x, y;
};

extern struct offs dat_0c3264[4];
extern char dat_0a9b3c[];
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04faf0(struct mobj *o);
void sub_04fcb0(struct mobj *o);
void sub_04f760(struct mobj *o);
void sub_04f830(struct mobj *o, struct mobj *e);

void sub_04f9a0(struct mobj *o, struct ai *a, int x)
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
    if (a->ship.obj && !(a->ship.obj->owner->side & 0x20)) {
        if (s->crew > 10)
            a->ship.mode = 2;
        else
            a->ship.mode = 1;
    }
    sub_048c00(o, a, x);
    s->keys &= ~0x10;
    if (s->special_wait == 0 && (e = a->ship.obj) && a->ship.dist < 0x32) {
        ang = vec_angle_from_xy(coord_delta_wrap_y(o->pos.y - a->ship.obj->pos.y), coord_delta_wrap_x(o->pos.x - e->pos.x));
        if ((a->ship.dist < 15 || ang - a->ship.obj->vel.angle + 0x20 < 0x40) && ang - o->facing + 0x20 < 0x40)
            s->keys |= 0x10;
    }
}

void sub_04fae0(struct mobj *o)
{
    o->owner->special_reload = 0;
}

void sub_04faf0(struct mobj *o)
{
    struct mship *s;
    struct mobj *e;
    int x, y, ok;
    unsigned lim, ax, ay;

    s = o->owner;
    if (s->crew && ++s->special_reload > 8) {
        sub_04f830(o, 0);
        return;
    }
    o->life++;
    vec_get(&o->vel, &x, &y);
    if (x || y) {
        x = x * 3 / 4;
        y = y * 3 / 4;
        if (abs(x) < 0x10000 && abs(y) < 0x10000)
            y = x = 0;
        vec_set_xy(&o->vel, x, y);
        lim = 0x10810;
    } else {
        lim = 0x42040;
    }
    e = melee_get_other_ship(s->ent);
    if (!e)
        return;
    ok = entity_get_class(e) != (char)3 || entity_get_color(e);
    if (!ok)
        return;
    x = e->pos.x - o->pos.x;
    y = e->pos.y - o->pos.y;
    x = coord_delta_wrap_x(x);
    y = coord_delta_wrap_y(y);
    ax = abs(x) >> 16;
    ay = abs(y) >> 16;
    if (ay * ay + ax * ax <= lim)
        sub_04f830(o, e);
}

void sub_04fc60(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -5)) {
        sub_04f760(o);
        s->special_wait = 4;
        play_sfx(s->sfx[2], 1, 0);
    }
}

void sub_04fcb0(struct mobj *o)
{
    struct mship *s;
    struct mobj *g;

    s = o->owner;
    o->commit = 0;
    g = melee_object_new(dat_0a9b3c);
    *g = *o;
    g->old = g->pos;
    g->flags = g->flags & 0xF7D7 | 0x1000;
    melee_object_insert_before(g, s->ent ? s->ent->next : 0);
    o->life = 0;
}

void sub_04fd20(struct mobj *o)
{
    o->owner->f1e = 2;
    o->owner->turn_rate = 8;
}

char sub_04fd40(void)
{
    return 0x14;
}

int sub_04fd50(void)
{
    return 1000;
}
