/* The second ship of the second weapons module, SC3.EXE 0x521D0-0x5255F: sub_0521d0,
   sub_052300, sub_052340, sub_0523e0, sub_0524b0, sub_052510, sub_052520, sub_052550. */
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
struct mobj *sub_051ce0(struct mobj *o);

void sub_0521d0(struct mobj *o)
{
    struct mship *s;
    struct mobj *t;
    unsigned char a;

    s = o->owner;
    a = o->facing;
    if (o->wait > 0) {
        o->wait--;
    } else {
        if (sub_049660(o, &a) > 0) {
            o->facing = a;
            o->flags |= 0x20;
        }
        o->wait = 0;
    }
    vec_set_polar(&o->vel, 0xA00000, a);
    t = melee_object_new(dat_0a9c18);
    a = o->facing + 0x80;
    melee_object_insert_before(t, melee_object_first());
    t->flags = 0x448;
    t->life = 1;
    t->wait2 = 1;
    entity_set_class(t, 1);
    entity_set_color(t, 0x12);
    t->old = o->old;
    t->old.x += fixmul(0x80000, fcos(a));
    t->old.y += fixmul(0x80000, fsin(a));
    t->on_death = sub_052300;
    t->owner = s;
    t->pos = t->old;
    t->life--;
    t->flags |= 0x800;
}

void sub_052300(struct mobj *o)
{
    unsigned char c;

    c = entity_get_color(o);
    if (c < 0x1C) {
        o->life = o->wait2;
        entity_set_color(o, c + 2);
        o->flags &= ~0x30;
        o->flags |= 0x20;
    }
}

void sub_052340(struct mobj *o)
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
        t->owner->keys &= ~7;
        o->pos = t->pos;
        if (o->life <= 1)
            melee_queue_ship_remove(t->flags, 0x88);
        return;
    }
    o->life = 0;
    o->flags |= 0x10;
}

struct mobj *sub_0523e0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    struct mship *s;
    struct mobj *g;

    s = o->owner;
    if (by->flags & 4) {
        g = melee_object_new(dat_0a9c28);
        if (g) {
            g->hp = 0;
            g->life = 200;
            g->flags = o->flags & 3 | 0x440;
            g->update = sub_052340;
            g->f43 = by;
            g->owner = o->owner;
            entity_set_class(g, 0);
            melee_object_insert_before(g, melee_object_first());
        }
        o->life = 0;
        o->flags |= 0x10;
        play_sfx(s->sfx[3], 1, 0);
        melee_queue_ship_push(by->flags, 0x88);
        return 0;
    }
    return projectile_impact(o, by, at);
}

void sub_0524b0(struct mobj *o)
{
    struct mship *s;
    struct mobj *p;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -4)) {
        play_sfx(s->sfx[2], 1, 0);
        if (p = sub_051ce0(o))
            melee_object_append(p);
        s->special_wait = s->special_reload;
    }
}

signed char sub_052510(char a)
{
    return a ? 0x1E : 0x14;
}

void sub_052520(struct mobj *o)
{
    o->owner->f1e = 5;
    o->owner->mass = 6;
    o->owner->max_crew = o->owner->crew = sub_052510(1);
}

int sub_052550(void)
{
    return 1000;
}
