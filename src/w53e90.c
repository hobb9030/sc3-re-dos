/* SC3.EXE 0x53E90-0x53F5F: sub_053e90. */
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

void sub_053e90(struct mobj *o)
{
    struct mship *s;
    struct laser l;
    struct mobj *p;

    s = o->owner;
    l.x = o->pos.x;
    l.y = o->pos.y;
    l.facing = o->wait2;
    l.dx = fixmul(0x1800000, fcos(l.facing));
    l.dy = fixmul(0x1800000, fsin(l.facing));
    l.flags = o->flags & 3 | 0x100;
    l.life = 4;
    l.color = 0xE;
    p = weapon_spawn_laser(&l);
    p->owner = s;
    melee_object_append(p);
    o->commit = 0;
    o->wait2 = 8;
    play_sfx(0xEC5, 1, 0);
}
