/* The eighth ship of the second weapons module, SC3.EXE 0x545C0-0x5478F: sub_0545c0,
   sub_0546f0, sub_054750, sub_054770, sub_054780. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9d20[], dat_0a9d30[];
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_053e90(struct mobj *o);
void sub_054310(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_0541c0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_0543c0(struct mobj *o);

void sub_0545c0(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
    struct aitgt *t, *u;
    struct mobj *e;

    s = o->owner;
    t = &a->threat;
    a->ship.mode = 0;
    if (t->obj && t->mode == (char)2) {
        if (!(t->obj->flags & 0x4000) || t->dist <= 8) {
            if (!(t->obj->flags & 0x400) || t->obj->mass >= 4 && t->dist == 2 && a->ship.dist > 16)
                t->mode = 0;
        }
    }
    sub_048c00(o, a, x);
    if (s->special_wait == 0) {
        s->keys &= ~0x10;
        u = &a->ship;
        e = u->obj;
        if (e) {
            q = e->owner;
            if (s->crew > s->max_crew / 4 && !(q->side & 0x10)) {
                if (s->special_reload < 6 || (unsigned short)q->f47 <= 0x19 && !(SHIP_STATE(q) & 0x40)
                        || u->dist <= 12 && (s->keys & 3) && (signed char)(s->max_energy / 2) <= s->energy)
                    s->keys |= 0x10;
            }
        }
    }
    s->special_reload = 0;
}

void sub_0546f0(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->crew > 1 && s->special_wait == 0 && ship_add_energy(s, -8)) {
        play_sfx(0xEC4, 1, 0);
        sub_0543c0(o);
        s->special_wait = 9;
    }
}

void sub_054750(struct mobj *o)
{
    o->owner->weapon_reload = 4;
    o->owner->weapon_cost = 4;
}

char sub_054770(void)
{
    return 0x2A;
}

int sub_054780(void)
{
    return 1000;
}
