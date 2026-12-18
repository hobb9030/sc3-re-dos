/* SC3.EXE 0x50A70-0x50B6F: sub_050a70. */
#include "mship.h"

extern char dat_0a9bc4[];
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
struct mobj *melee_object_last(void);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_051660(struct mobj *o);
void sub_050a30(struct mobj *o, struct mobj *by, struct hitpt at);

int sub_050a70(struct mobj *o, struct mobj **out)
{
    struct missile m;
    struct mship *s;
    struct mobj *e;
    struct mobj *p;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.sprite = 0x3C;
    m.f47 = 0x3E;
    p = o->next;
    e = p;
    if (p->wait == 0 && (SHIP_STATE(s) & 0x10) && (SHIP_STATE(s) & 3)) {
        if (SHIP_STATE(s) & 2)
            p->wait2 += 0x10;
        else
            p->wait2 -= 0x10;
        e->wait = 4;
    }
    m.facing = o->facing + e->wait2;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x26;
    m.speed = 0x78;
    m.hp = 2;
    m.mass = 3;
    m.life = 0xC;
    m.update = 0;
    m.wait2 = 1;
    *out = weapon_spawn_missile(&m);
    (*out)->hit = sub_050a30;
    return 1;
}
