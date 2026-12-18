/* The first ship of the second weapons module, SC3.EXE 0x50A30-0x50A6F: sub_050a30. */
#include "mship.h"

extern char dat_0a9bc4[];
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
struct mobj *melee_object_last(void);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_051660(struct mobj *o);

void sub_050a30(struct mobj *o, struct mobj *by, struct hitpt at)
{
    if ((o->flags & 3) != (by->flags & 3))
        projectile_impact(o, by, at);
}
