/* The sixth ship of the weapons module, drafts: sub_04cc90 (0x4CC90), sub_04d1c0 (0x4D1C0),
   sub_04d560 (0x4D560).
   Rewrite round (24.11):
   sub_04cc90 (113): forms of the first loop (while, for with found = 0 inside, `e != 0`) change
   nothing; permute.py 8 rounds - no gain. The original copies o->prev through edx into eax and
   lays the locals out differently (slots 8/0x14/0x18/0x2c/0x30); not attempted further.
   sub_04d1c0 76 -> 63 (permute.py, --equiv 0: equiv.py cannot pass a struct hitpt): the angle
   `a` as signed char and back/ang as plain char (only the low byte reaches fcos/fsin and the
   byte fields, so the behaviour is the same), `snd = by->mass / 2; snd += 0xE76;`, m1 assigned
   after m2. A fresh rewrite after mcollide.c (short speed/ma/mb, unsigned char ang/back, all 48
   declaration orders) put ang in ebx as the original does but computes the denominator before
   mb * 120 (104-109 lines) - not kept.
   sub_04d560 38 -> 31 (permute.py: `dx = e->pos.x; dx -= o->pos.x;`, oy loaded after the
   angle, `unsigned d` declared first). The original loads e->pos.y and o->pos.y (o reloaded
   into ebx) before the first delta call. Tried: a fresh natural version (46-51 over 400
   declaration orders), `struct mpos` copy for ox/oy (52-78), `dy = e->pos.y; ty = o->pos.y;`
   before the dx call (44-47). Left: stack slots (original o 0x14, oy 0x10, ox 0xC, d 8, s 4)
   and ax^2 in edi / ay^2 in ebx. */
#include <stdlib.h>
#include "../mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04cc90(struct mobj *o);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
unsigned isqrt32(unsigned n);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void sub_04d1c0(struct mobj *o, struct mobj *by, struct hitpt at);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void entity_play_animation(struct mobj *o);
extern char dat_0a9a30[];
int coord_wrap_x(int x);
int coord_wrap_y(int y);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);

void sub_04cc90(struct mobj *o)
{
    struct mship *s;
    struct mobj *e, *found, *planet, *tgt;
    int ay, ok, dy, off, ax, dx;
    unsigned r, d, d2, best;
    unsigned short side, a, f;
    unsigned char nang, tang, ang2, b;
    short rel;

    o->life++;
    s = o->owner;
    if (!s || !s->crew)
        return;
    if (++s->special_reload > 16) {
        found = 0;
        for (e = o->prev; e; e = e ? e->prev : 0) {
            if (!(e->flags & 4) && s == e->owner)
                found = e;
        }
        if (found) {
            found->life = 0;
            found->flags |= 0x10;
        }
        return;
    }
    if (o->wait2 > 0) {
        o->wait2--;
        return;
    }
    planet = 0;
    nang = 0;
    tgt = 0;
    best = -1;
    tang = 0;
    side = o->flags & 3;
    for (e = melee_object_first(); e; e = e ? e->next : 0) {
        f = e->flags & 3;
        if (e->mass > 100) {
            dx = coord_delta_wrap_x(e->pos.x - o->pos.x);
            dy = coord_delta_wrap_y(e->pos.y - o->pos.y);
            vec_angle_from_xy(dy, dx);
            ax = abs(dx) >> 16;
            ay = abs(dy) >> 16;
            if ((unsigned)(ax * ax + ay * ay) < 90000) {
                planet = e;
                nang = vec_angle_from_xy(dy, dx);
            }
            continue;
        }
        if (f == 0 || f == side)
            continue;
        if (e->mass == 0 && !(e->flags & 0x4000))
            continue;
        if ((e->flags & 4) && (e->flags & 0x400))
            continue;
        ok = entity_get_class(e) != (char)3 || entity_get_color(e);
        if (!ok)
            continue;
        dx = coord_delta_wrap_x(e->pos.x - s->ent->pos.x);
        dy = coord_delta_wrap_y(e->pos.y - s->ent->pos.y);
        a = vec_angle_from_xy(dy, dx);
        ax = abs(dx) >> 16;
        ay = abs(dy) >> 16;
        d = ax * ax + ay * ay;
        if (d <= 0x3200 || d >= best)
            continue;
        if (!(e->flags & 0xC004)) {
            ax = abs(e->vel.x) >> 16;
            ay = abs(e->vel.y) >> 16;
            if ((unsigned)(ax * ax + ay * ay) >= 0x396C)
                continue;
        }
        tgt = e;
        best = d;
        tang = a;
    }
    if (tgt) {
        ang2 = tang;
        r = isqrt32(best);
        if (r > 0x1130)
            r >>= 1;
        else if (r > 0x898)
            r = 0x898;
        off = ((s->special_reload & 1) * 2 - 1) * (s->special_reload / 2 * 60) << 16;
        r <<= 16;
        dx = s->ent->pos.x - o->pos.x;
        dx = coord_delta_wrap_x(dx + fixmul(r, fcos(ang2)) - fixmul(off, fsin(ang2)));
        dy = coord_delta_wrap_y(s->ent->pos.y - o->pos.y + fixmul(r, fsin(ang2)) + fixmul(off, fcos(ang2)));
    } else {
        ang2 = (s->special_reload * 32 - 32) / 2 + s->ent->facing;
        dx = coord_delta_wrap_x(fixmul(0x1C20000, fcos(ang2)) + (s->ent->pos.x - o->pos.x));
        dy = coord_delta_wrap_y(fixmul(0x1C20000, fsin(ang2)) + (s->ent->pos.y - o->pos.y));
    }
    b = vec_angle_from_xy(dy, dx);
    rel = (b - nang + 0x140) % 0x100;
    if (planet && rel > 0 && rel < (short)0x80) {
        if (nang - b < 0x80)
            o->facing = nang - 0x40;
        else
            o->facing = nang + 0x40;
        vec_set_polar(&o->vel, 0x460000, o->facing);
        return;
    }
    ax = abs(dx) >> 16;
    ay = abs(dy) >> 16;
    if (isqrt32(ax * ax + ay * ay) > 70) {
        o->facing = b;
        vec_set_polar(&o->vel, 0x460000, b);
        return;
    }
    o->facing = ang2;
    o->pos.x += dx;
    o->pos.y += dy;
    vec_zero(&o->vel);
}

