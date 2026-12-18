/* The sixth ship of the weapons module, SC3.EXE 0x4CAD0-0x4CC1F: sub_04cad0, sub_04cb90. */
#include <stdlib.h>
#include "mship.h"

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

unsigned char sub_04cad0(struct mobj *o, struct mobj **out)
{
    struct mship *s;
    struct missile m;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x50;
    m.speed = 0x23;
    m.hp = 2;
    m.mass = 1;
    m.life = 0x40;
    m.update = sub_04cc90;
    m.wait2 = 1;
    m.sprite = 0x25;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    (*out)->owner = s;
    (*out)->hit = sub_04d1c0;
    (*out)->wait2 = 0;
    s->sfx[0] = (melee_rand(0) & 1 ? 1 : 0) + 0xE8A;
    return 1;
}

void sub_04cb90(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;
    struct aitgt *t;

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
    a->ship.mode = 2;
    sub_048c00(o, a, x);
    if (s->special_wait == 0) {
        s->keys &= ~0x10;
        if (a->ship.obj && a->ship.dist < 0x16)
            s->keys |= 0x10;
    }
    if (s->weapon_wait == 0) {
        s->keys &= ~8;
        if (!(s->keys & 0x10) && s->special_reload < 0x10)
            s->keys |= 8;
    }
}
