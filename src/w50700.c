/* The end of the weapons module, SC3.EXE 0x50700-0x50A2F: sub_050700, sub_050770, sub_050800,
   sub_050860, sub_0508a0. */
#include "mship.h"

extern char dat_0a9b7c[], dat_0a9b84[], dat_0a9b94[];
extern short dat_0c1214, dat_0c1216;
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int coord_wrap_y(int y);
int vec_angle_from_xy(int y, int x);
void vec_add(struct mvec *v, int x, int y);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void entity_play_animation(struct mobj *o);
void entity_prev_frame(struct mobj *o);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
unsigned short melee_check_collision(struct mobj *a, struct mobj *b, int kind, struct hitpt *at);
void melee_get_player_ships(struct mobj **a, struct mobj **b);
int sub_06171c(void);
struct mobj *sub_0508a0(void);
char sub_050550(struct mobj *o);

char sub_050700(struct mobj *o)
{
    struct mobj *e;
    struct hitpt at;

    for (e = melee_object_first(); e; e = e ? e->next : 0) {
        if (e == o)
            continue;
        if ((e->flags & 0x50) && !(e->flags & 4))
            continue;
        if (melee_check_collision(o, e, 1, &at))
            return 1;
    }
    return 0;
}

struct mobj *sub_050770(void)
{
    struct mobj *p;

    p = melee_object_new(dat_0a9b7c);
    p->hp = 200;
    p->flags = 8;
    p->life = 2;
    entity_set_class(p, 4);
    entity_set_sprite_set(p, 2);
    p->hit = ship_on_hit;
    p->commit = (void (*)(struct mobj *))sub_050550;
    vec_zero(&p->vel);
    do {
        p->old.x = 0x36B00000;
        p->old.y = 0x36B00000;
        p->pos = p->old;
    } while (sub_050550(p) || sub_050700(p));
    p->mass = p->hp;
    melee_object_append(p);
    return p;
}

struct mobj *sub_050800(struct mobj *o)
{
    struct mobj *r;

    r = melee_object_new(dat_0a9b84);
    melee_object_append(r);
    r->flags = 0x448;
    r->life = 5;
    r->wait = 0;
    entity_set_class(r, 4);
    entity_set_sprite_set(r, 5);
    r->old = o->old;
    r->update = entity_play_animation;
    r->on_death = (void (*)(struct mobj *))sub_0508a0;
    return r;
}

void sub_050860(struct mobj *o)
{
    if (o->wait > 0) {
        o->wait--;
        return;
    }
    if (o->wait2 & 0x80)
        entity_prev_frame(o);
    else
        entity_next_frame(o);
    o->flags |= 0x20;
    o->wait = o->wait2 & 0x7F;
}

struct mobj *sub_0508a0(void)
{
    struct mobj *a, *p1, *p2;
    int by, bx, ay, ax;

    a = melee_object_new(dat_0a9b94);
    a->hp = 1;
    a->mass = 3;
    a->flags = 8;
    a->life = 1;
    entity_set_class(a, 4);
    bx = 0;
    by = 0;
    entity_set_sprite_set(a, ((melee_rand(1) & 1) ? 0 : 1) + 3);
    melee_get_player_ships(&p1, &p2);
    if (p1) {
        bx = p1->old.x;
        by = p1->old.y;
        ax = bx;
        ay = by;
    }
    if (p2) {
        bx = p2->old.x;
        by = p2->old.y;
    }
    if (!p1) {
        ax = bx;
        ay = by;
    }
    if (melee_rand(1) & 1) {
        a->old.y = coord_wrap_y((ax + bx) / 2 + 0x13880000);
        a->old.y = (melee_rand(1) % 10000) << 16;
    } else {
        a->old.x = (melee_rand(1) % 10000) << 16;
        a->old.y = coord_wrap_y((by + ay) / 2 + 0x13880000);
    }
    vec_set_polar(&a->vel, ((melee_rand(1) & 7) * 4 + 0x10) << 16, sub_06171c());
    a->wait = a->wait2 = sub_06171c() & 3;
    a->wait2 |= melee_rand(1) & 0x80;
    a->update = sub_050860;
    a->on_death = (void (*)(struct mobj *))sub_050800;
    a->hit = ship_on_hit;
    melee_object_append(a);
    return a;
}