void sub_04d1c0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    struct mobj *e;
    signed char a;
    char back, ang;
    unsigned char fr;
    int ok, snd, sp;
    short k, m1, m2, v, n;

    if (o->owner == by->owner && !(by->flags & 4))
        return;
    if ((by->flags & 0x400) || by->life == 1) {
        entity_take_damage(by, 1);
        if (by->hp)
            o->flags |= 0x80;
        play_sfx(0xE76, 1, 0);
    }
    o->mass = 10;
    a = vec_angle_from_xy(coord_delta_wrap_y(o->pos.y - by->pos.y), coord_delta_wrap_x(o->pos.x - by->pos.x));
    back = a + 0x80;
    m2 = by->mass;
    m1 = o->mass;
    k = 120;
    v = m2 * k / (m2 + o->mass);
    sp = v << 16;
    vec_set_xy(&o->vel, fixmul(sp, fcos(a)), fixmul(sp, fsin(a)));
    ok = by->mass + 1 <= 100;
    if (ok && by->f4b != (char)2) {
        if (by->flags & 4) {
            by->owner->flags &= 0x3F;
            if (!(by->flags & 0x200)) {
                if (by->wait < 1)
                    by->wait++;
                if (by->wait2 < 3)
                    by->wait2 += 3;
            }
        }
        v = k * m1 / (m2 + m1);
        sp = v << 16;
        vec_set_xy(&by->vel, fixmul(sp, fcos(back)), fixmul(sp, fsin(back)));
        if (!(by->flags & 4))
            by->facing = by->vel.angle;
    }
    o->flags |= 0x80;
    by->flags |= 0x80;
    o->mass = 1;
    if (!(by->flags & 0x400)) {
        play_sfx(0xE76, 1, 0);
        o->hp -= 2;
    } else {
        snd = by->mass / 2; snd += 0xE76;
        if (snd >= 0xE79)
            snd = 0xE79;
        play_sfx(snd, 1, 0);
        if (o->hp <= by->mass)
            o->hp = 0;
        else
            o->hp -= by->mass;
    }
    if (o->hp)
        return;
    o->life = 0;
    o->flags |= 0xD0;
    e = melee_object_new(dat_0a9a30);
    melee_object_append(e);
    e->flags = o->flags & 3 | 0x448;
    entity_set_class(e, 4);
    e->old.x = at.x;
    e->old.y = at.y;
    ang = o->vel.angle;
    n = o->wait2;
    if (n > 0) {
        e->old.x += fixmul(n << 16, fcos(ang));
        e->old.y += fixmul(n << 16, fsin(ang));
    }
    e->facing = ang;
    entity_set_sprite_set(e, o->f47);
    fr = ((unsigned char *)e->f4c)[5];
    if (fr < 2) {
        e->life = 1;
    } else {
        e->update = entity_play_animation;
        e->life = fr;
        e->wait2 = 0;
        e->wait = 0;
    }
}

void sub_04d560(struct mobj *o)
{
    struct mship *s;
    struct mobj *e;
    unsigned d;
    int dx, dy, ax, ay, ox, oy, i, r, tx, ty, ok;
    unsigned char a;

    s = o->owner;
    if (!(SHIP_STATE(s) & 0x10) || s->special_wait != 0)
        return;
    e = melee_get_other_ship(o);
    if (!e)
        return;
    ok = entity_get_class(e) != (char)3 || entity_get_color(e);
    if (!ok || !ship_add_energy(s, -5))
        return;
    dx = e->pos.x;
    dx -= o->pos.x;
    dy = e->pos.y;
    ty = o->pos.y;
    dx = coord_delta_wrap_x(dx);
    dy = coord_delta_wrap_y(dy - ty);
    ax = abs(dx) >> 16;
    ax *= ax;
    ay = abs(dy) >> 16;
    ay *= ay;
    a = vec_angle_from_xy(dy, dx);
    ox = e->old.x;
    d = ax + ay;
    oy = e->old.y;
    i = 0;
    do {
        r = (isqrt32(d) << 16) + (melee_rand(1) << 16) % 0x9C40000;
        tx = o->pos.x + fixmul(r, fcos(a));
        ty = o->pos.y + fixmul(r, fsin(a));
        e->old.x = coord_wrap_x(tx);
        e->old.y = coord_wrap_y(ty);
    } while (++i < 0x100 && (sub_050550(e) || sub_050700(e)));
    e->pos.x = e->old.x;
    e->pos.y = e->old.y;
    e->old.x = ox;
    e->old.y = oy;
    play_sfx(s->sfx[2], 1, 0);
    s->special_wait = 11;
}
