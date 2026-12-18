/* The Human ship (weapons module), SC3.EXE 0x4EA70-0x4EE8F: sub_04ea70, sub_04eaf0, sub_04ecd0,
   sub_04eda0, sub_04ee10, sub_04ee40, sub_04ee70, sub_04ee80. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9ac4[], dat_0a9ad8[];
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
struct mobj *melee_object_last(void);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
void sub_048c00(struct mobj *o, struct ai *a, int x);

void sub_04ea70(struct mobj *o)
{
    unsigned char a;
    short sp;

    a = o->facing;
    if (o->wait > 0) {
        o->wait--;
    } else {
        if (sub_049660(o, &a) > 0) {
            o->facing = a;
            o->flags |= 0x20;
        }
        o->wait = 0;
    }
    sp = (0x3C - o->life) * 4 + 0x28;
    sp = sp < 0x50 ? sp : 0x50;
    vec_set_polar(&o->vel, sp << 17, a);
}

void sub_04eaf0(struct mobj *o)
{
    struct mship *s;
    struct mobj *ship, *e, *prev, *p;
    struct laser l;
    int dx, dy, ok;
    unsigned ax, ay;
    unsigned char fired;

    s = o->owner;
    if (o->flags & 4) {
        e = melee_object_new(dat_0a9ac4);
        e->flags = o->flags & 3 | 0x448;
        e->on_death = sub_04eaf0;
        e->owner = s;
        melee_object_append(e);
        return;
    }
    fired = 0;
    ship = s->ent;
    for (e = melee_object_last(); e; e = prev) {
        prev = e ? e->prev : 0;
        if (e->owner == s || (e->flags & 0x50))
            continue;
        ok = entity_get_class(e) != (char)3 || entity_get_color(e);
        if (!ok)
            continue;
        dx = coord_delta_wrap_x(e->pos.x - ship->pos.x);
        dy = coord_delta_wrap_y(e->pos.y - ship->pos.y);
        ax = abs(dx) >> 16;
        ax *= ax;
        ay = abs(dy) >> 16;
        ay *= ay;
        if (ax + ay > (short)(fixmul(0xFA0000, 0x2BDC1) >> 16) * (short)(fixmul(0xFA0000, 0x2BDC1) >> 16))
            continue;
        if (!fired) {
            if (!ship_add_energy(s, -2))
                return;
            play_sfx(0xE94, 1, 0);
            fired = 1;
            s->special_wait = s->special_reload;
        }
        l.x = ship->pos.x;
        l.y = ship->pos.y;
        l.dx = dx;
        l.dy = dy;
        l.facing = 0;
        l.flags = ship->flags & 3 | 0x100;
        l.life = 0;
        l.color = 0xF;
        p = weapon_spawn_laser(&l);
        p->f43 = 0;
        p->owner = s;
        melee_object_append(p);
    }
}

unsigned char sub_04ecd0(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x8000;
    m.dist = fixmul(0x300000, 0x2BDC1) >> 16;
    m.speed = 0x28;
    m.hp = 1;
    m.mass = 4;
    m.life = 0x3C;
    m.update = sub_04ea70;
    m.wait2 = fixmul(0x40000, 0x2BDC1) >> 16;
    m.sprite = 0x2C;
    m.f47 = 0x2D;
    *out = weapon_spawn_missile(&m);
    (*out)->name = dat_0a9ad8;
    (*out)->wait = 0;
    (*out)->f24 = 4;
    return 1;
}

void sub_04eda0(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;

    s = o->owner;
    if (s->special_wait == 0 && (a->threat.obj && a->threat.dist <= 2 || a->ship.obj && a->ship.dist <= 4))
        s->keys |= 0x10;
    else
        s->keys &= ~0x10;
    a->threat.obj = 0;
    sub_048c00(o, a, x);
    if (s->weapon_wait == 0 && a->ship.obj && (!(s->keys & 3) || a->ship.dist <= 12))
        s->keys |= 8;
}

void sub_04ee10(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0)
        sub_04eaf0(o);
}

void sub_04ee40(struct mobj *o)
{
    o->owner->f1d = 0x1C;
    o->owner->regen_reload = 5;
    o->owner->energy = o->owner->max_energy = 0x18;
}

char sub_04ee70(void)
{
    return 0x12;
}

int sub_04ee80(void)
{
    return 1000;
}
