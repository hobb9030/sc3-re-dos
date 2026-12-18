/* The ninth ship of the second weapons module, drafts: sub_054790 (0x54790), sub_054960
   (0x54960).
   sub_054960: the spilled o and x swap slots (o at [esp] in the original); tried copies of o or
   x into locals, `unsigned x`, the order of `s`/`t` - no gain.
   sub_054790 (101 lines): the original keeps ox/oy in ecx/esi, i in ebp and the fcos/fsin
   argument (unsigned short) in edi, computed as `mov al,..; add al,40h; movzx di,al` - the byte
   angle and its conversion are separate; wcc386 here merges them in cx (`xor ch,ch`), which
   shifts every register (same problem as sub_0543c0 in w53e0wip.c). Its `mov eax,edi; xor
   eax,edi` for `m.dist` is just wcc386's way of making a 0, not `x ^ x` (a plain 0 gives
   `mov edx,ecx; xor dl,cl` here for f47). Tried (rewrite round, 24.11): a fresh version with the
   original's store order, `out[0]/out[1]; out += 2`, `out[2 * i]`, `*out++` (103-121 lines);
   fcos/fsin of the expression without a local (118-120); `unsigned short`/`int a`; search.py
   over declarations (1500 orders) - no gain.
   (Near round, 24.11: sub_054960 not retried beyond reading - the o/x parameter slots.) */
#include "../mship.h"

void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void sub_054ab0(struct mobj *o, struct mobj *by, struct hitpt at);

unsigned char sub_054790(struct mobj *o, struct mobj **out)
{
    struct missile m;
    int i, ox, oy, x1, y1, x2, y2;
    unsigned char a;

    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0;
    m.speed = 0x78;
    m.hp = 1;
    m.mass = 1;
    m.life = 10;
    m.wait2 = 1;
    m.sprite = 0x54;
    m.f47 = 0;
    m.update = 0;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            ox = 0x140000;
            oy = -0x800000;
            break;
        case 1:
            ox = 0x400000;
            oy = -0x5C0000;
            break;
        case 2:
            ox = 0x540000;
            oy = -0x480000;
            break;
        }
        a = m.facing + 0x40;
        x1 = fixmul(ox, fcos(a));
        y1 = fixmul(oy, fsin(a));
        x2 = fixmul(ox, fsin(a));
        y2 = fixmul(oy, fcos(a));
        m.x = o->pos.x + (x1 - y1);
        m.y = o->pos.y + (x2 + y2);
        *out++ = weapon_spawn_missile(&m);
        m.x = o->pos.x + (-x1 - y1);
        m.y = o->pos.y + (y2 - x2);
        *out++ = weapon_spawn_missile(&m);
    }
    return 6;
}

void sub_054960(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;
    struct aitgt *t;
    short v;

    s = o->owner;
    t = &a->threat;
    if (s->energy == 0) {
        v = 0;
    } else {
        v = -1;
        if (t->obj && t->mode == (char)2) {
            v = 0;
            if (!(t->obj->flags & 0x400)) {
                t->mode = 0;
            } else if (t->obj->mass || (t->obj->flags & 0x4000)) {
                t->dist >>= 1;
                if (t->dist == 0)
                    t->dist = 1;
                if (t->obj->mass)
                    t->obj = 0;
                else
                    t->mode = 0;
                v = 1;
            }
        }
    }
    if (s->special_wait == 0) {
        s->keys &= ~0x10;
        if (v) {
            if ((v > 0 || t->obj) && t->dist <= 2
                    && (v > 0 || (t->obj->flags & 4) || sub_0480a0(t->obj, o, 2, 0))
                    && (melee_rand(0) & 3)) {
                s->keys |= 0x10;
                s->keys &= ~8;
            }
            t->obj = 0;
        }
    }
    if (s->energy && a->ship.obj && !(a->ship.obj->owner->side & 0x20))
        a->ship.mode = 0;
    sub_048c00(o, a, x);
}
