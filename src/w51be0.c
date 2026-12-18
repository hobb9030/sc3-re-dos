/* The first ship of the second weapons module, SC3.EXE 0x51BE0-0x51C2F: sub_051be0, sub_051bf0,
   sub_051c20. */
#include "mship.h"

extern char dat_0a9bc4[];
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
struct mobj *melee_object_last(void);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_051660(struct mobj *o);

signed char sub_051be0(char a)
{
    return a ? 0x18 : 0x10;
}

void sub_051bf0(struct mobj *o)
{
    o->owner->mass = 5;
    o->owner->max_crew = o->owner->crew = sub_051be0(1);
}

int sub_051c20(void)
{
    return 1000;
}
