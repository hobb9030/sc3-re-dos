/* The tenth ship of the second weapons module, SC3.EXE 0x54D80-0x5512F: sub_054d80, sub_054e20,
   sub_054ed0, sub_054f80, sub_054fe0, sub_055100, sub_055110, sub_055120. */
#include "mship.h"

int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void melee_queue_ship_push(unsigned short side, int n);
void sub_048c00(struct mobj *o, struct ai *a, int x);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);
void sub_054c80(struct mobj *o);
void sub_054cd0(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_054d80(struct mobj *o)
{
    struct missile m;
    struct mobj *p;

    m.facing = o->facing + 0x80;
    m.flags = o->flags & 3 | 0x8100;
    m.dist = 0x15;
    m.speed = 0x32;
    m.hp = 1;
    m.mass = 0;
    m.life = 0x50;
    m.update = sub_054c80;
    m.wait2 = 0;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.sprite = 0x56;
    m.f47 = 0;
    p = weapon_spawn_missile(&m);
    p->hit = sub_054cd0;
    p->owner = o->owner;
    melee_object_append(p);
}

int sub_054e20(struct mobj *o, struct mobj **out)
{
    struct laser l;

    l.facing = o->facing;
    l.x = o->pos.x;
    l.y = o->pos.y;
    l.dx = fixmul(0x4200000, fcos(l.facing));
    l.dy = fixmul(0x4200000, fsin(l.facing));
    l.flags = o->flags & 3 | 0x100;
    l.color = 0xA;
    l.life = 0x27;
    *out = weapon_spawn_laser(&l);
    return 1;
}

void sub_054ed0(struct mobj *o, struct ai *a, int x)
{
    struct mship *s;
    struct aitgt *t;

    t = &a->threat;
    if (t->obj && t->mode == (char)2) {
        if ((t->obj->flags & 0x400) && !(t->obj->flags & 0x4000))
            t->mode = 1;
        else
            t->mode = 0;
    }
    a->ship.mode = 0;
    sub_048c00(o, a, x);
    s = o->owner;
    if (s->special_wait == 0 && a->ship.obj && a->ship.dist <= 12 && (s->keys & 3)
            && (signed char)(s->max_energy / 2) <= s->energy)
        s->keys |= 0x10;
    else
        s->keys &= ~0x10;
}

void sub_054f80(struct mobj *o)
{
    struct mship *s;

    s = o->owner;
    if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -2)) {
        play_sfx(0xECA, 1, 0);
        sub_054d80(o);
        s->special_wait = s->special_reload;
    }
}

void sub_054fe0(struct mobj *o)
{
    struct mobj *t;
    unsigned char a;
    int i;

    if (!(o->flags & 8))
        return;
    a = o->facing;
    if (sub_049660(o, &a) >= 0) {
        t = o->f43;
        i = 0;
        do {
            o->old.x = coord_wrap_x(t->old.x - 0x3200000 + (melee_rand(0) % 1600 << 16));
            o->old.y = coord_wrap_y(t->old.y - 0x3200000 + (melee_rand(0) % 1600 << 16));
            o->pos = o->old;
            o->facing = ((unsigned short)vec_angle_from_xy(coord_delta_wrap_y(t->old.y - o->old.y),
                                                           coord_delta_wrap_x(t->old.x - o->old.x)) + 8) / 16 * 16;
        } while (++i < 0x100 && (sub_050550(o) || sub_050700(o)));
        o->f43 = 0;
        o->pos = o->old;
    }
    o->owner->pre = 0;
}

void sub_055100(struct mobj *o)
{
    o->owner->turn_reload = 1;
}

char sub_055110(void)
{
    return 0x14;
}

int sub_055120(void)
{
    return 1000;
}
