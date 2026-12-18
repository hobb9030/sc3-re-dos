/* The eighth ship of the weapons module, SC3.EXE 0x4DBD0-0x4DD6F: sub_04dbd0. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9a70[], dat_0a9a80[];
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void vec_get(struct mvec *v, int *x, int *y);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_04e030(struct mobj *o);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04e350(struct mobj *o);
void sub_04e390(struct mobj *o, struct mobj *by);
struct mobj *sub_04e610(struct mobj *o, struct mobj *by, struct hitpt at);
struct mobj *sub_04e660(struct mobj *o, struct mobj *by, struct hitpt at);
struct mobj *sub_04e6c0(struct mobj *o, struct mobj *by, struct hitpt at);

typedef void (*hitfn)(struct mobj *o, struct mobj *by, struct hitpt at);

unsigned char sub_04dbd0(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.flags = o->flags & 3;
    m.dist = 100;
    m.speed = 0x28;
    m.hp = 1;
    m.mass = 2;
    m.life = 0x1E;
    m.update = 0;
    m.wait2 = 1;
    m.sprite = 0x27;
    m.f47 = 0;
    m.facing = o->facing - 8;
    out[0] = weapon_spawn_missile(&m);
    out[0]->wait = 0;
    out[0]->hit = (hitfn)sub_04e660;
    out[0]->commit = sub_04e030;
    m.facing = o->facing + 8;
    out[1] = weapon_spawn_missile(&m);
    out[1]->wait = 1;
    out[1]->hit = (hitfn)sub_04e660;
    out[1]->commit = sub_04e030;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x63;
    m.mass = 4;
    m.facing = o->facing;
    out[2] = weapon_spawn_missile(&m);
    out[2]->wait = 0;
    out[2]->hit = (hitfn)sub_04e6c0;
    entity_set_class(out[2], 1);
    entity_set_color(out[2], 0xFF);
    m.facing = o->facing - 4;
    out[3] = weapon_spawn_missile(&m);
    out[3]->wait = 0;
    out[3]->hit = (hitfn)sub_04e6c0;
    entity_set_class(out[3], 1);
    entity_set_color(out[3], 0xFF);
    m.facing = o->facing + 4;
    out[4] = weapon_spawn_missile(&m);
    out[4]->wait = 0;
    out[4]->hit = (hitfn)sub_04e6c0;
    entity_set_class(out[4], 1);
    entity_set_color(out[4], 0xFF);
    return 5;
}
