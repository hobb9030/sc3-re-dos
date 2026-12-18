/* A copy of the seventh ship of the weapons module (w4d7a0.c), drafts: sub_050220 (0x50220),
   sub_0502e0 (0x502E0). */
#include "../mship.h"

int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void entity_prev_frame(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
int vec_angle_from_xy(int y, int x);
void sub_0501e0(struct mobj *o);
void sub_050220(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_050220(struct mobj *o, struct mobj *by, struct hitpt at)
{
    struct mobj *e;
    int m;
    short n;

    m = o->mass;
    if (by->owner == o->owner && !(by->flags & 4))
        return;
    e = projectile_impact(o, by, at);
    if (!e)
        return;
    e->owner = o->owner;
    if (!(by->flags & 4))
        e->f43 = 0;
    else
        e->f43 = by;
    n = ((short)m * 8 + 9) / 10;
    e->old = by->old;
    if (n == 0)
        n = 1;
    e->wait2 = n;
    e->life = n * 2 - 1;
    e->update = sub_0501e0;
    entity_set_sprite_set(e, 0x3A);
}

