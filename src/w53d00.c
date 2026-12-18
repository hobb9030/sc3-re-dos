/* The seventh ship of the second weapons module, SC3.EXE 0x53D00-0x53DFF: sub_053d00,
   sub_053d50, sub_053db0, sub_053de0, sub_053df0. */
#include <stdlib.h>
#include "mship.h"

struct srect {
    short x0, y0, x1, y1;
};

extern char dat_0a9cd8[], dat_0a9ce8[];
int coord_delta_wrap_x(int d);
unsigned isqrt32(unsigned n);
short *entity_get_sprite_rect(struct mobj *o, struct srect *r);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_049f30(struct mobj *o);
void sub_049fd0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_053b90(struct mobj *o);

void sub_053d00(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;
    struct mobj *e;

    sub_048c00(o, a, x);
    if (!a->ship.obj)
        return;
    s = o->owner;
    if (!(a->ship.obj->owner->side & 0x40) && s->special_wait == 0 && a->ship.obj->owner->crew > 1 && a->ship.dist <= 14)
        s->keys |= 0x10;
    else
        s->keys &= ~0x10;
}

void sub_053d50(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -5)) {
        play_sfx(0xEC1, 1, 0);
        sub_053b90(o);
        s->special_wait = s->special_reload;
    }
}

void sub_053db0(struct mobj *o)
{
    o->owner->regen_reload = 4;
    o->owner->special_reload = 0xE;
    o->owner->energy = o->owner->max_energy = 0x18;
}

char sub_053de0(void)
{
    return 0x2A;
}

int sub_053df0(void)
{
    return 1000;
}
