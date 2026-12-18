/* The second ship of the second weapons module, SC3.EXE 0x51C30-0x51F7F: sub_051c30,
   sub_051ce0, sub_051d80, sub_051f70. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9c00[], dat_0a9c0c[], dat_0a9c18[], dat_0a9c28[];
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void melee_queue_ship_push(unsigned short side, int n);
void sub_0521d0(struct mobj *o);
void sub_052300(struct mobj *o);
void sub_052340(struct mobj *o);
void melee_queue_ship_remove(unsigned short side, int n);
void sub_051f80(struct mobj *o);
struct mobj *sub_0523e0(struct mobj *o, struct mobj *by, struct hitpt at);

#pragma pack(1)
struct player_input {               /* 5 bytes */
    void *button_state;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer */
};
#pragma pack()

extern struct player_input player_input[2];
extern int dat_0c21f0, dat_0c21f4;
extern short dat_0c33ec[];
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void melee_object_free(struct mobj *o);

typedef void (*hitfn)(struct mobj *o, struct mobj *by, struct hitpt at);

unsigned char sub_051c30(struct mobj *o, struct mobj **out)
{
    struct missile m;

    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x8100;
    m.dist = 0xA0;
    m.speed = 0x28;
    m.hp = 2;
    m.mass = 4;
    m.life = 0x3C;
    m.update = sub_051f80;
    m.wait2 = 1;
    m.sprite = 0x42;
    m.f47 = 0;
    *out = weapon_spawn_missile(&m);
    (*out)->name = dat_0a9c00;
    (*out)->wait = 2;
    (*out)->f24 = 4;
    return 1;
}

struct mobj *sub_051ce0(struct mobj *o)
{
    struct mship *s;
    struct missile m;
    struct mobj *p;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing + 0x80;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x50;
    m.speed = 0x78;
    m.hp = 1;
    m.mass = 0;
    m.life = 10;
    m.update = 0;
    m.wait2 = 0;
    m.sprite = 0x44;
    m.f47 = 0;
    p = weapon_spawn_missile(&m);
    p->hit = (hitfn)sub_0523e0;
    p->owner = s;
    return p;
}

void sub_051d80(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;
    struct aitgt *t;
    struct mobj *e, *p;
    struct mobj c;
    short r;

    s = o->owner;
    t = &a->threat;
    if (t->obj && t->mode == (char)2) {
        if (t->obj->flags & 0x400) {
            if (t->obj->mass || (t->obj->flags & 0x4000)) {
                t->dist >>= 1;
                if (t->dist == 0)
                    t->dist = 1;
                if (t->obj->mass)
                    t->obj = 0;
                else
                    t->mode = 0;
            }
        } else {
            t->mode = 0;
        }
    }
    t = &a->ship;
    if (t->obj)
        t->mode = 2;
    sub_048c00(o, a, x);
    if (s->special_wait != 0)
        return;
    s->keys &= ~0x10;
    if (!t->obj)
        return;
    for (e = melee_object_first(); e; e = e ? e->next : 0) {
        if (e->f43 == t->obj && (e->flags & 0x40) && (e->flags & 3) == (o->flags & 3) && e->life >= 5)
            break;
    }
    if (e)
        return;
    c = *o;
    c.pos.x = c.old.x + c.vel.x;
    c.pos.y = c.old.y + c.vel.y;
    c.old = c.pos;
    p = sub_051ce0(&c);
    if (!p)
        return;
    if (p->flags & 8)
        p->pos = p->old;
    r = dat_0c33ec[player_input[(o->flags & 2) >> 1].kind];
    dat_0c21f0 = 4;
    dat_0c21f4 = 0xF;
    if (sub_0480a0(p, t->obj, p->life, r))
        s->keys |= 0x10;
    dat_0c21f4 = dat_0c21f0 = -1;
    melee_object_free(p);
}

void sub_051f70(void)
{
}
