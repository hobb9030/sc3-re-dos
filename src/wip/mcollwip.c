/* Battle collisions, drafts: melee_check_collision (0x3D140) - whether two objects meet during
   this frame. The kinds of their classes (class_collision_kind, or-ed) choose the test - 4: both
   are moved along their velocities in steps * 6 sixths of a frame and their sprite frames compared
   pixel by pixel (melee_sprites_overlap); 6: the object of class 2 (a beam or a fast shot) is a
   ray from its old position along its velocity, cut by the sprite box of the other, in steps * 4
   quarters of a frame (melee_ray_hit_test; unless the other is of class 1 the ray object is moved
   to the point hit); other kinds never collide. Coordinates are 16.16, the arena wraps at 10000
   units: a pair more than 5000 units apart is brought together by adding 10000 to the whole part
   of the smaller coordinate (a 16-bit add to the high word in the original). The result is 0, or
   the step (in whole frames, rounded up) at which they touched; 1 when the boxes swept during the
   frame meet and one of them has no sprite frame.
   State: behaves as the original (objects close together, real sprite sets: 600 runs, 93% of
   the instructions); 80 lines differ (from 239). Found by matching the shapes: the switch has a
   separate `case 2: return 0;` (the original keeps its `cmp bl, 2` before the jump of default)
   on a `signed char` kind kept in bl; `a->f4b == (char)2` (a byte compare from memory); the two
   sprite boxes are one array, the box of `a` second (`[esp+8]`); the swept box of each object is
   set in two steps (`l = ax.v; ... call ...; l += x0 << 16;`: the loads before the call), three
   of the four values for each object; the two loops have their own boxes and their own
   `unsigned short` counters (the counters get the top slots, next to `steps`: smaller variables
   get higher addresses), compared as `(unsigned short)`; the declaration order then fixes most
   slots (a greedy search over it, then permute.py). Left: the registers of the four values of
   the swept box of `b` (the same code, the four variables rotated through ecx/esi/eax/edx), and
   three stack slots (x0 of the pixel loop, bx1, sa) in a cycle.
   Rewrite round (24.11): 173 -> 141 lines (--exact; the plain count rose 80 -> 90): the sums of
   the box of b in the order l, bt, r, tp (all 24 orders tried, also r = bx.v + x1 in one step),
   then `ar` declared after `r` (a greedy search over declaration moves, 2 rounds, ~1600
   variants each). In the original the final l and r of b are in other registers than their
   inputs (edi/ecx), tp and bt stay in place; the two `f4b` tests are byte compares
   (`cmp byte ptr [b+0x4b], 2` / `[a+0x4b], 1`).
   Tried (rewrite round, 24.11), all worse: `b->f4b != (char)2` and/or `a->f4b != (char)1`
   (byte compare as in the original, but the box of a changes completely: 342-489; the box code
   may need a fresh rewrite together with it), `(unsigned char)` constants, `(char)b->f4b`
   (no change); results of the MIN/MAX of b into other variables (x0, x1, y0, u0, rx0, new
   ones: 160-214); MIN(tp + v, tp) and other MIN forms; 7 forms of `j <= steps * 4`. */
#include <stdlib.h>
#include "../mship.h"

int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);

#pragma pack(1)
struct srect {
    short x0, y0, x1, y1;
};
union fix {                         /* a 16.16 coordinate and its whole part */
    int v;
    struct {
        unsigned short f;
        short i;
    } p;
};
#pragma pack()

extern unsigned char class_collision_kind[];

struct surface *entity_get_sprite_rect(struct mobj *o, struct srect *r);
int melee_sprites_overlap(int x0, int y0, int x1, int y1, int ax, int ay, struct surface *sa,
                          int bx, int by, struct surface *sb, struct hitpt *at);
int melee_ray_hit_test(int x0, int y0, int x1, int y1, int bx, int by, struct surface *s,
                       struct hitpt *at);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

int fixdiv(int a, int b);
#pragma aux fixdiv = "xor eax,eax" "shrd eax,edx,16" "sar edx,16" "idiv ebx" parm [edx] [ebx] value [eax] modify [edx];

