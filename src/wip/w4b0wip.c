/* The second ship of the weapons module, drafts: sub_04b000 (0x4B000, the weapon: five missiles,
   one from the nose and two pairs to the sides, the ship's velocity added).
   The original's range ends at 0x4B407 (the loop condition), so the last ~10 differing lines
   are only the window. Rewrite round (24.11): 153 -> 67: `m.facing = o->facing + 0x40; a =
   m.facing;` (not `m.facing = a = ...`) keeps the angle in a byte slot (40h, frame 44h) as the
   original; then the declaration order from search.py fixes the int slots of blocks 1-2.
   Left: block 1 does not store `a` to 40h; in blocks 2 and 3 the original keeps x1 (not y1) in
   ebp across the call for `-x1 - y1`, and block 3 swaps ox/oy between ebp and 30h.
   Tried (rewrite round, 24.11): separate x/y variables per block (no change - the slots do not
   follow declarations of those ints), three angle variables, `a = m.facing + 0x40` in block 1,
   all 720 placements of ox/oy/x1/y1/x2/y2 (67 at best), `pos.x - (x1 + y1)` (68),
   m.y before m.x (82). */
#include "../mship.h"

void vec_add(struct mvec *v, int x, int y);
void vec_get(struct mvec *v, int *x, int *y);
void sub_04b720(struct mobj *o);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void sub_04b420(struct mobj *o);

unsigned char sub_04b000(struct mobj *o, struct mobj **out)
{
    struct missile m;
    int oy;
    unsigned short i;
    int y2, x2, ox, y1;
    unsigned char a;
    int x1, vy, vx;

    vec_get(&o->vel, &vx, &vy);
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0;
    m.speed = 0x50;
    m.hp = 4;
    m.mass = 5;
    m.life = o->owner->f1c ? 12 : 8;
    m.update = 0;
    m.wait2 = 1;
    m.sprite = 0x15;
    m.f47 = 0;
    ox = fixmul(0, 0x2BDC1);
    oy = fixmul(-70 << 16, 0x2BDC1);
    m.facing = o->facing;
    a = o->facing + 0x40;
    x1 = fixmul(ox, fcos(a));
    y1 = fixmul(oy, fsin(a));
    x2 = fixmul(ox, fsin(a));
    y2 = fixmul(oy, fcos(a));
    m.x = o->pos.x + (x1 - y1);
    m.y = o->pos.y + (y2 + x2);
    out[0] = weapon_spawn_missile(&m);
    ox = fixmul(38 << 16, 0x2BDC1);
    oy = fixmul(-25 << 16, 0x2BDC1);
    m.facing = o->facing + 0x40;
    a = m.facing;
    x1 = fixmul(ox, fcos(a));
    y1 = fixmul(oy, fsin(a));
    x2 = fixmul(ox, fsin(a));
    y2 = fixmul(oy, fcos(a));
    m.x = o->pos.x + (x1 - y1);
    m.y = o->pos.y + (x2 + y2);
    out[1] = weapon_spawn_missile(&m);
    m.facing = o->facing - 0x40;
    m.x = o->pos.x + (-x1 - y1);
    m.y = o->pos.y + (y2 - x2);
    out[2] = weapon_spawn_missile(&m);
    ox = fixmul(38 << 16, 0x2BDC1);
    oy = fixmul(-3 << 16, 0x2BDC1);
    m.facing = o->facing + 0x40;
    a = m.facing;
    x1 = fixmul(ox, fcos(a));
    y1 = fixmul(oy, fsin(a));
    x2 = fixmul(ox, fsin(a));
    y2 = fixmul(oy, fcos(a));
    m.x = o->pos.x + (x1 - y1);
    m.y = o->pos.y + (x2 + y2);
    out[3] = weapon_spawn_missile(&m);
    m.facing = o->facing - 0x40;
    m.x = o->pos.x + (-x1 - y1);
    m.y = o->pos.y + (y2 - x2);
    out[4] = weapon_spawn_missile(&m);
    for (i = 0; i < 5; i++) {
        vec_add(&out[i]->vel, vx, vy);
        out[i]->old.x -= vx;
        out[i]->old.y -= vy;
    }
    return 5;
}
