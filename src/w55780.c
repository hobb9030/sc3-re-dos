/* The twelfth ship of the second weapons module, SC3.EXE 0x55780-0x55D7F: sub_055780,
   sub_055890, sub_055930, sub_055b50, sub_055b60, sub_055c10, sub_055ce0, sub_055d40, sub_055d60,
   sub_055d70. */
#include "mship.h"

#pragma pack(1)
struct player_input {               /* 5 bytes */
    void *button_state;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer */
};
#pragma pack()

extern struct player_input player_input[2];
extern int dat_0c21f0, dat_0c21f4;
extern short dat_0c37a8[];
extern char dat_0a9d9c[];
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void melee_object_free(struct mobj *o);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void melee_queue_ship_push(unsigned short side, int n);
void melee_queue_ship_remove(unsigned short side, int n);
void sub_055b60(struct mobj *o);
struct mobj *sub_055c10(struct mobj *o, struct mobj *by, struct hitpt at);

typedef void (*hitfn)(struct mobj *o, struct mobj *by, struct hitpt at);

unsigned char sub_055780(struct mobj *o, struct mobj **out)
{
    struct missile m;
    int dx, dy;

    m.facing = o->facing;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x20;
    m.speed = 0x50;
    m.hp = 1;
    m.mass = (o->owner->f1c ? 1 : 0) + 1;
    m.life = 10;
    m.update = 0;
    m.wait2 = 1;
    m.sprite = 0x5B;
    m.f47 = 0;
    dx = -fixmul(0x400000, fsin(m.facing));
    dy = fixmul(0x400000, fcos(m.facing));
    m.x = o->pos.x + dx;
    m.y = o->pos.y + dy;
    out[0] = weapon_spawn_missile(&m);
    m.x = o->pos.x - dx;
    m.y = o->pos.y - dy;
    out[1] = weapon_spawn_missile(&m);
    return 2;
}

struct mobj *sub_055890(struct mobj *o)
{
    struct mship *s;
    struct missile m;
    struct mobj *p;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.facing = o->facing + 0x80;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x64;
    m.speed = 0x78;
    m.hp = 1;
    m.mass = 0;
    m.life = 10;
    m.update = 0;
    m.wait2 = 0;
    m.sprite = 0x5C;
    m.f47 = 0;
    p = weapon_spawn_missile(&m);
    p->hit = (hitfn)sub_055c10;
    p->owner = s;
    return p;
}

void sub_055930(struct mobj *o, struct ai *a, int x)
{
    struct mship *s, *q;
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
    if (t->obj && (q = t->obj->owner) && !(q->side & 0x20)) {
        if (!(q->side & 0x2000))
            t->mode = 0;
        else
            t->mode = 2;
    }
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
    p = sub_055890(&c);
    if (!p)
        return;
    if (p->flags & 8)
        p->pos = p->old;
    r = dat_0c37a8[player_input[(o->flags & 2) >> 1].kind];
    dat_0c21f0 = 4;
    dat_0c21f4 = 0xF;
    if (sub_0480a0(p, t->obj, p->life, r))
        s->keys |= 0x10;
    dat_0c21f4 = dat_0c21f0 = -1;
    melee_object_free(p);
}

void sub_055b50(void)
{
}

void sub_055b60(struct mobj *o)
{
    struct mship *s;
    struct mobj *t;

    s = o->owner;
    t = o->f43;
    if (s->crew == 0 && s->ent->life == 1 && (s->ent->flags & 0x440) == 0x440) {
        o->life = 0;
        o->flags |= 0x10;
    }
    if (t && t->owner) {
        if (s->special_reload == 0) {
            if (t->owner->keys & 3)
                t->owner->keys ^= 3;
            s->special_reload++;
        }
        o->pos = t->pos;
        if (o->life <= 1)
            melee_queue_ship_remove(t->flags, 0x8A);
        return;
    }
    o->life = 0;
    o->flags |= 0x10;
}

struct mobj *sub_055c10(struct mobj *o, struct mobj *by, struct hitpt at)
{
    struct mship *s;
    struct mobj *g;

    s = o->owner;
    if (by->flags & 4) {
        g = melee_object_new(dat_0a9d9c);
        if (g) {
            g->hp = 0;
            g->life = 200;
            g->flags = o->flags & 3 | 0x440;
            g->update = sub_055b60;
            g->f43 = by;
            g->owner = o->owner;
            entity_set_class(g, 0);
            melee_object_insert_before(g, melee_object_first());
        }
        o->life = 0;
        o->flags |= 0x10;
        play_sfx(s->sfx[3], 1, 0);
        melee_queue_ship_push(by->flags, 0x8A);
        return 0;
    }
    return projectile_impact(o, by, at);
}

void sub_055ce0(struct mobj *o)
{
    struct mship *s;
    struct mobj *p;

    s = o->owner;
    s->special_reload = 0;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -3)) {
        play_sfx(s->sfx[2], 1, 0);
        if (p = sub_055890(o))
            melee_object_append(p);
        s->special_wait = 4;
    }
}

void sub_055d40(struct mobj *o)
{
    o->owner->f1d = 0x1E;
    o->owner->f1e = 3;
}

char sub_055d60(void)
{
    return 0x14;
}

int sub_055d70(void)
{
    return 1000;
}
