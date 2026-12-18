/* The first ship of the second weapons module, SC3.EXE 0x50C60-0x50FFF: sub_050c60, sub_050df0,
   sub_050e30. */
#include <stdlib.h>
#include "mship.h"

extern char dat_0a9bb4[], dat_0a9bc4[], dat_0a9bd0[], dat_0a9be4[];

int sub_049660(struct mobj *o, unsigned char *ang);
int vec_angle_from_xy(int y, int x);
void sub_048c00(struct mobj *o, struct ai *a, int x);
signed char sub_050b70(struct mobj *o, char flag);
void melee_queue_ship_remove(unsigned short side, int n);
void sub_051000(struct mobj *o);
void sub_050df0(struct mobj *o);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
unsigned isqrt32(unsigned n);
unsigned short ship_apply_thrust(struct mobj *o);
void entity_next_frame(struct mobj *o);
void entity_set_color(struct mobj *o, unsigned char c);
void melee_draw_world_line(int x1, int y1, int x2, int y2, int color);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void vec_get_scaled(struct mvec *v, int *x, int *y, short n);
void melee_queue_ship_push(unsigned short side, int n);
void sub_050e30(struct mobj *o);
void sub_051630(struct mobj *o);
void sub_051490(struct mobj *o, struct mobj *by, struct hitpt at);
struct mobj *melee_object_last(void);
void entity_set_sprite_set(struct mobj *o, unsigned char set);

void sub_050c60(struct mobj *o, struct ai *a, int x)
{
    struct mobj *e;
    struct mship *s, *q;
    struct aitgt *t;
    unsigned char ang, r;
    int dx, dy;

    e = o ? o->next : 0;
    e->wait++;
    sub_048c00(o, a, x);
    e->wait--;
    s = o->owner;
    t = &a->ship;
    if (!a->ship.obj) {
        s->keys &= ~0x10;
        return;
    }
    if (s->special_wait == 1)
        return;
    if (o->wait == 0 && a->ship.mode == (char)2 && a->ship.dist < 0x18 && (SHIP_STATE(s) & 0xC0) && !(s->keys & 4)) {
        dx = a->ship.obj->pos.x - o->pos.x;
        dy = a->ship.obj->pos.y - o->pos.y;
        if ((unsigned char)(o->vel.angle - vec_angle_from_xy(dy, dx) + 0x30) >= 0x60)
            s->keys &= ~3;
    }
    s->keys &= ~0x10;
    if (o->wait == 0 && !(s->keys & 0xB) && e->wait == 0) {
        ang = o->facing + e->wait2;
        r = sub_049660(e, &ang);
        if (r > 0) {
            s->keys |= 0x10;
            if (r == (unsigned char)0x80)
                r += (melee_rand(0) & 1) * 2 - 1;
            if (r < (unsigned char)0x80)
                s->keys |= 2;
            else
                s->keys |= 1;
        }
    }
    q = t->obj->owner;
    if (s->special_wait == 0 && !(s->keys & 8) && (signed char)(s->max_crew / 4) < s->crew && !(q->side & 0x10)) {
        if ((unsigned short)q->f47 < 0x19 || t->dist <= 12 || sub_050b70(o, 0) < 2)
            s->keys |= 0x18;
    }
}

void sub_050df0(struct mobj *o)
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

void sub_050e30(struct mobj *o)
{
    struct mship *s;
    struct mobj *e;
    unsigned char r;

    s = o->owner;
    if (s->crew == 0 && s->ent->life == 1 && (s->ent->flags & 0x440) == 0x440) {
        o->life = 0;
        o->flags |= 0x10;
    }
    if (o->wait2)
        o->wait2--;
    for (e = melee_object_first(); e; e = e ? e->next : 0) {
        if ((e->flags & 4) && (char)((e->flags & 3) != (o->flags & 3))) {
            if (o->wait2 == 12)
                o->wait2--;
            o->pos = e->pos;
            if (e->owner->crew == 0 || o->life == 0) {
                melee_queue_ship_remove(e->flags, 0x87);
                e = 0;
            } else if (o->wait2 == 0) {
                o->wait2 = 12;
                r = melee_rand(0);
                if (r < 0x10) {
                    o->flags |= 0x10;
                    o->life = 0;
                    play_sfx(0xEA7, 1, 0);
                    melee_queue_ship_remove(e->flags, 0x87);
                } else if (r < 0x90) {
                    if (!ship_add_crew(e->owner, -1))
                        e->life = 0;
                    o->wait2++;
                    play_sfx(0xEA6, 1, 0);
                }
            }
            break;
        }
    }
    if (!e && o->life) {
        o->flags &= ~0x4060;
        o->flags |= 0x4020;
        entity_set_class(o, 4);
        o->wait2 = 0;
        o->wait = 0;
        o->facing = melee_rand(0);
        o->update = sub_051000;
    }
}
