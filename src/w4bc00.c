/* A ship of the weapons module, SC3.EXE 0x4BC00-0x4BD1F: sub_04bc00, sub_04bc60, sub_04bcb0,
   sub_04bcc0, sub_04bcf0, sub_04bd00, sub_04bd10. */
#include <stdlib.h>
#include "mship.h"

struct mobj *melee_object_last(void);
void vec_get(struct mvec *v, int *x, int *y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int vec_angle_from_xy(int y, int x);
void sub_04bc00(struct mobj *o);
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04b9c0(struct mobj *o);

void sub_04bc00(struct mobj *o)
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
    vec_set_polar(&o->vel, 0xA00000, a);
}

void sub_04bc60(struct mobj *o, struct ai *a, int x)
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

void sub_04bcb0(void)
{
}

void sub_04bcc0(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0)
        sub_04b9c0(o);
}

void sub_04bcf0(struct mobj *o)
{
    o->owner->regen_reload = 3;
}

char sub_04bd00(void)
{
    return 0x28;
}

int sub_04bd10(void)
{
    return 1000;
}
