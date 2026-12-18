/* The eleventh ship of the second weapons module, SC3.EXE 0x556C0-0x5577F: sub_0556c0,
   sub_055710, sub_055740, sub_055760, sub_055770. */
#include <stdlib.h>
#include "mship.h"

/* (hi:lo) / d: the 64-bit division of the original */
int div64(int lo, int hi, int d);
#pragma aux div64 = "idiv ebx" parm [eax] [edx] [ebx] value [eax] modify [edx];

void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void melee_object_free(struct mobj *o);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_0553c0(struct mobj *o);
void sub_0553f0(struct mobj *o);
void sub_055470(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_055490(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_0554c0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_055710(struct mobj *o);
void sub_0551c0(struct mobj *o);

void sub_0556c0(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -5)) {
        play_sfx(s->sfx[2], 1, 0);
        sub_0551c0(o);
        s->special_wait = 7;
    }
}

void sub_055710(struct mobj *o)
{
    if (o->wait2 && --o->wait2 == 0) {
        o->f43 = 0;
        vec_zero(&o->vel);
    }
}

void sub_055740(struct mobj *o)
{
    o->owner->turn_rate = 8;
    o->owner->energy = o->owner->max_energy = 0x18;
}

char sub_055760(void)
{
    return 10;
}

int sub_055770(void)
{
    return 1000;
}
