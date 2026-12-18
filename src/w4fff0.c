/* A ship of the weapons module, SC3.EXE 0x500F0-0x5011F: sub_0500f0, sub_050100, sub_050110. */
#include "mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);

void sub_0500f0(struct mobj *o)
{
    o->owner->f1e = 5;
}

char sub_050100(void)
{
    return 0x14;
}

int sub_050110(void)
{
    return 1000;
}
