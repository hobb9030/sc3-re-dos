/* The eighth ship of the weapons module, SC3.EXE 0x4E610-0x4E75F: sub_04e610, sub_04e660,
   sub_04e6c0, sub_04e6d0, sub_04e720, sub_04e740, sub_04e750. */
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

struct mobj *sub_04e610(struct mobj *o, struct mobj *by, struct hitpt at)
{
    if (!by || entity_get_class(by) != (char)1 || (o->flags & 2) >> 1 != (by->flags & 2) >> 1)
        sub_04e390(o, by);
    return 0;
}

struct mobj *sub_04e660(struct mobj *o, struct mobj *by, struct hitpt at)
{
    if (!by || entity_get_class(by) != (char)1 || (o->flags & 2) >> 1 != (by->flags & 2) >> 1) {
        sub_04e390(o, by);
        return projectile_impact(o, by, at);
    }
    return 0;
}

struct mobj *sub_04e6c0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    o->flags |= 0x80;
    return 0;
}

void sub_04e6d0(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if (s->crew < s->max_crew) {
        if (s->special_reload == 0) {
            ship_add_crew(s, 1);
            play_sfx(s->sfx[3], 1, 0);
            s->special_reload = 0x4A;
        } else {
            s->special_reload--;
        }
    } else {
        s->special_reload = 0x4A;
    }
}

void sub_04e720(struct mobj *o)
{
    o->owner->f1e = 4;
    o->owner->turn_rate = 0xC;
    o->owner->weapon_reload = 7;
}

char sub_04e740(void)
{
    return 0x14;
}

int sub_04e750(void)
{
    return 1000;
}
