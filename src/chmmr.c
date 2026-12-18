/* The Chmmr ship, SC3.EXE 0x4A420-0x4A6CF: sub_04a430, sub_04a460, sub_04a5e0. The module
   starts at 0x4A420 with the initialiser of the local colors[5] of sub_04a5e0 (wcc386 puts it in
   _TEXT before the first function), so sub_04a5e0 can only be in the file that starts the module.
   sub_04a460 (04.12, build/v/ss3/tyswp.py: a search over the types and the declaration order):
   the locals one per line in the order e, dx, dy, r, ax, ay, t, s, n, m and `long m` (was
   `unsigned m`) give the original registers and slots. m = isqrt32(n) - 0x6F is only the divisor
   of `(unsigned)melee_rand(0) % m`, which is unsigned either way. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9928[], dat_0a9940[], dat_0a9954[], dat_0a9984[], dat_0a9968[], dat_0a9994[];
extern short tractor_offsets[5];

struct mobj *melee_object_last(void);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void vec_add(struct mvec *v, int x, int y);
void vec_get(struct mvec *v, int *x, int *y);
int sub_049660(struct mobj *o, unsigned char *ang);

int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
unsigned isqrt32(unsigned n);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04a430(struct mobj *o);

void sub_04a430(struct mobj *o)
{
    if (o->wait > 0) {
        o->wait--;
        return;
    }
    entity_next_frame(o);
    o->wait = o->wait2;
    o->flags |= 0x20;
}

void sub_04a460(struct mobj *o)
{
    struct mobj *e;
    int dx;
    int dy;
    int r;
    int ax;
    int ay;
    struct mobj *t;
    struct mship *s;
    unsigned n;
    long m;
    unsigned char a;

    s = o->owner;
    s->special_wait = o->wait;
    t = s->ent;
    if (!t)
        return;
    dx = coord_delta_wrap_x(o->old.x - t->old.x);
    dy = coord_delta_wrap_y(o->old.y - t->old.y);
    ax = abs(dx) >> 16;
    ay = abs(dy) >> 16;
    n = ax * ax + ay * ay;
    if ((unsigned)melee_rand(0) / 0x147 <= 0x58 && n >= 0x3100) {
        e = melee_object_new(dat_0a9928);
        e->flags = o->flags & 3 | 0x548;
        e->wait = 0;
        e->wait2 = 0;
        e->life = 9;
        e->mass = 3;
        a = vec_angle_from_xy(dy, dx);
        m = isqrt32(n) - 0x6F;
        r = (unsigned)melee_rand(0) % m + 0x70;
        e->old.x = t->old.x + fixmul(r << 16, fcos(a));
        e->old.y = t->old.y + fixmul(r << 16, fsin(a));
        e->update = sub_04a430;
        e->owner = s;
        entity_set_class(e, 4);
        entity_set_sprite_set(e, 0x12);
        melee_object_append(e);
    }
}

int sub_04a5e0(struct mobj *o, struct mobj **out)
{
    unsigned char colors[5] = { 0x18, 0x17, 0x16, 0x15, 0x14 };
    struct mship *s;
    struct laser l;

    s = o->owner;
    l.facing = o->facing;
    l.x = o->pos.x;
    l.y = o->pos.y;
    l.dx = fixmul(0x3840000, fcos(l.facing));
    l.dy = fixmul(0x3840000, fsin(l.facing));
    l.flags = o->flags & 3 | 0x100;
    l.life = 0x1E;
    l.color = colors[s->special_wait];
    *out = weapon_spawn_laser(&l);
    (*out)->mass = 2;
    (*out)->on_death = sub_04a460;
    (*out)->wait = (s->special_wait + 1) % 5;
    return 1;
}
