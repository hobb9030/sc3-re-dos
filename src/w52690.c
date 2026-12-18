/* The third ship of the second weapons module, SC3.EXE 0x52690-0x5281F: sub_052690, sub_0526f0.
   */
#include "mship.h"

extern struct mobj *dat_0c3470;
extern short dat_0c3456[13], dat_0c3474;
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_object_free(struct mobj *o);
void sub_0526f0(struct mobj *o);
void sub_052820(struct mobj *o);
extern char dat_0a9c50[], dat_0a9c60[];
int coord_wrap_x(int x);
int coord_wrap_y(int y);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);
void sub_052880(struct mobj *o);
void sub_052a90(struct mobj *o);
void sub_052be0(struct mobj *o);
unsigned char sub_052590(struct mobj *o, struct mobj **out);

void sub_052690(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;

    s = o->owner;
    if (dat_0c3470 && s->special_wait) {
        melee_object_free(dat_0c3470);
        dat_0c3470 = 0;
    }
    if (s->energy < s->max_energy && (s->special_wait == 0 || (signed char)melee_rand(0) < 0x14))
        s->keys |= 0x10;
    else
        s->keys &= ~0x10;
    sub_048c00(o, a, x);
}

void sub_0526f0(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if (!(o->flags & 4)) {
        s->ent->on_death = sub_0526f0;
        return;
    }
    o->mass = 1;
    o->flags = o->flags & 3 | 0x10C;
    o->update = s->pre;
    o->commit = s->special;
    o->on_death = (void (*)(struct mobj *))s->weapon;
    s->pre = sub_052a90;
    s->special = sub_052be0;
    s->weapon = sub_052590;
    s->crew = 8;
    s->energy = 12;
    s->f1d = 0x40;
    s->f1e = 0x10;
    s->turn_reload = 0;
    s->thrust_reload = 0;
    s->special_reload = 0;
    s->keys = 0;
    SHIP_STATE(s) = 0;
    s->regen_wait = 0;
    s->weapon_wait = 0;
    s->special_wait = 0;
    o->wait = 0;
    o->wait2 = 0;
    o->life = 1;
    o->facing = (unsigned char)melee_rand(1) / 16 * 16;
    entity_set_class(o, 4);
    entity_set_sprite_set(o, 0x45);
    do {
        o->old.x = coord_wrap_x((melee_rand(1) & 0x3FFF) << 16);
        o->old.y = coord_wrap_y((melee_rand(1) & 0x3FFF) << 16);
    } while (sub_050550(o) || sub_050700(o));
    o->f43 = s->ent;
}
