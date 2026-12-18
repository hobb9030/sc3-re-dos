/* The sixth ship of the second weapons module, SC3.EXE 0x53850-0x5398F: sub_053850, sub_053900,
   sub_053960, sub_053970, sub_053980. */
#include "mship.h"

extern signed char dat_0c3557;
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int vec_angle_from_xy(int y, int x);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_053650(struct mobj *o);
void sub_0536b0(struct mobj *o);

unsigned char sub_053850(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = fixmul(0x140000, 0x2BDC1) >> 16;
    m.speed = 0x78;
    m.hp = 1;
    m.mass = 1;
    m.life = 10;
    m.update = 0;
    m.wait2 = fixmul(0x10000, 0x2BDC1) >> 16;
    m.sprite = 6;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    return 1;
}

void sub_053900(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -3)) {
        play_sfx(0xEBF, 1, 0);
        sub_0536b0(o);
        s->special_wait = dat_0c3557;
    }
}

void sub_053960(struct mobj *o)
{
    o->owner->f1d = 0x3C;
}

char sub_053970(void)
{
    return 0x1E;
}

int sub_053980(void)
{
    return 1000;
}
