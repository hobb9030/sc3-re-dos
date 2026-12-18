/* The Chmmr ship, SC3.EXE 0x4A6D0-0x4A71F: sub_04a6d0. */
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
void sub_04a460(struct mobj *o);

void sub_04a6d0(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;

    sub_048c00(o, a, x);
    s = o->owner;
    s->keys &= ~0x10;
    if (s->special_wait == 0 && a->ship.obj && !(s->keys & 8) && a->ship.dist > 12
            && (unsigned char)(o->vel.angle - (unsigned char)(a->ship.obj->vel.angle + 0x80) + 0x40) > (unsigned char)0x80)
        s->keys |= 0x10;
}
