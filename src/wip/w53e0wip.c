/* The eighth ship of the second weapons module, drafts: sub_053e90 (0x53E90), sub_053f60
   (0x53F60), sub_0541c0 (0x541C0), sub_054310 (0x54310), sub_0543c0 (0x543C0).
   sub_053e90 matches (near round, 24.11): the angle is the laser's own field, `l.facing =
   o->wait2; fcos(l.facing)` - the byte at [esp+14h] was l.facing, not a spilled local (the
   draft also left l.facing unset).
   sub_054310 and sub_0541c0 match (24.11): the `o->flags |= 0x90` is written in each of the
   three arms (`else if (by->flags & 4)`, no goto) - the compiler merges the tails; sub_0541c0
   also needs `r = c + 0x40; g->hit = ...; l = c - 0x40;`, `(g->wait & 1) ? l : r`, `d > 0x80 ? r : l`
   and the declaration order `c, l, d, r, a` (search.py).
   sub_0543c0 (21 lines): the original keeps `a` in a stack slot and (unsigned short)a in esi
   (c in ecx); wcc386 here keeps a and its conversion in cx. Tried (rewrite round, 24.11): a
   separate loop angle `b`, `a = facing; a += 0x80`, `a1 = a; a1 += 0x20`, an explicit
   `unsigned short`/`short`/`unsigned` copy for fcos/fsin, `unsigned short a`, search.py over
   declarations (1500 random orders with and without `b`, and with the copy `u`; best kept),
   permute.py 8 rounds -
   only the slot order of d1/d2/o improved (31 -> 21). */
#include <stdlib.h>
#include "../mship.h"

extern char dat_0a9d20[], dat_0a9d30[];
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_053e90(struct mobj *o);
void sub_054310(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_0541c0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_0543c0(struct mobj *o);

void sub_053f60(struct mobj *o)
{
    int ax, ay;
    int dx, dy;
    struct mship *s;
    struct mobj *t;
    unsigned char a, follow;

    o->owner->special_reload++;
    if (400 - o->life <= 6 || (o->flags & 0x20))
        return;
    s = o->owner;
    a = o->facing;
    follow = 1;
    if ((((unsigned char)o->life & 1) || o->f43 || sub_049660(o, &a) >= 0) && (s->crew == 0 || o->life >= 0x7D)) {
        o->flags |= 0x100;
    } else if (s->crew) {
        dy = s->ent->old.y;
        dx = s->ent->old.x - o->old.x;
        dy -= o->old.y;
        dx = coord_delta_wrap_x(dx);
        dy = coord_delta_wrap_y(dy);
        a = ((unsigned short)vec_angle_from_xy(dy, dx) + 8) / 16 * 16;
        o->flags &= ~0x100;
        follow = 0;
    }
    t = o->f43;
    if (o->wait2 > 0)
        o->wait2--;
    if (t) {
        dx = t->old.x - o->old.x;
        dy = t->old.y - o->old.y;
        dx = coord_delta_wrap_x(dx);
        dy = coord_delta_wrap_y(dy);
        ax = abs(dx) >> 16;
        ay = abs(dy) >> 16;
        if (o->wait2 == 0 && (unsigned)(ax * ax + ay * ay) < 0x14400) {
            o->wait2 = vec_angle_from_xy(dy, dx);
            o->commit = sub_053e90;
        }
        if (follow) {
            a = t->facing;
            if (o->wait & 1) {
                dx += fixmul(0xF00000, fcos(a - 0x40));
                dy += fixmul(0xF00000, fsin(a - 0x40));
            } else {
                dx += fixmul(0xF00000, fcos(a + 0x40));
                dy += fixmul(0xF00000, fsin(a + 0x40));
            }
            a = vec_angle_from_xy(dy, dx);
        }
    }
    o->flags |= 0x20;
    o->facing = (a + 8) / 16 * 16;
    vec_set_polar(&o->vel, 0x400000, a);
}

void sub_0543c0(struct mobj *o)
{
    struct mship *s;
    int c, vx;
    unsigned char a, a2;
    int sn, d3;
    struct mobj *d;
    int d1, d2;
    unsigned char a1;
    int vy;
    short n;

    s = o->owner;
    a = o->facing + 0x80;
    c = fixmul(0x880000, fcos(a));
    sn = fixmul(0x880000, fsin(a));
    n = (s->crew > 2 ? 1 : 0) + 1;
    a1 = a + 0x20;
    d1 = c - sn;
    a2 = a - 0x20;
    d2 = sn - c;
    d3 = sn + c;
    while (--n != (short)-1) {
        d = melee_object_new(dat_0a9d30);
        ship_add_crew(s, -1);
        melee_object_append(d);
        d->hp = 1;
        d->mass = 0;
        d->wait2 = 7;
        d->flags = o->flags & 3 | 0x4508;
        d->life = 400;
        entity_set_class(d, 4);
        entity_set_sprite_set(d, 0x52);
        d->update = sub_053f60;
        d->commit = 0;
        d->hit = sub_0541c0;
        d->on_death = 0;
        d->old = o->pos;
        d->f47 = 7;
        if (n == 1) {
            a = a1;
            d->wait = 1;
            d->old.x += d1;
            d->old.y += d3;
        } else {
            a = a2;
            d->wait = 2;
            d->old.x += d3;
            d->old.y += d2;
        }
        vx = fixmul(0x400000, fcos(a));
        vy = fixmul(0x400000, fsin(a));
        vec_set_xy(&d->vel, vx, vy);
        d->owner = s;
        d->old.x -= vx;
        d->old.y -= vy;
    }
}
