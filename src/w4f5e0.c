/* The K'Tang ship (weapons module), SC3.EXE 0x4F760-0x4F82F: sub_04f760. */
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

void sub_04f760(struct mobj *o)
{
    struct missile m;
    struct mobj *p;
    int vx, vy;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing + 0x80;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x6E;
    m.speed = 0x32;
    m.hp = 4;
    m.mass = 0;
    m.life = 0x40;
    m.update = sub_04faf0;
    m.wait2 = 0;
    m.sprite = 0x33;
    m.f47 = 0;
    p = weapon_spawn_missile(&m);
    if (p) {
        vec_get(&o->vel, &vx, &vy);
        vec_add(&p->vel, vx, vy);
        p->owner = o->owner;
        p->commit = sub_04fcb0;
        melee_object_append(p);
    }
}
