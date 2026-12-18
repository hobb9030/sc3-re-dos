/* The seventh ship of the second weapons module, SC3.EXE 0x53990-0x53B8F: sub_053990,
   sub_053a20. */
#include <stdlib.h>
#include "mship.h"

struct srect {
    short x0, y0, x1, y1;
};

extern char dat_0a9cd8[], dat_0a9ce8[];
int coord_delta_wrap_x(int d);
unsigned isqrt32(unsigned n);
short *entity_get_sprite_rect(struct mobj *o, struct srect *r);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_049f30(struct mobj *o);
void sub_049fd0(struct mobj *o, struct mobj *by, struct hitpt at);

unsigned char sub_053990(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x38;
    m.speed = 0x78;
    m.hp = 1;
    m.mass = 2;
    m.life = 10;
    m.update = 0;
    m.wait2 = 3;
    m.sprite = 0x4E;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    return 1;
}

void sub_053a20(struct mobj *e, struct mobj *o, signed char n)
{
    struct mobj *c;
    struct srect r;
    signed char a;
    int cx, cy, rx, ry;

    if (e->owner->side & 0x40)
        return;
    a = e->vel.angle + 0x80;
    cx = fixmul(0xFA0000, fcos(a));
    cy = fixmul(0xFA0000, fsin(a));
    while (--n != (signed char)-1) {
        c = melee_object_new(dat_0a9cd8);
        ship_add_crew(e->owner, -1);
        melee_object_append(c);
        c->hp = 1;
        c->flags = 0x4408;
        c->life = 300;
        entity_set_class(c, 1);
        entity_set_color(c, 2);
        c->update = sub_049f30;
        c->hit = sub_049fd0;
        c->owner = e->owner;
        c->f43 = o->owner->ent;
        entity_get_sprite_rect(e, &r);
        rx = melee_rand(0) % (r.x1 - r.x0);
        ry = melee_rand(0) % (r.y1 - r.y0);
        c->old.x = e->old.x + cx + (rx << 16);
        c->old.y = e->old.y + cy + (ry << 16);
    }
}
