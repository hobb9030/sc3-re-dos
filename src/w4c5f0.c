/* The fourth ship of the weapons module, SC3.EXE 0x4C5F0-0x4C7AF: sub_04c5f0, sub_04c720,
   sub_04c770, sub_04c790, sub_04c7a0. */
#include <stdlib.h>
#include "mship.h"

char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void vec_add(struct mvec *v, int x, int y);
void vec_get(struct mvec *v, int *x, int *y);
void sub_04c420(struct mobj *o);
void sub_04c5f0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_04be30(struct mobj *o, struct mobj *e);
extern char dat_0a99f4[];
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_draw_world_line(int x1, int y1, int x2, int y2, int color);
int vec_angle_from_xy(int y, int x);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
void sub_04bd60(struct mobj *o);
void sub_04c310(struct mobj *o);

void sub_04c5f0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    unsigned char a;
    int dx, dy;
    struct mobj *g;

    if (by->flags & 4) {
        dx = coord_delta_wrap_x(at.x - o->old.x);
        a = vec_angle_from_xy(coord_delta_wrap_y(at.y - o->old.y), dx);
        if (a - o->facing + 0x20 < 0x40) {
            dx = coord_delta_wrap_x(o->old.x - by->old.x);
            dy = coord_delta_wrap_x(o->old.y - by->old.y);
            o->facing = a;
            g = melee_object_new(dat_0a99f4);
            g->update = sub_04c310;
            g->flags = o->flags & 3 | 0x2440;
            g->facing = a - by->facing;
            g->life = 0x14;
            g->vel.x = dx - (dx >> 2);
            g->vel.y = dy - (dy >> 2);
            g->owner = o->owner;
            g->f43 = by;
            entity_set_class(g, 0);
            melee_object_insert_before(g, o);
            o->hit = ship_on_hit;
            o->flags |= 0x80;
            return;
        }
        ship_on_hit(o, by, at);
    } else {
        ship_on_hit(o, by, at);
    }
}

void sub_04c720(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -3)) {
        sub_04bd60(o);
        s->special_wait = 10;
        play_sfx(s->sfx[2], 1, 0);
    }
}

void sub_04c770(struct mobj *o)
{
    o->owner->f1e = 6;
    o->owner->turn_rate = 0xC;
}

char sub_04c790(void)
{
    return 0x14;
}

int sub_04c7a0(void)
{
    return 1000;
}
