/* SC3.EXE 0x541C0-0x543BF: sub_0541c0, sub_054310. */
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

void sub_0541c0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    struct mobj *g;
    unsigned char c, l, d, r, a;

    if (by->mass > 100) {
        g = melee_object_new(dat_0a9d20);
        *g = *o;
        entity_set_sprite_set(g, 0x52);
        g->flags &= 0xF7DF;
        g->flags |= 0x20;
        g->pos = g->old;
        c = g->vel.angle;
        d = 0x100 - c;
        g->hit = sub_054310;
        r = c; r += 0x40;
        l = c - 0x40;
        if (d == 0)
            a = !(g->wait & 1) ? r : l;
        else
            a = d <= (unsigned char)0x80 ? l : r;
        g->facing = a;
        vec_set_polar(&g->vel, 0x400000, a);
        melee_object_append(g);
        vec_set_polar(&o->vel, 0x400000, a);
        o->flags |= 0x90;
    } else if (o->owner != by->owner) {
        o->wait2 = 0;
        projectile_impact(o, by, at);
        o->flags |= 0x90;
    } else if (by->flags & 4) {
        play_sfx(0xEC6, 1, 0);
        ship_add_crew(by->owner, 1);
        o->flags |= 0x90;
    }
    if (o->flags & 0x10) {
        o->hp = 0;
        o->flags &= ~0x50;
        o->life = 0;
        o->flags |= 0x40;
        o->owner->special_reload--;
    }
}

void sub_054310(struct mobj *o, struct mobj *by, struct hitpt at)
{
    if (by->mass > 100) {
        play_sfx(0xE76, 1, 0);
        o->flags |= 0x90;
    } else if (o->owner != by->owner) {
        o->wait2 = 0;
        projectile_impact(o, by, at);
        o->flags |= 0x90;
    } else if (by->flags & 4) {
        play_sfx(0xEC6, 1, 0);
        ship_add_crew(by->owner, 1);
        o->flags |= 0x90;
    }
    if (o->flags & 0x10) {
        o->hp = 0;
        o->flags &= ~0x50;
        o->life = 0;
        o->flags |= 0x40;
        o->owner->special_reload--;
    }
}
