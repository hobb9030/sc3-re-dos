/* The Chmmr ship, SC3.EXE 0x4AD80-0x4AFFF: sub_04ad80, sub_04add0, sub_04ade0, sub_04ae40,
   sub_04af70, sub_04afd0, sub_04afe0, sub_04aff0. */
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
void sub_04aaa0(struct mobj *o);
void sub_04abe0(struct mobj *o);

void sub_04ad80(struct mobj *o)
{
    struct mobj *e;

    if (o->wait2 != 0 || o->life == 0) {
        o->wait2--;
        return;
    }
    e = melee_object_new(dat_0a9968);
    melee_object_append(e);
    e->flags = o->flags & 3 | 0x448;
    e->on_death = sub_04abe0;
    e->f43 = o;
    e->owner = o->owner;
}

void sub_04add0(struct mobj *o, struct mobj *by, struct hitpt at)
{
}

void sub_04ade0(struct mobj *o)
{
    o->owner->side &= ~0x10;
    o->owner->side &= ~0x2000;
    o->life = 4;
    o->wait = 1;
    o->wait2 = 0;
    o->flags &= ~0x470;
    o->flags |= 0x460;
    entity_set_class(o, 0);
    o->update = sub_04a430;
    o->on_death = 0;
    o->commit = 0;
    o->hit = 0;
}

void sub_04ae40(struct mobj *o)
{
    struct mship *s;
    struct mobj *e;
    unsigned char a;
    int i, n;

    s = o->owner;
    o = s->ent;
    if (!o)
        return;
    for (i = 0; i < 3; i++) {
        e = melee_object_new(dat_0a9984);
        e->flags = o->flags & 3 | 0x508;
        a = (i * 0x100 + 1) / 3;
        e->life = 2;
        e->hp = 10;
        e->mass = 10;
        e->wait = a;
        e->old.x = o->pos.x + fixmul(0x1000000, fcos(a));
        e->old.y = o->pos.y + fixmul(0x1000000, fsin(a));
        e->update = sub_04aaa0;
        e->commit = sub_04ad80;
        e->on_death = sub_04ade0;
        e->owner = s;
        e->hit = sub_04add0;
        entity_set_class(e, 4);
        entity_set_sprite_set(e, 0x13);
        n = ((unsigned char *)e->f4c)[5];
        e->frame = melee_rand(0) % n;
        melee_object_append(e);
    }
}

void sub_04af70(struct mobj *o)
{
    struct mobj *e;

    e = melee_object_new(dat_0a9994);
    e->flags = o->flags & 3 | 0x548;
    e->life = 0x10;
    e->on_death = sub_04ae40;
    e->owner = o->owner;
    entity_set_class(e, 0);
    melee_object_append(e);
    o->owner->pre = 0;
}

void sub_04afd0(struct mobj *o)
{
    o->owner->turn_rate = 8;
}

char sub_04afe0(void)
{
    return 0x2A;
}

int sub_04aff0(void)
{
    return 1000;
}
