/* Weapons and projectiles, SC3.EXE 0x49CC0-0x4A0FF: weapon_spawn_laser, weapon_spawn_missile,
   sub_049f30, sub_049fd0, sub_04a040. */
#include "mship.h"



extern char dat_0a98e0[], dat_0a98e8[], dat_0a98d0[];
extern signed char dat_0c2dd7;                 /* the special reload of this ship */

int sub_049660(struct mobj *o, unsigned char *ang);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void entity_play_animation(struct mobj *o);
int coord_delta_wrap_x(int d);
void sub_048c00(struct mobj *o, struct ai *a, int n);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void entity_next_frame(struct mobj *o);
void entity_prev_frame(struct mobj *o);
void vec_zero(struct mvec *v);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);
int coord_delta_wrap_y(int d);

struct mobj *weapon_spawn_laser(struct laser *l)
{
    struct mobj *o;

    o = melee_object_new(dat_0a98e0);
    o->hp = 1;
    o->mass = 1;
    o->flags = l->flags | 0x408;
    o->life = 1;
    o->hit = projectile_impact;
    o->wait2 = 1;
    o->f47 = 7;
    o->old.x = l->x + fixmul(l->life << 18, fcos(l->facing));
    o->old.y = l->y + fixmul(l->life << 18, fsin(l->facing));
    entity_set_class(o, 2);
    entity_set_color(o, l->color);
    vec_set_xy(&o->vel, l->dx + (l->x - o->old.x), l->dy + (l->y - o->old.y));
    return o;
}

struct mobj *weapon_spawn_missile(struct missile *m)
{
    struct mobj *o;
    unsigned char a;
    unsigned short u;
    int vx, vy;

    a = m->facing;
    o = melee_object_new(dat_0a98e8);
    o->hp = m->hp;
    o->mass = m->mass;
    o->flags = m->flags | 0x408;
    o->life = m->life;
    o->facing = a;
    entity_set_class(o, 4);
    entity_set_sprite_set(o, m->sprite);
    o->update = m->update;
    o->hit = projectile_impact;
    o->wait2 = m->wait2;
    if (!m->f47)
        o->f47 = 7;
    else
        o->f47 = m->f47;
    u = a;
    o->old.x = m->x + fixmul(fixmul(m->dist << 16, 0x2BDC1), fcos(u));
    o->old.y = m->y + fixmul(fixmul(m->dist << 16, 0x2BDC1), fsin(u));
    vx = fixmul(m->speed << 17, fcos(u));
    vy = fixmul(m->speed << 17, fsin(u));
    vec_set_xy(&o->vel, vx, vy);
    o->old.x -= vx;
    o->old.y -= vy;
    return o;
}

void sub_049f30(struct mobj *o)
{
    struct mobj *t;
    unsigned char a;
    int d;

    entity_set_color(o, entity_get_color(o) ^ 8);
    o->flags |= 0x20;
    t = o->f43;
    if (!t) {
        if (o->owner && o->owner->crew) {
            o->f43 = o->owner->ent;
        } else {
            a = 0;
            sub_049660(o, &a);
        }
    }
    if (t) {
        d = coord_delta_wrap_x(t->old.x - o->old.x);
        if (d > 0)
            o->pos.x += 0x40000;
        else if (d < 0)
            o->pos.x -= 0x40000;
        d = coord_delta_wrap_y(t->old.y - o->old.y);
        if (d > 0)
            o->pos.y += 0x40000;
        else if (d < 0)
            o->pos.y -= 0x40000;
    }
}

void sub_049fd0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    struct mship *s;

    s = by->owner;
    if ((by->flags & 4) && by->life >= 1 && o->hp > 0 && !(s->side & 0x40)) {
        play_sfx(0xEC2, 1, 0);
        ship_add_crew(s, 1);
    }
    o->hp = 0;
    o->life = 0;
    o->flags |= 0xD0;
}

char sub_04a040(struct mobj *o, struct mobj **out)
{
    struct laser l;
    int r;
    unsigned char a;

    a = o->facing;
    l.facing = a;
    r = sub_049660(o, &l.facing);
    if (r > 0)
        l.facing = a + r;
    o->f43 = 0;
    l.x = o->pos.x;
    l.y = o->pos.y;
    l.dx = fixmul(0x2940000, fcos(l.facing));
    l.dy = fixmul(0x2940000, fsin(l.facing));
    l.flags = o->flags & 3 | 0x100;
    l.color = 0x0E;
    l.life = 0x0F;
    *out = weapon_spawn_laser(&l);
    return 1;
}
