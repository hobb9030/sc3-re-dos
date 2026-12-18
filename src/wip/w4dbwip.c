/* The eighth ship of the weapons module, drafts: sub_04dd70 (0x4DD70), sub_04e030 (0x4E030),
   sub_04e390 (0x4E390).
   Rewrite round (24.11):
   sub_04dd70 32 -> 22: the ship.mode choice as `if (crew > 5) { if (!(side & 0x2000)) {
   if (crew > 10) {mode 0; goto done;} } else {mode 2; goto done;} } mode 1;` gives the original's
   block order (mode 0, mode 2, mode 1); `a->ship.mode` read twice instead of a local `m`; `int d`.
   Left: registers - the original keeps e in ebx (so the m == 0 branch uses esi/edi for the
   divisions), the mode byte in dh, the keys byte in bh, |vel.x|^2 in ebp. Tried without effect:
   300 random declaration orders, no `e` local, `lim` reused for |vel.x|; permute.py 8 rounds
   (only semantics-changing edits).
   sub_04e030 31 -> 27: stores in the order hp, mass, flags, life, hit, owner, facing (found by
   trying all 120 orders); dy passed inline to vec_set_xy. Left: the original keeps p in a stack
   slot (edi only as a cached copy in the first half) and dx in edi; ours keeps p in edi and dx
   on the stack. Tried without effect: all 24 declaration orders, both deltas inline (args are
   evaluated right to left - wrong order), dy only inline, a dy local; permute.py 8 rounds.
   sub_04e390 42 -> 40 (permute.py: `j * lim * j`, bxy/bx loads swapped). Left: stack slots of
   ex/ey/dx/dy/lim/by/vel and the inner loop's registers (original: j in esi, ax in edi, the sum
   ax + ay computed before j*j*lim). `ax += ay; if (ax <= ...)` gives that order but reshuffles
   all slots (58); `d = ax + ay` and swapped compare did not help. */
#include <stdlib.h>
#include "../mship.h"

extern char dat_0a9a70[], dat_0a9a80[];
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void vec_get(struct mvec *v, int *x, int *y);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_04e030(struct mobj *o);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04e350(struct mobj *o);
void sub_04e390(struct mobj *o, struct mobj *by);
struct mobj *sub_04e610(struct mobj *o, struct mobj *by, struct hitpt at);
struct mobj *sub_04e660(struct mobj *o, struct mobj *by, struct hitpt at);
struct mobj *sub_04e6c0(struct mobj *o, struct mobj *by, struct hitpt at);

