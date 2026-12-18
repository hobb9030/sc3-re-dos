/* Weapons and projectiles, drafts: sub_049660 (0x49660, the nearest enemy for homing weapons:
   a flag variable and stack slots), sub_0497f0 (0x497F0, the same with a lead: the target's
   flight is stepped until a shot of the own speed would meet it; registers), sub_04a3e0
   (0x4A3E0: the owner in ebx and `mov eax, 1` before the mass store in the original; no local,
   chained stores, reloading s, the callee in this file, permute.py tried). projectile_impact is
   in projimp4.c.
   Rewrite round (24.11): sub_0497f0 called an undeclared `fixsq` (an implicit call of
   `fixsq_`, so neither equiv.py nor permute.py could run); it is now an inline pragma like
   fixmul (`imul eax`), which gives the original's squares - 89 -> 74 lines (the --exact count
   rises with it because the code before the next difference is now one instruction longer).
   Left in both: the side compare `(p->flags & 3) == (o->flags & 3)` - the original zero-extends
   the p side into another register (`xor edx,edx; mov dx,ax`; in sub_049660 the o side even
   goes through a stack slot), so it has one more live register there; then stack slots.
   sub_049660: 80 -> 63 lines with the `ok` int flag (as in sub_0497f0), `unsigned short a`,
   `*ang += cond ? f24 : -f24` and the declaration order from search.py; best_ang is in edi in
   the original but in a stack slot here (dy takes edi). Tried: separate variables for the
   wrapped dx/dy, the delta y computed before the wrap_x call, `(unsigned short)`/`(int)`/
   `(unsigned)` casts on the compare, the compare operands swapped, search.py (1500 orders
   each) - no further gain.
   Near round (24.11): sub_04a3e0: owner reloaded/kept in s in 6 forms, `(o->owner->mass = 2,
   1)` as the argument, a char local for the 1, the call inside a comma - all >= 5. */
#include <stdlib.h>
#include "../mship.h"


extern char dat_0a98e0[], dat_0a98e8[], dat_0a98d0[];

int sub_049660(struct mobj *o, unsigned char *ang);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void entity_play_animation(struct mobj *o);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);

int sub_04a3d0(char full);
void melee_draw_world_line(int x1, int y1, int x2, int y2, int color);
int coord_wrap_y(int y);
int coord_wrap_x(int x);
void vec_get(struct mvec *v, int *x, int *y);
/* the square of a 16.16 number: inline code of the original (like fixmul, one operand) */
int fixsq(int a);
#pragma aux fixsq = "imul eax" "shrd eax,edx,16" "adc eax,0" parm [eax] value [eax] modify [edx];

int sub_049660(struct mobj *o, unsigned char *ang)
{
    int best;
    struct mobj *p;
    int dy;
    int ok;
    unsigned short a;
    int dx;
    struct mobj *n;
    short best_ang;
    int d;

    best_ang = -1;
    best = 0;
    p = o->f43;
    if (p) {
        n = 0;
        goto examine;
    }
    for (p = melee_object_first(); p; p = n) {
        n = p ? p->next : 0;
        if (!(p->flags & 4))
            continue;
        if ((p->flags & 3) == (o->flags & 3))
            continue;
        ok = entity_get_class(p) != (char)3 || entity_get_color(p);
        if (!ok)
            continue;
    examine:
        if (!p->life)
            continue;
        if (p->owner->crew <= 0)
            continue;
        if (o->flags & 0x800) {
            dx = p->pos.x - o->pos.x;
            dy = p->pos.y - o->pos.y;
        } else {
            dx = p->old.x - o->old.x;
            dy = p->old.y - o->old.y;
        }
        dx = coord_delta_wrap_x(dx);
        dy = coord_delta_wrap_y(dy);
        a = (unsigned char)(vec_angle_from_xy(dy, dx) - *ang);
        d = abs(dx) + abs(dy);
        if (best == 0 || d < best) {
            best = d;
            o->f43 = p;
            best_ang = a;
        }
    }
    if (best_ang > 0) {
        if (best_ang == (short)0x80)
            *ang += (melee_rand(0) & 1) ? o->f24 : -o->f24;
        else if (best_ang < (short)0x80)
            *ang += o->f24;
        else
            *ang -= o->f24;
    }
    return best_ang;
}

int sub_0497f0(struct mobj *o, unsigned char *ang)
{
    int best;
    struct mobj *n;
    int ok;
    unsigned v2;
    int q;
    int vx;
    int oy;
    int dy;
    int d;
    int r;
    int i;
    struct mobj *p;
    int py;
    short best_ang;
    int dx;
    int px;
    int vy;
    int t;
    int ox;
    unsigned short a;

    if (o->flags & 0x800) {
        ox = o->pos.x;
        oy = o->pos.y;
    } else {
        ox = o->old.x;
        oy = o->old.y;
    }
    if (o->vel.x < 0x800000)
        v2 = fixsq(o->vel.x) >> 16;
    else
        v2 = (o->vel.x >> 16) * (o->vel.x >> 16);
    if (o->vel.y < 0x800000)
        v2 += fixsq(o->vel.y) >> 16;
    else
        v2 += (o->vel.y >> 16) * (o->vel.y >> 16);
    best = 0;
    best_ang = -1;
    p = o->f43;
    if (p) {
        n = 0;
        goto examine;
    }
    for (p = melee_object_first(); p; p = n) {
        n = p ? p->next : 0;
        if (!(p->flags & 4)) {
            if (!(o->flags & 4))
                continue;
            if (!(p->flags & 0xC000))
                continue;
        }
        if ((p->flags & 3) == (o->flags & 3))
            continue;
        ok = entity_get_class(p) != (char)3 || entity_get_color(p);
        if (!ok)
            continue;
    examine:
        if (!p->life)
            continue;
        if (p->owner->crew <= 0)
            continue;
        if (p->flags & 0x800) {
            px = p->pos.x;
            py = p->pos.y;
        } else {
            px = p->old.x;
            py = p->old.y;
        }
        vec_get(&p->vel, &vx, &vy);
        for (i = 1; (t = (unsigned short)i) <= 0x40; i++) {
            px = coord_wrap_x(px + vx);
            py = coord_wrap_y(py + vy);
            melee_draw_world_line(ox, oy, px, py, 0xE);
            dx = coord_delta_wrap_x(px - ox);
            dy = coord_delta_wrap_y(py - oy);
            q = abs(dx) >> 16;
            r = abs(dy) >> 16;
            if ((unsigned)(q * q + r * r) <= t * t * v2)
                break;
        }
        a = (unsigned char)(vec_angle_from_xy(dy, dx) - *ang);
        d = abs(dx) + abs(dy);
        if (best == 0 || d < best) {
            best = d;
            o->f43 = p;
            best_ang = a;
        }
    }
    if (best_ang > 0) {
        if (best_ang == (short)0x80)
            *ang = *ang + ((melee_rand(0) & 1) ? o->f24 : -o->f24);
        else if (best_ang < (short)0x80)
            *ang += o->f24;
        else
            *ang -= o->f24;
    }
    return best_ang;
}

void sub_04a3e0(struct mobj *o)
{
    char n;
    struct mship *s;

    s = o->owner;
    s->mass = 2;
    n = sub_04a3d0(1);
    o->owner->crew = n;
    o->owner->max_crew = n;
}