unsigned short melee_check_collision(struct mobj *a, struct mobj *b, unsigned short steps, struct hitpt *at)
{
    int x1;
    struct surface *sa;
    int x0;
    struct surface *sb;
    struct srect r_[2];
    int y1;
    int ay0;
    int slope;
    int y0;
    int ax1;
    int bx0;
    int by0;
    struct mobj *t;
    int ay1;
    int by1;
    int ax0;
    int l;
    long tp;
    int ab;
    int r;
    int rx0;
    int at_;
    int ar;
    int bt;
    int al;
    int rx1;
    int ry0;
    int ry1;
    signed char kind;
    int u0;
    int v0;
    int u1;
    int v1;
    int bx1;
    unsigned short i;
    unsigned short j;
    union fix ay;
    union fix ax;
    union fix bx;
    union fix by;

    if (coord_delta_wrap_x(b->old.x - a->old.x) > 0x2710000)
        return 0;
    if (coord_delta_wrap_y(b->old.y - a->old.y) > 0x2710000)
        return 0;
    kind = class_collision_kind[a->f4b] | class_collision_kind[b->f4b];
    switch (kind) {
    case 2:
        return 0;
    case 4:
        break;
    case 6:
        if (a->f4b == (char)2) {
            t = a;
            a = b;
            b = t;
        }
        break;
    default:
        return 0;
    }
    ay.v = a->old.y;
    ax.v = a->old.x;
    bx.v = b->old.x;
    by.v = b->old.y;
    if (bx.v - ax.v > 0x13880000)
        ax.p.i += 10000;
    else if (ax.v - bx.v > 0x13880000)
        bx.p.i += 10000;
    if (by.v - ay.v > 0x13880000)
        ay.p.i += 10000;
    else if (ay.v - by.v > 0x13880000)
        by.p.i += 10000;

    r = ax.v;
    l = ax.v;
    tp = ay.v;
    sa = entity_get_sprite_rect(a, &r_[1]);
    l += r_[1].x0 << 16;
    tp += r_[1].y0 << 16;
    r += r_[1].x1 << 16;
    bt = ay.v + (r_[1].y1 << 16);
    al = MIN(l, l + a->vel.x);
    at_ = MIN(tp, tp + a->vel.y);
    ar = MAX(r, r + a->vel.x);
    ab = MAX(bt, bt + a->vel.y);
    r = l = bx.v;
    bt = by.v;
    sb = entity_get_sprite_rect(b, &r_[0]);
    l += r_[0].x0 << 16;
    bt += r_[0].y1 << 16;
    r += r_[0].x1 << 16;
    tp = by.v + (r_[0].y0 << 16);
    l = MIN(l, l + b->vel.x);
    tp = MIN(tp, tp + b->vel.y);
    r = MAX(r, r + b->vel.x);
    bt = MAX(bt, bt + b->vel.y);
    if (r < al || l > ar || bt < at_ || tp > ab)
        return 0;
    if (!sa || b->f4b != 2 && !sb)
        return 1;

    if (kind == 4) {
        for (i = 1; i <= steps * 6; i++) {
            ax1 = ax.v + (r_[1].x1 << 16);
            ax0 = ax.v + (r_[1].x0 << 16);
            bx0 = bx.v + (r_[0].x0 << 16);
            bx1 = bx.v + (r_[0].x1 << 16);
            if (ax0 <= bx1 && bx0 <= ax1) {
                ay1 = ay.v + (r_[1].y1 << 16);
                ay0 = ay.v + (r_[1].y0 << 16);
                by0 = by.v + (r_[0].y0 << 16);
                by1 = by.v + (r_[0].y1 << 16);
                if (ay0 <= by1 && by0 <= ay1) {
                    x0 = ax0 > bx0 ? ax0 : bx0;
                    y0 = ay0 > by0 ? ay0 : by0;
                    x1 = ax1 < bx1 ? ax1 : bx1;
                    y1 = ay1 < by1 ? ay1 : by1;
                    if ((int)melee_sprites_overlap(x0, y0, x1, y1, ax0, ay0, sa, bx0, by0, sb, at))
                        return (i + 5) / 6;
                }
            }
            ax.v += a->vel.x / 6;
            ay.v += a->vel.y / 6;
            bx.v += b->vel.x / 6;
            by.v += b->vel.y / 6;
        }
        return 0;
    }

    for (j = 1; j <= steps * 4; j++) {
        rx0 = ax.v + (r_[1].x0 << 16);
        rx1 = ax.v + (r_[1].x1 << 16);
        ry0 = (r_[1].y0 << 16) + ay.v;
        ry1 = ay.v + (r_[1].y1 << 16);
        u0 = bx.v;
        u1 = u0 + b->vel.x;
        v0 = by.v;
        v1 = v0 + b->vel.y;
        if (u1 == u0) {
            if (u0 < rx0 || u0 > rx1)
                goto next;
            if (v0 < ry0) {
                if (v1 < ry0)
                    goto next;
                v0 = ry0;
            } else if (v1 < ry0)
                v1 = ry0;
            if (v0 > ry1) {
                if (v1 > ry1)
                    goto next;
                v0 = ry1;
            } else if (v1 > ry1)
                v1 = ry1;
        } else {
            if (u0 < rx0 && u1 < rx0)
                goto next;
            if (u0 > rx1 && u1 > rx1)
                goto next;
            slope = fixdiv(v1 - v0, u1 - u0);
            if (u0 < rx0) {
                v0 += fixmul(slope, rx0 - u0);
                u0 = rx0;
            }
            if (u1 < rx0) {
                v1 += fixmul(slope, rx0 - u1);
                u1 = rx0;
            }
            if (u0 > rx1) {
                v0 -= fixmul(slope, u0 - rx1);
                u0 = rx1;
            }
            if (u1 > rx1) {
                v1 -= fixmul(slope, u1 - rx1);
                u1 = rx1;
            }
            if (v0 < ry0) {
                if (v1 < ry0)
                    goto next;
                u0 += fixdiv(ry0 - v0, slope);
                v0 = ry0;
            } else if (v1 < ry0) {
                u1 += fixdiv(ry0 - v1, slope);
                v1 = ry0;
            }
            if (v0 > ry1) {
                if (v1 > ry1)
                    goto next;
                u0 -= fixdiv(v0 - ry1, slope);
                v0 = ry1;
            } else if (v1 > ry1) {
                u1 -= fixdiv(v1 - ry1, slope);
                v1 = ry1;
            }
        }
        if (melee_ray_hit_test(u0, v0, u1, v1, rx0, ry0, sa, at)) {
            if (a->f4b != 1) {
                b->pos.x = at->x;
                b->pos.y = at->y;
                b->vel.x = at->x - bx.v;
                b->vel.y = at->y - by.v;
            }
            return (j + 3) / 4;
        }
next:
        ax.v += a->vel.x / 4;
        ay.v += a->vel.y / 4;
    }
    return 0;
}
