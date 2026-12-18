/* A copy of the seventh ship of the weapons module (w4d7a0.c), SC3.EXE 0x50120-0x5021F:
   sub_050120, sub_0501e0. */
#include "mship.h"

int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void entity_prev_frame(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
int vec_angle_from_xy(int y, int x);
void sub_0501e0(struct mobj *o);
void sub_050220(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_050120(struct mobj *o)
{
    short n;
    unsigned char a;

    if (o->mass > o->hp)
        o->life = o->hp * 13;
    else
        o->hp = (o->life * 10 + 129) / 130;
    o->mass = o->hp;
    n = 10 - (o->life + 12) / 13;
    if (n != (signed char)o->frame) {
        o->frame = n;
        o->flags |= 0x20;
    }
    if (o->wait > 0) {
        o->wait--;
    } else {
        a = o->vel.angle;
        if (sub_049660(o, &a) > 0)
            vec_set_polar(&o->vel, 0x400000, a);
        o->wait = 1;
    }
}

void sub_0501e0(struct mobj *o)
{
    if (o->life >= o->wait2)
        entity_next_frame(o);
    else
        entity_prev_frame(o);
    if (o->f43)
        o->pos = ((struct mobj *)o->f43)->pos;
    o->flags |= 0x20;
}
