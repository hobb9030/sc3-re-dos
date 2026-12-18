/* The fourth ship of the weapons module, SC3.EXE 0x4BD20-0x4BE2F: sub_04bd20, sub_04bd60. */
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

unsigned char sub_04bd20(struct mobj *o, struct mobj **out)
{
    if (entity_get_sprite_set_idx(o) == (char)0x1D) {
        o->hit = sub_04c5f0;
        entity_set_sprite_set(o, 0x1E);
    } else {
        o->hit = ship_on_hit;
        entity_set_sprite_set(o, 0x1D);
    }
    *out = 0;
    return 0;
}

void sub_04bd60(struct mobj *o)
{
    struct mship *s;
    struct missile m;
    struct mobj *e;
    int vx, vy;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing + 0x80;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x64;
    m.speed = 0x3C;
    m.hp = 4;
    m.mass = 1;
    m.life = 0x40;
    m.wait2 = 0;
    m.update = sub_04c420;
    m.sprite = 0x1F;
    m.f47 = 0;
    e = weapon_spawn_missile(&m);
    if (e) {
        e->owner = s;
        vec_get(&o->vel, &vx, &vy);
        vec_add(&e->vel, vx, vy);
        melee_object_append(e);
    }
}
