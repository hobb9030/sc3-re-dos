/* Computer-controlled ships, drafts: sub_048610 (0x48610).
   sub_048610 (rewrite round, 24.11: 148 -> 90 lines): `(int)(short)(melee_rand(0) & m) != 0`
   gives the original's `and al,bh; cwde; test eax,eax` (a plain `(short)` cast lets wcc386
   fold it into `test ax,dx`, shifting all registers), the delta y computed before the wrap_x
   call (`dy = ...; dx = coord_delta_wrap_x(e->old.x + ex - o->pos.x);`), and the declaration
   order from search.py. Left: t (the parameter) and e swap stack slots (t at [esp+30h] in the
   original), so do ang/hit; the original keeps e in edi across the second vec_get_scaled and
   t->mode in bh. Tried: other operand orders of the deltas, the wrap calls as arguments,
   swapping mode/f49 declarations - no gain. */
#include <stdlib.h>
#include "../mship.h"

void vec_get(struct mvec *v, int *x, int *y);
unsigned short melee_check_collision(struct mobj *a, struct mobj *b, int kind, struct hitpt *at);
int coord_wrap_x(int x);
int coord_wrap_y(int y);

void sub_049f30(struct mobj *o);
void vec_get_scaled(struct mvec *v, int *x, int *y, short n);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
char sub_048230(struct mobj *o, unsigned char ang);
char sub_048290(struct mobj *o, unsigned char ang);

void sub_048610(struct mobj *o, struct aitgt *t)
{
    unsigned short bit;
    unsigned short f49;
    unsigned char q;
    short mode;
    unsigned char ang;
    unsigned char rel;
    unsigned char m;
    char hit;
    unsigned short side;
    struct mvec ov;
    int ox;
    struct mship *s;
    struct mobj *e;
    int oy;
    struct mship *es;
    int dx;
    unsigned char want;
    unsigned char d;
    unsigned char c;
    int ex;
    int dy;
    int ey;
    struct mvec ev;

    ov = o->vel;
    vec_get_scaled(&ov, &ox, &oy, t->dist);
    o->pos.x = o->old.x + ox;
    o->pos.y = o->old.y + oy;
    e = t->obj;
    ev = e->vel;
    vec_get_scaled(&ev, &ex, &ey, t->dist);
    dy = e->old.y + ey - o->pos.y;
    dx = coord_delta_wrap_x(e->old.x + ex - o->pos.x);
    dy = coord_delta_wrap_y(dy);
    ang = vec_angle_from_xy(dy, dx);
    want = ang + 0x80;
    rel = vec_angle_from_xy(oy - ey, ox - ex);
    mode = 0;
    if (o->wait == 0)
        mode = 3;
    if (o->wait2 == 0)
        mode |= 4;
    m = t->mode;
    s = o->owner;
    if (m == (unsigned char)1) {
        want -= t->f4;
        if (want != 0) {
            if (want <= (unsigned char)0x80)
                c = 2;
            else
                c = m;
        } else {
            c = o->facing - t->f4;
            c = ((c & 0x7F) == 0 ? (int)(short)(melee_rand(0) & m) != 0 : c < (unsigned char)0x80) + 1;
        }
        if (c == 1)
            ang = t->f4 - 0x30;
        else
            ang = t->f4 + 0x30;
        goto turn;
    }
    if (e->mass > 100) {
        c = ang - o->facing + 0x40;
        if (s->f1e != s->f1d)
            mode &= ~4;
        if (c > (unsigned char)0x80) {
            want = ang;
            goto set;
        }
        if (c == (unsigned char)0x40 && rel != ang) {
            want = rel;
            goto set;
        }
        if (c != 0 && c != (unsigned char)0x80) {
            if (mode & 4)
                goto set;
            if (c >= (unsigned char)0x20 && c <= 0x60)
                goto set;
        }
        want = o->facing;
        if ((unsigned char)(o->facing - rel + 0x40) > (unsigned char)0x80)
            want = rel;
        if (o->wait2 == 0)
            mode |= 4;
        goto set;
    }
    f49 = s->f49;
    q = want - t->f4 + 0x20;
    if (e->flags & 4) {
        es = e->owner;
        d = t->f4;
        side = es->side;
        for (bit = 0x80; bit <= 0x400; bit <<= 1, d += 0x40) {
            q = want - d + 0x20;
            if ((side & bit) && q <= (unsigned char)0x40 && (abs(ex) >= 1 || abs(ey) >= 1)
                    && (unsigned char)(ev.angle + 0x80 - d + 0x20) <= (unsigned char)0x40) {
                if (f49 >= 4000 || t->dist > 0x20)
                    break;
                goto set;
            }
        }
        if (t->dist <= 8 && s->f1d <= es->f1d)
            goto turn;
    }
    if (!(SHIP_STATE(s) & 0xC0) && sub_0480a0(o, e, 0x28, 0x190)) {
        if ((unsigned char)(ang - o->facing + 0x20) <= (unsigned char)0x40 || q > (unsigned char)0x40)
            goto set;
        ang = o->facing;
        goto turn;
    }
    hit = sub_0480a0(o, e, 10, f49 * 3 / 4);
    if (!hit)
        goto turn;
    if (s->f1e != s->f1d && (SHIP_STATE(s) & 0xC0)) {
        if ((unsigned char)(want - vec_angle_from_xy(oy, ox) + 0x22) > 0x44 && !sub_0480a0(o, e, 0x1E, 0x190)) {
            mode &= ~4;
            goto turn;
        }
    }
    if (hit != 1 && s->f1e == s->f1d)
        goto turn;
    if (mode & 3) {
        sub_048230(o, want);
        mode &= ~3;
    }
    if ((unsigned char)(ang - vec_angle_from_xy(oy, ox) + 0x22) > 0x44)
        goto set;
    ang = o->facing;
    goto turn;
set:
    ang = want;
turn:
    if (mode & 3)
        sub_048230(o, ang);
    if (mode & 4)
        sub_048290(o, ang);
}
