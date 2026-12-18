/* The fourth ship of the second weapons module, SC3.EXE 0x531F0-0x5323F: sub_0531f0,
   sub_053200, sub_053230. */
#include "mship.h"

extern char dat_0a9c88[];
int sub_0497f0(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void sub_052d50(struct mobj *o);
void sub_053020(struct mobj *o, struct mobj *by, struct hitpt at);

signed char sub_0531f0(char a)
{
    return a ? 8 : 4;
}

void sub_053200(struct mobj *o)
{
    o->owner->f1e = 6;
    o->owner->mass = 2;
    o->owner->max_crew = o->owner->crew = sub_0531f0(1);
}

int sub_053230(void)
{
    return 1000;
}
