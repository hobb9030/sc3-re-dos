/* The Kohr-Ah ship (weapons module), SC3.EXE 0x4F500-0x4F5DF: sub_04f500, sub_04f570,
   sub_04f5b0, sub_04f5c0, sub_04f5d0. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9b0c[];
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
char ship_ai_weapon_would_hit(struct mobj *o, struct mobj *t, short r);
void sub_04f410(struct mobj *o);

void sub_04f500(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -21)) {
        sub_04f410(o);
        play_sfx(0xE96, 1, 0);
        s->special_wait = 9;
    }
    if (SHIP_STATE(s) & 8)
        s->flags2 |= 8;
    else
        s->flags2 &= ~8;
}

void sub_04f570(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    s->special_reload = 0;
    if (s->weapon_wait == 0 && (SHIP_STATE(s) & 8) && (SHIP_STATE(s) & 0x800))
        s->weapon_wait++;
}

void sub_04f5b0(struct mobj *o)
{
    o->owner->f1d = 0x24;
}

char sub_04f5c0(void)
{
    return 0x2A;
}

int sub_04f5d0(void)
{
    return 1000;
}