typedef void (*hitfn)(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_04dd70(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
    struct aitgt *t;
    struct mobj *e;
    unsigned char ang;
    int d;
    int lim, ax, ay;

    s = o->owner;
    t = &a->threat;
    if (t->obj && t->mode == (char)2) {
        if (!(t->obj->flags & 0x400)) {
            t->mode = 0;
        } else if (t->obj->mass || (t->obj->flags & 0x4000)) {
            t->dist >>= 1;
            if (t->dist == 0)
                t->dist = 1;
            if (t->obj->mass)
                t->obj = 0;
            else
                t->mode = 0;
        }
    }
    if (a->ship.obj && (q = a->ship.obj->owner) && !(q->side & 0x20)) {
        if (s->crew > 5) {
            if (!(q->side & 0x2000)) {
                if (s->crew > 10) {
                    a->ship.mode = 0;
                    goto done;
                }
            } else {
                a->ship.mode = 2;
                goto done;
            }
        }
        a->ship.mode = 1;
        s->keys |= 0x10;
    }
done:
    sub_048c00(o, a, x);
    if (s->keys & 8) {
        if ((unsigned char)(o->facing - o->vel.angle + 0x20) <= (unsigned char)0x40) {
            ax = abs(o->vel.x) >> 16;
            ay = abs(o->vel.y) >> 16;
            if ((unsigned)(ax * ax + ay * ay) >= 0x12C0)
                s->keys &= ~8;
        }
    }
    if (s->special_wait != 0)
        return;
    s->keys &= ~0x10;
    t = &a->threat;
    if (t->obj && t->mode == (char)2) {
        if ((s->keys & 4) || s->turn_reload == 0
                || (unsigned char)(t->obj->vel.angle + 0xA0 - o->facing) > (unsigned char)0x40)
            s->keys |= 0x10;
    } else {
        e = a->ship.obj;
        if (!e)
            goto check;
        if (a->ship.mode == 0) {
            if (s->energy < 5)
                goto check;
            if ((unsigned)melee_rand(0) / 0x147 > s->crew / 5)
                goto check;
            if (s->turn_reload != 0)
                goto check;
            if ((SHIP_STATE(s) & 0x10) && (SHIP_STATE(s) & 0xC0))
                goto check;
            s->keys |= 0x10;
        } else if (a->ship.mode == (char)2) {
            ang = vec_angle_from_xy(coord_delta_wrap_y(a->ship.obj->pos.y - o->pos.y), coord_delta_wrap_x(e->pos.x - o->pos.x));
            lim = s->crew / 4;
            if ((unsigned)melee_rand(0) / 0x147 > lim)
                goto check;
            d = a->ship.dist;
            if (d <= 24 || d > 16)
                goto check;
            if ((unsigned char)(ang - (unsigned char)(o->facing + 0x80) + 0x40) > (unsigned char)0x80)
                goto check;
            if (d >= 12 && (unsigned char)(ang - (unsigned char)(a->ship.obj->vel.angle + 0x80) + 0x28) > 0x50)
                goto check;
            s->keys |= 0x10;
        }
    }
check:
    if ((s->keys & 0x10) && s->energy >= 0 && s->crew > 1)
        s->keys &= ~4;
}

void sub_04e030(struct mobj *o)
{
    struct mobj *p, *b;
    unsigned short a;
    int dx;

    if (o->wait != 1)
        return;
    p = o->prev;
    if (!p)
        return;
    b = melee_object_new(dat_0a9a70);
    if (!b)
        return;
    b->hp = 1;
    b->mass = 4;
    b->flags = o->flags & 3 | 0x408;
    b->life = 1;
    b->hit = (hitfn)sub_04e610;
    b->owner = o->owner;
    b->facing = 0;
    a = (unsigned char)(o->facing - 0x40);
    b->old.x = coord_wrap_x(fixmul(0x280000, fcos(a)) + o->pos.x);
    b->old.y = coord_wrap_y(fixmul(0x280000, fsin(a)) + o->pos.y);
    entity_set_class(b, 2);
    entity_set_color(b, o->wait2 + 0x14);
    if (p->wait2 == 0) {
        if (++o->wait2 > 9) {
            o->wait2 = 8;
            p->wait2 = 1;
        }
    } else if (o->wait2-- == 0) {
        o->wait2 = 1;
        p->wait2 = 0;
    }
    a = (unsigned char)(p->facing + 0x40);
    dx = coord_delta_wrap_x(coord_wrap_x(fixmul(0x280000, fcos(a)) + p->old.x) - b->old.x);
    vec_set_xy(&b->vel, dx, coord_delta_wrap_y(coord_wrap_y(fixmul(0x280000, fsin(a)) + p->old.y) - b->old.y));
    melee_object_insert_before(b, o->next);
}

void sub_04e390(struct mobj *o, struct mobj *by)
{
    struct mobj *p[5], *q, *e;
    struct mvec *vel;
    unsigned short i, j;
    int ex, ey, bx, bxy, vx, vy, dx, dy, lim;
    unsigned d, ax, ay;

    if (entity_get_class(o) == (char)2) {
        q = o;
        p[1] = o ? o->prev : 0;
        p[0] = p[1] ? p[1]->prev : 0;
    } else {
        if (o->wait) {
            p[0] = o->prev;
            p[1] = o;
        } else {
            p[0] = o;
            p[1] = o->next;
        }
        q = p[1] ? p[1]->next : 0;
    }
    p[2] = q ? q->next : 0;
    p[3] = p[2] ? p[2]->next : 0;
    p[4] = p[3] ? p[3]->next : 0;
    vel = &by->vel;
    for (i = 0; i < 5; i++) {
        if (i < 2) {
            if (by) {
                e = p[i];
                if (e->flags & 0x800) {
                    ex = e->pos.x;
                    ey = e->pos.y;
                } else {
                    ex = e->old.x;
                    ey = e->old.y;
                }
                lim = 0x3840;
                if (by->flags & 0x800) {
                    bx = by->pos.x;
                    bxy = by->pos.y;
                } else {
                    bxy = by->old.y;
                    bx = by->old.x;
                }
                vec_get(vel, &vx, &vy);
                for (j = 1; j <= 0x40; j++) {
                    bx = coord_wrap_x(bx + vx);
                    bxy = coord_wrap_y(bxy + vy);
                    dx = coord_delta_wrap_x(bx - ex);
                    dy = coord_delta_wrap_y(bxy - ey);
                    ax = abs(dx) >> 16;
                    ax *= ax;
                    ay = abs(dy) >> 16;
                    ay *= ay;
                    if (ax + ay <= j * lim * j)
                        break;
                }
                p[i]->facing = vec_angle_from_xy(dy, dx);
                vec_set_polar(&p[i]->vel, 0x780000, p[i]->facing);
                p[i]->flags |= 0x20;
            }
            p[i]->commit = 0;
            p[i]->hit = (hitfn)projectile_impact;
            play_sfx(0xE8E, 1, 0);
        } else if (p[i]) {
            entity_set_class(p[i], 0);
            p[i]->commit = 0;
            p[i]->hit = 0;
            p[i]->flags |= 0x40;
            p[i]->hp = 0;
            p[i]->life = 0;
        }
    }
}
