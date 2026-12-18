/* Draft of ship_apply_thrust (SC3.EXE 0x46950-0x46C1F): accelerate along the facing up to the top
   speed; returns the thrust bits for SHIP_STATE (0x80 at top speed, 0xC0 turning the velocity).
   Wave 4 (24.11): 39 -> 8 lines (--exact). Behaviour fix: when the velocity already points along
   the facing, the original returns 0x80 whether or not it set the top speed (the old draft fell
   through to the turning code when o2 > m2). The two thrust differences are vec_add arguments
   (no dx/dy locals: that removes one stack slot, 0x3C -> 0x38); the declaration order is from
   a random search (2100 orders). Left: x/y (&-taken, vec_get) and m2 swap slots 0x14/0x10 (the
   original has m2 between x and y). Tried: 300 single moves/swaps of the declarations, m2 as
   int/long, x/y as long, n2/o2 as int - no gain.
   Near round (24.11): `struct mvec t[1]` (no &t temps) + declaration climb (3 rounds): still
   8; m2 dropped for `max * max` in place (not CSE'd, 78). */
#include <stdlib.h>
#include "../mship.h"

void vec_set_polar(struct mvec *v, int len, unsigned char a);
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);

/* 0x46950, 720 bytes; Ghidra: ushort ship_apply_thrust(int param_1) */
unsigned short ship_apply_thrust(struct mobj *o)
{
    short max;
    int ny;
    struct mship *s;
    unsigned o2;
    unsigned char face;
    int y;
    int x;
    int nx;
    struct mvec *v;
    unsigned m2;
    short acc;
    unsigned n2;
    unsigned char a;
    int p;
    struct mvec t;
    int q;
    unsigned short r;

    v = &o->vel;
    s = o->owner;
    face = o->facing;
    acc = s->f1e * 2;
    max = s->f1d * 2;
    if (acc == max) {
        vec_set_polar(v, max << 16, face);
        return 0x80;
    }
    a = v->angle;
    if (a == face && (int)(r = SHIP_STATE(s) & 0xC0) && !(SHIP_STATE(s) & 0x100))
        return r;
    vec_get(v, &x, &y);
    nx = x + fixmul(acc << 16, fcos(face));
    ny = y + fixmul(acc << 16, fsin(face));
    p = abs(nx) >> 16;
    q = abs(ny) >> 16;
    n2 = p * p + q * q;
    m2 = max * max;
    if (n2 <= m2) {
        vec_set_xy(v, nx, ny);
    } else {
        p = abs(x) >> 16;
        q = abs(y) >> 16;
        o2 = p * p + q * q;
        if ((SHIP_STATE(s) & 0x100) && n2 <= 0x1FA4 || n2 < o2) {
            vec_set_xy(v, nx, ny);
            return 0xC0;
        }
        if (a == face) {
            if (o2 <= m2)
                vec_set_polar(v, max << 16, face);
            return 0x80;
        }
        t = *v;
        vec_add(&t, fixmul(acc / 2 << 16, fcos(face)) - fixmul(acc << 16, fcos(a)),
                fixmul(acc / 2 << 16, fsin(face)) - fixmul(acc << 16, fsin(a)));
        vec_get(&t, &x, &y);
        if (o2 > m2) {
            if (o2 < o2)            /* sic: the new length is never computed */
                *v = t;
            return 0xC0;
        }
        *v = t;
    }
    return 0;
}
