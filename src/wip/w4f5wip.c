/* The K'Tang ship (weapons module), drafts: sub_04f5e0 (0x4F5E0), sub_04f830 (0x4F830).
   sub_04f5e0: the address of out[i] (ebp*4) is formed earlier in the original; permute.py 10
   rounds - no gain.
   sub_04f830 matches (rewrite round, 24.11): `int dy, dx;` (dx gets the higher slot) and the
   missile fields stored as life, sprite, f47, update, wait2 (found by trying all 120 orders).
   Near round (24.11): sub_04f5e0: `*(out + i)`, a pointer local &out[i] at the top/middle/end
   of the loop, an int copy of i, i as unsigned/short - no gain (7). */
#include <stdlib.h>
#include "../mship.h"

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

unsigned char sub_04f5e0(struct mobj *o, struct mobj **out)
{
    struct missile m;
    unsigned char a;
    unsigned short i;
    int ox, oy;

    a = o->facing;
    m.facing = a;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0;
    m.speed = 0x50;
    m.hp = 1;
    m.mass = (o->owner->f1c ? 1 : 0) + 2;
    m.life = 0xC;
    m.update = 0;
    m.wait2 = 1;
    m.sprite = 0x35;
    m.f47 = 0;
    for (i = 0; i < 4; i++) {
        ox = dat_0c3264[i].x;
        oy = dat_0c3264[i].y;
        m.x = o->pos.x + fixmul(ox, fcos(a)) - fixmul(oy, fsin(a));
        m.y = o->pos.y + fixmul(ox, fsin(a)) + fixmul(oy, fcos(a));
        out[i] = weapon_spawn_missile(&m);
    }
    return 4;
}
