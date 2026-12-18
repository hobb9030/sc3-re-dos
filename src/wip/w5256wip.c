/* The third ship of the second weapons module, drafts: sub_052590 (0x52590), sub_0528c0
   (0x528C0, the wreck trail: registers / stack slots; forms, search.py, permute.py tried).
   sub_052820 is in w52820.c.
   sub_052590 (48 lines): the original keeps out in edx past the missile stores (copied to esi
   late) and updates m.facing / a / p->old.x with memory operands (`add byte ptr [esp+12h],40h`,
   `sub [ecx+2Fh],eax`), where wcc386 here reuses the value just computed in a register.
   Tried (rewrite round, 24.11): `m.facing = m.facing + 0x40`, `(unsigned char)0x40`,
   `a + o->facing`, `*out = p; ... out++` at the end of the loop, search.py over all 720
   declaration orders, permute.py 8 rounds (only a `while` form with the same score) - none moved
   a line.
   Near round (24.11): one exit (if/else, goto), p declared first, a second pointer q = p for
   the stores after the branches (3 forms x 2 orders) - s/p slots stay swapped (7). */
#include "../mship.h"

extern struct mobj *dat_0c3470;
extern short dat_0c3456[13], dat_0c3474;
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_object_free(struct mobj *o);
void sub_0526f0(struct mobj *o);
void sub_052820(struct mobj *o);
extern char dat_0a9c50[], dat_0a9c60[];
int coord_wrap_x(int x);
int coord_wrap_y(int y);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);
void sub_052880(struct mobj *o);
void sub_052a90(struct mobj *o);
void sub_052be0(struct mobj *o);
unsigned char sub_052590(struct mobj *o, struct mobj **out);
void sub_052560(struct mobj *o);

unsigned char sub_052590(struct mobj *o, struct mobj **out)
{
    struct missile m;
    struct mobj *p;
    int i, vx, vy;
    unsigned char a;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x2B;
    m.speed = 0x60;
    m.hp = 1;
    m.mass = 1;
    m.life = 5;
    m.update = 0;
    m.wait2 = 1;
    m.sprite = 0x46;
    m.f47 = 0;
    for (i = 0, a = i << 6; i < 3; i++) {
        m.facing = o->facing + a;
        if (i == 2)
            m.facing += 0x40;
        p = weapon_spawn_missile(&m);
        *out++ = p;
        vec_get(&o->vel, &vx, &vy);
        vec_add(&p->vel, vx, vy);
        p->old.x -= vx;
        p->update = sub_052560;
        p->old.y -= vy;
        a += 0x40;
    }
    return 3;
}

void sub_0528c0(struct mobj *o)
{
    struct mship *s;
    struct mobj *p;
    unsigned char a;

    s = o->owner;
    if (!(s->ent->flags & 0x40)) {
        o->update = 0;
        return;
    }
    p = melee_object_new(dat_0a9c50);
    melee_object_append(p);
    p->flags = 0x448;
    p->life = 1;
    entity_set_class(p, 3);
    entity_set_color(p, 0x13);
    entity_set_sprite_set(p, 0x45);
    p->facing = o->owner->ent->facing;
    p->old = o->old;
    if (!(o->flags & 4)) {
        a = o->mass;
        p->old.x += fixmul(0x500000, fcos(a));
        p->old.y += fixmul(0x500000, fsin(a));
        o->update = 0;
    } else {
        a = o->facing;
        p->old.x -= fixmul(fixmul(0x500000, fcos(a)), (o->life - 1) << 16);
        p->old.y -= fixmul(fixmul(0x500000, fsin(a)), (o->life - 1) << 16);
        p->old.x = coord_wrap_x(p->old.x);
        p->old.y = coord_wrap_y(p->old.y);
    }
    p->mass = a;
    p->update = sub_0528c0;
    p->on_death = sub_052880;
    p->owner = s;
}
