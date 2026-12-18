/* The Chmmr ship, drafts: sub_04a720, sub_04abe0 (registers and stack slots). sub_04a460 and
   sub_04a5e0 matched on 04.12 and are in chmmr.c.
   sub_04a720 (24.11, slot model in Tools/rebuild/README.md): the 4-byte slots are s, i, i*2
   (induction temp), owner, dy, dx in the original, i, i*2, owner, s, dy, dx here - only s moves.
   All four are multi-block, so they are ordered by weighted use counts, not by declarations:
   5 declaration orders (s/owner swapped, s last, ints first, ...) changed nothing. By counts
   s (7 uses outside the loop) should be below i (loop, x20), as here; the original's order
   therefore comes from the size sort mixing in the byte-sized temps (a, start, i+0x20) - their
   use counts or the expression temps differ. Registers: the second angle `a` gets ebx here and
   ecx in the original (the divisor of 0x18 / t->mass takes the other one).
   Rewrite round (24.11): sub_04aaa0 matches (the satellite update): vec_set_xy in both arms of
   `if (d <= 0x6400) ... else ...` (not one call after the if), `unsigned ax, ay` with
   `ax * ax + ay * ay` in the condition, `unsigned char a` for the angle.
   sub_04a720 35 -> 14: `e->flags = ...` before `e->life = ...` (both objects); the second angle
   through `unsigned short b`: `a = b = (unsigned char)vec_angle_from_xy(dy, dx)` and fcos(b)/
   fsin(b) puts it in ecx as the original (left: `xor ch,ch; mov cl,al` instead of `mov ecx,eax`
   ... `xor ch,ch`); declaration order from search.py (puts s at 14h). Left: a 3-cycle of the
   slots owner (8 in the original), i (10h), the i*2 induction temp (0Ch).
   Tried (rewrite round, 24.11): k in two statements, k inline in the calls, (0x18 / t->mass)
   parenthesised, (int)t->mass; `b` as unsigned char; `b = a` after/before k; owner and/or i in
   the inner block; 1500 random declaration orders (search.py) twice - none moves owner/i;
   permute.py 8 rounds (no change).
   sub_04abe0 95 -> 66: flags read once into `unsigned pf, sf` for the side test, `m = p->flags
   & 0x50` in a separate `unsigned short m`, `f = ship->flags & p->flags` unsigned. The original
   keeps m in a stack slot (stored as a dword, reloaded as a word, frame 30h) - that slot is the
   difference left; with it the size sort would give hp 2Ch, m 28h as the original.
   Tried (rewrite round, 24.11): m as short/unsigned/int, m reused for the second test, (unsigned
   short) cast instead of m, `if ((m = ...) != 0)`, pf/sf as unsigned short/short/int, 900 random
   declaration orders (no change), permute.py 8 rounds (only with `unsigned short hp`, which
   changes the hp compare - rejected). */
#include <stdlib.h>
#include "../mship.h"

extern char dat_0a9928[], dat_0a9940[], dat_0a9954[], dat_0a9984[], dat_0a9968[], dat_0a9994[];
extern short tractor_offsets[5];

struct mobj *melee_object_last(void);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void vec_add(struct mvec *v, int x, int y);
void vec_get(struct mvec *v, int *x, int *y);
int sub_049660(struct mobj *o, unsigned char *ang);

int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
unsigned isqrt32(unsigned n);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04a430(struct mobj *o);

void sub_04a720(struct mobj *o)
{
    struct mship *s;
    struct mobj *p;
    int dx, i;
    unsigned char a;
    unsigned short b;
    int k;
    struct mobj *e;
    unsigned char start;
    struct mship *owner;
    int dy;
    struct mobj *t;

    s = o->owner;
    if (SHIP_STATE(s) & 8) {
        p = melee_object_last();
        if (p != o && (p->flags & 3) == (o->flags & 3) && (p->flags & 8) && entity_get_class(p) == (char)2
                && !(s->special_wait & 1)) {
            e = melee_object_new(dat_0a9940);
            e->flags = o->flags & 3 | 0x548;
            e->life = 1;
            e->old = o->pos;
            entity_set_sprite_set(e, 0x11);
            e->facing = o->facing;
            e->owner = s;
            entity_set_class(e, 4);
            melee_object_append(e);
        }
    }
    if ((SHIP_STATE(s) & 0x10) && ship_add_energy(s, -1)) {
        play_sfx(0xE7E, 1, 0);
        start = 0;
        if (sub_049660(o, &start) >= 0) {
            t = o->f43;
            if (t->mass + 1 <= 100) {
                a = o->facing;
                dx = fixmul(0x1740000, fcos(a)) + o->pos.x - t->pos.x;
                dy = fixmul(0x1740000, fsin(a)) + o->pos.y - t->pos.y;
                dx = coord_delta_wrap_x(dx);
                dy = coord_delta_wrap_y(dy);
                a = b = (unsigned char)vec_angle_from_xy(dy, dx);
                k = 0x18 / t->mass << 16;
                vec_add(&t->vel, fixmul(k, fcos(b)), fixmul(k, fsin(b)));
                vec_get(&t->vel, &dx, &dy);
                owner = t->owner;
                for (i = 0; i < 5; i++) {
                    e = melee_object_new(dat_0a9954);
                    e->flags = t->flags & 3 | 0x1540;
                    e->life = 0;
                    e->old = t->pos;
                    e->old.x += fixmul(tractor_offsets[i] << 16, fcos(a));
                    e->old.y += fixmul(tractor_offsets[i] << 16, fsin(a));
                    e->pos = e->old;
                    e->owner = owner;
                    vec_set_xy(&e->vel, dx, dy);
                    entity_set_class(e, 3);
                    entity_set_color(e, i + 0x20);
                    e->f4c = t->f4c;
                    e->facing = t->facing;
                    melee_object_insert_before(e, melee_object_first());
                }
            }
        }
    }
    s->special_wait = 0;
}

void sub_04abe0(struct mobj *o)
{
    struct mship *s;
    struct mobj *z, *ship, *p, *n, *best;
    struct laser l;
    unsigned pf, sf, f;
    unsigned short m;
    unsigned char hp;
    int dx, dy, ax, ay, d, bestd;
    s = o->owner;
    bestd = 0x181;
    best = 0;
    hp = 0xFF;
    z = o->f43;
    ship = s->ent;
    for (p = o->prev; p; p = n) {
        n = p ? p->prev : 0;
        if (((p->flags | ship->flags) & 3) != 3)
            continue;
        m = p->flags & 0x50;
        if (m)
            continue;
        f = ship->flags & p->flags;
        if (f & 0x80)
            continue;
        if ((f & 0x100) && ship->owner == p->owner)
            continue;
        if (ship->mass == 0 && p->mass == 0)
            continue;
        dx = p->pos.x - z->pos.x;
        dy = p->pos.y - z->pos.y;
        ax = abs(dx) >> 16;
        ay = abs(dy) >> 16;
        d = ax * ax + ay * ay;
        if (d > 0x24000)
            continue;
        if (p->hp < hp || p->hp == hp && d < bestd) {
            bestd = d;
            best = p;
            hp = p->hp;
        }
    }
    if (best) {
        l.x = z->pos.x;
        l.y = z->pos.y;
        l.facing = 0;
        l.dx = best->pos.x - z->pos.x;
        l.dy = best->pos.y - z->pos.y;
        l.color = 0x4D;
        l.life = 0;
        l.flags = z->flags & 3 | 0x100;
        p = weapon_spawn_laser(&l);
        p->f43 = 0;
        p->owner = s;
        melee_object_append(p);
        z->wait2 = 2;
    }
}
