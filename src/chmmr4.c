/* SC3.EXE 0x4AAA0-0x4ABDF: sub_04aaa0. */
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

void sub_04aaa0(struct mobj *o)
{
    struct mship *s;
    struct mobj *t;
    int dx, dy;
    unsigned ax, ay;
    unsigned char a;

    o->life++;
    entity_next_frame(o);
    o->flags |= 0x20;
    o->wait += 4;
    s = o->owner;
    t = s->ent;
    if (!t)
        return;
    s->side |= 0x10;
    dx = fixmul(0x1000000, fcos(o->wait)) + t->pos.x - o->old.x;
    dy = fixmul(0x1000000, fsin(o->wait)) + t->pos.y - o->old.y;
    dx = coord_delta_wrap_x(dx);
    dy = coord_delta_wrap_y(dy);
    ax = abs(dx) >> 16;
    ay = abs(dy) >> 16;
    if (ax * ax + ay * ay <= 0x6400)
        vec_set_xy(&o->vel, dx, dy);
    else {
        a = vec_angle_from_xy(dy, dx);
        vec_set_xy(&o->vel, fixmul(0xA00000, fcos(a)), fixmul(0xA00000, fsin(a)));
    }
}
