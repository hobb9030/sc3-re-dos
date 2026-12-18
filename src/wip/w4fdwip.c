/* A ship of the weapons module, draft: sub_04fd60 (0x4FD60: `add edx, eax` against our
   `add eax, edx`; operand orders, casts, a temporary of every type for the remainder or the
   facing, the position of the facing store, permute.py 10 rounds tried). sub_04ff90 and
   sub_0500e0 are in w4ff90.c.
   Near round (24.11): 10 operand orders/casts of the facing sum (best: `o->facing +
   melee_rand(0) % 4 - 2` = 4 lines, same) - no gain. */
#include "../mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);

unsigned char sub_04fd60(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = melee_rand(0) % 4 + o->facing - 2;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x3C;
    m.speed = 0x3C;
    m.hp = 1;
    m.mass = (o->owner->f1c ? 1 : 0) + 1;
    m.life = 0xF;
    m.update = 0;
    m.wait2 = 1;
    m.sprite = 0x37;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    return 1;
}
