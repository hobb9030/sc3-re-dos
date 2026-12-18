/* The eighth ship of the second weapons module, SC3.EXE 0x53E00-0x53E8F: sub_053e00. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9d20[], dat_0a9d30[];
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_053e90(struct mobj *o);
void sub_054310(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_0541c0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_0543c0(struct mobj *o);

unsigned char sub_053e00(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x64;
    m.speed = 0x50;
    m.hp = 10;
    m.mass = 6;
    m.life = 0x14;
    m.update = 0;
    m.wait2 = 8;
    m.sprite = 0x50;
    m.f47 = 0x51;
    *out = weapon_spawn_missile(&m);
    return 1;
}
