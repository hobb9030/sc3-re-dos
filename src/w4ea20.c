/* The ninth ship of the weapons module, SC3.EXE 0x4EA30-0x4EA6F: sub_04ea30, sub_04ea50,
   sub_04ea60. */
#include "mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_object_clear_owner(struct mobj *o);

void sub_04ea30(struct mobj *o)
{
    o->owner->f1e = 6;
    o->owner->turn_reload = 0;
}

char sub_04ea50(void)
{
    return 0x2A;
}

int sub_04ea60(void)
{
    return 1000;
}
