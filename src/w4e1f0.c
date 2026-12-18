/* The eighth ship of the weapons module, SC3.EXE 0x4E1F0-0x4E38F: sub_04e1f0, sub_04e350. */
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

void sub_04e1f0(struct mobj *o)
{
    struct mship *s;
    struct mobj *e;
    unsigned char f1e, f1d;
    unsigned short r;

    s = o->owner;
    if (!(SHIP_STATE(s) & 0x10) || s->special_wait != 0)
        return;
    if (s->energy < 0) {
        ship_add_energy(s, 0);
        return;
    }
    if (s->crew <= 1)
        return;
    ship_add_energy(s, 0);
    ship_add_crew(s, -1);
    s->flags &= 0x3F;
    if (o->wait2 == 0)
        o->wait2++;
    f1e = s->f1e;
    s->f1e = 0xC;
    f1d = s->f1d;
    s->f1d = 0x48;
    r = ship_apply_thrust(o);
    SHIP_STATE(s) &= ~0x1C0;
    SHIP_STATE(s) |= r;
    s->f1e = f1e;
    s->f1d = f1d;
    for (e = melee_object_first(); e; e = e ? e->next : 0) {
        if (entity_get_sprite_set_idx(e) == (char)0x28 && (e->flags & 3) == (o->flags & 3))
            break;
    }
    if (!e) {
        e = melee_object_new(dat_0a9a80);
        e->flags = o->flags & 3 | 0x540;
        e->pos = o->pos;
        e->owner = s;
        e->facing = o->facing;
        e->update = sub_04e350;
        entity_set_class(e, 4);
        entity_set_sprite_set(e, 0x28);
        melee_object_append(e);
    }
    e->life = 0x14;
    play_sfx(s->sfx[2], 1, 0);
    s->special_wait = 7;
}

void sub_04e350(struct mobj *o)
{
    struct mship *s;
    struct mobj *sh;

    s = o->owner;
    if (s && (sh = s->ent)) {
        if (o->facing != sh->facing) {
            o->facing = sh->facing;
            o->flags |= 0x20;
        }
        o->pos = sh->pos;
    }
}
