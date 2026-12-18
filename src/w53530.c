/* The fifth ship of the second weapons module, SC3.EXE 0x53530-0x5364F: sub_053530, sub_053590,
   sub_0535e0, sub_0535f0, sub_053620, sub_053630, sub_053640. */
#include <stdlib.h>
#include "mship.h"

struct mobj *melee_object_last(void);
void vec_get(struct mvec *v, int *x, int *y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int vec_angle_from_xy(int y, int x);
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_053530(struct mobj *o);
void sub_0532f0(struct mobj *o);

void sub_053530(struct mobj *o)
{
    unsigned char a;

    a = o->facing;
    if (o->wait > 0) {
        o->wait--;
    } else {
        if (sub_049660(o, &a) > 0) {
            o->facing = a;
            o->flags |= 0x20;
        }
        o->wait = 0;
    }
    vec_set_polar(&o->vel, 0xC80000, a);
}

void sub_053590(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;

    s = o->owner;
    if (s->special_wait == 0 && (a->threat.obj && a->threat.dist <= 2 || a->ship.obj && a->ship.dist <= 4))
        s->keys |= 0x10;
    else
        s->keys &= ~0x10;
    a->threat.obj = 0;
    sub_048c00(o, a, x);
}

void sub_0535e0(void)
{
}

void sub_0535f0(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0)
        sub_0532f0(o);
}

void sub_053620(struct mobj *o)
{
    o->owner->regen_reload = 3;
}

char sub_053630(void)
{
    return 0x28;
}

int sub_053640(void)
{
    return 1000;
}
