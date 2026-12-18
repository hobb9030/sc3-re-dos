/* The eleventh ship of the second weapons module, drafts: sub_0554c0 (0x554C0). */
#include <stdlib.h>
#include "../mship.h"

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

void sub_0554c0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    unsigned char r;
    int f, vx, vy, k, x, snd;

    if (o->owner == by->owner || !(by->mass <= 100 ? 1 : 0))
        return;
    if (o->wait2 && by == o->f43) {
        o->wait2++;
        return;
    }
    if (by == o->f43)
        return;
    o->wait2 = 2;
    r = melee_rand(0);
    by->vel.angle += r;
    vy = by->vel.y;
    vx = by->vel.x;
    if (abs(vx) > 0x1F40000 || abs(vy) > 0x1F40000)
        k = (short)(melee_rand(0) & 0x7FF);
    else
        k = (short)(melee_rand(0) & 0xFFF);
    k -= 0x800;
    if (k < 0)
        f = div64(0, 1, (-k << 16) >> 10);
    else
        f = (k << 16) >> 10;
    if (by->flags & 0x400)
        by->facing += r;
    x = fixmul(vx, fcos(r)) - fixmul(vy, fsin(r));
    by->vel.x = fixmul(x, f);
    x = fixmul(vx, fsin(r)) + fixmul(vy, fcos(r));
    by->vel.y = fixmul(x, f);
    if ((by->flags & 0x400) || by->life == 1) {
        entity_take_damage(by, o->mass);
        if (by->hp)
            o->flags |= 0x80;
        snd = o->mass / 2 + 0xE76;
        if (snd >= 0xE79)
            snd = 0xE79;
        play_sfx(snd, 1, 0);
    }
    o->f43 = by;
    o->vel = by->vel;
}
