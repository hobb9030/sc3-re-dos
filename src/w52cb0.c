/* The fourth ship of the second weapons module, SC3.EXE 0x52CB0-0x5301F: sub_052cb0,
   sub_052d50, sub_052dd0, sub_052f30, sub_053010. */
#include "mship.h"

extern char dat_0a9c88[];
int sub_0497f0(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void sub_052d50(struct mobj *o);
void sub_053020(struct mobj *o, struct mobj *by, struct hitpt at);

unsigned char sub_052cb0(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3;
    m.dist = 0x50;
    m.speed = 0x28;
    m.hp = 1;
    m.mass = 2;
    m.life = 0x3C;
    m.update = sub_052d50;
    m.wait2 = 1;
    m.sprite = 0x48;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    (*out)->name = dat_0a9c88;
    (*out)->wait = 0;
    (*out)->f24 = 4;
    return 1;
}

void sub_052d50(struct mobj *o)
{
    unsigned char a;
    short sp;

    a = o->facing;
    if (o->wait > 0) {
        o->wait--;
    } else {
        if (sub_0497f0(o, &a) > 0) {
            o->facing = a;
            o->flags |= 0x20;
        }
        o->wait = 0;
    }
    sp = (0x3C - o->life) * 4 + 0x28;
    sp = sp < 0x28 ? sp : 0x28;
    vec_set_polar(&o->vel, sp << 17, a);
}

void sub_052dd0(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
    struct aitgt *t;
    short v;

    s = o->owner;
    t = &a->threat;
    v = -1;
    if (t->obj && t->mode == (char)2) {
        v = 0;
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
            v = 1;
        }
    }
    if (s->special_wait == 0) {
        s->keys &= ~0x10;
        if (v) {
            if (o->life <= 2 && (v > 0 || t->obj) && t->dist <= 2
                    && (v > 0 || (t->obj->flags & 4) || sub_0480a0(t->obj, o, 2, 0))
                    && (melee_rand(0) & 3))
                s->keys |= 0x10;
            t->obj = 0;
        }
    }
    t = &a->ship;
    if (t->obj && (q = t->obj->owner) && !(q->side & 0x20)) {
        if (!(q->side & 0x2000))
            t->mode = 0;
        else
            t->mode = 2;
    }
    sub_048c00(o, a, x);
}

void sub_052f30(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if (o->flags & 8)
        o->hit = sub_053020;
    if (o->life > 2) {
        ship_add_energy(s, 2 - o->life);
        play_sfx(s->sfx[3], 1, 0);
    }
    if (!(SHIP_STATE(s) & 0x10)) {
        s->special_wait = 0;
    } else if (s->special_wait % 6 == 0 && ship_add_energy(s, -2) && s->special_wait == 0) {
        s->special_wait = s->special_reload;
        play_sfx(s->sfx[2], 1, 0);
    }
    if (s->special_wait == 0) {
        entity_set_sprite_set(o, 0x47);
        o->life = 1;
        return;
    }
    entity_set_sprite_set(o, 0x49);
    if (s->weapon_wait == 0)
        s->weapon_wait++;
    o->life = 2;
}

void sub_053010(void)
{
}
