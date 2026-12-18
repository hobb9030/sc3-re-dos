/* A copy of the seventh ship of the weapons module (w4d7a0.c), SC3.EXE 0x50400-0x5054F:
   sub_050400, sub_0504b0, sub_050520, sub_050530, sub_050540. */
#include "mship.h"

int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void entity_prev_frame(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
int vec_angle_from_xy(int y, int x);
void sub_0501e0(struct mobj *o);
void sub_050220(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_050120(struct mobj *o);

unsigned char sub_050400(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x8000;
    m.dist = fixmul(0x200000, 0x2BDC1) >> 16;
    m.speed = 0x20;
    m.hp = 10;
    m.mass = 10;
    m.life = 0x82;
    m.update = sub_050120;
    m.wait2 = 0;
    m.sprite = 0x39;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    (*out)->hit = sub_050220;
    (*out)->wait = 3;
    return 1;
}

void sub_0504b0(struct mobj *o)
{
    struct mship *s;
    int n;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && s->crew < s->max_crew && ship_add_energy(s, -40)) {
        play_sfx(0xE9D, 1, 0);
        n = s->max_crew - s->crew;
        if (n >= 4)
            n = 4;
        ship_add_crew(s, n);
        s->special_wait = s->special_reload;
    }
}

void sub_050520(struct mobj *o)
{
    o->owner->weapon_cost = 10;
}

char sub_050530(void)
{
    return 0x14;
}

int sub_050540(void)
{
    return 1000;
}
