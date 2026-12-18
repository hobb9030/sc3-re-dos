/* A ship of the weapons module, SC3.EXE 0x4B900-0x4B9BF: sub_04b900. */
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

unsigned char sub_04b900(struct mobj *o, struct mobj **out)
{
    struct mship *s;
    struct missile m;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x5A;
    m.speed = 0x50;
    m.hp = 1;
    m.mass = o->owner->f1c ? 2 : 2;
    m.life = 0xF;
    if (o->flags & 4)
        m.update = sub_04bc00;
    else
        m.update = 0;
    m.wait2 = 1;
    m.sprite = s->sprites[1];
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    (*out)->wait = 0;
    (*out)->f24 = 0;
    return 1;
}
