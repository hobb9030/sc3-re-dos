/* The sixth ship of the second weapons module, SC3.EXE 0x53650-0x5384F: sub_053650, sub_0536b0,
   sub_053780 (the computer pilot: `ang` declared first, before s and back, puts o and a in the
   original registers - 04.12, build/v/ss3/tyswp.py). */
#include "mship.h"

extern signed char dat_0c3557;
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int vec_angle_from_xy(int y, int x);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_053650(struct mobj *o);

void sub_053650(struct mobj *o)
{
    unsigned char a;

    if (o->wait > 0) {
        o->wait--;
        return;
    }
    a = o->facing;
    if (sub_049660(o, &a) > 0) {
        o->facing = a;
        o->flags |= 0x20;
        vec_set_polar(&o->vel, 0x400000, a);
    }
    o->wait = 1;
}

void sub_0536b0(struct mobj *o)
{
    struct mship *s;
    struct missile m;
    struct mobj *p;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing + 0x80;
    m.flags = o->flags & 3 | 0x8000;
    m.dist = fixmul(0x180000, 0x2BDC1) >> 16;
    m.speed = 0x20;
    m.hp = 1;
    m.mass = (o->owner->f1c ? 1 : 0) + 2;
    m.life = 0x1E;
    m.update = sub_053650;
    m.wait2 = fixmul(0x40000, 0x2BDC1) >> 16;
    m.sprite = 0x4C;
    m.f47 = 0;
    p = weapon_spawn_missile(&m);
    p->wait = 1;
    p->owner = s;
    melee_object_append(p);
}

void sub_053780(struct mobj *o, struct ai *a, int x)
{
    unsigned char ang;
    struct mship *s;
    unsigned char back;

    sub_048c00(o, a, x);
    s = o->owner;
    s->keys &= ~0x10;
    if (s->special_wait == 0 && a->ship.obj && a->ship.dist <= 0x18) {
        back = o->vel.angle + 0x80;
        ang = vec_angle_from_xy(a->ship.obj->old.y - o->old.y, a->ship.obj->old.x - o->old.x);
        if (ang - (o->facing + 0x80) + 0x40 <= 0x80
                && (a->ship.dist <= 8 || (unsigned char)(ang + 0x80 - a->ship.obj->vel.angle + 0x40) <= (unsigned char)0x80)
                && (!(SHIP_STATE(s) & 0x140) || (unsigned char)(ang - back + 0x40) <= (unsigned char)0x80))
            s->keys |= 0x10;
    }
}
