/* The fourth ship of the weapons module, drafts: sub_04be30 (0x4BE30), sub_04c420 (0x4C420).
   sub_04be30 (a mine fires a missile at e, aiming over up to 10 predicted steps):
   rewrite round (24.11) 57 -> 14: the locals of the aiming loop declared in the `if (e)` block
   (inner-block locals get the higher slots, so o and s drop to 24h/20h as the original), the
   distance test as `ax * ax + ay * ay <= i * i * 0x6400` (no `ax *= ax`), `int dx, dy` in this
   order. Left: ox at 40h / vx at 38h where the original has vx 40h, ox 38h (no order of the six
   inner declarations, nor ox/oy/ex/ey moved to the outer block, fixes it); the stores of the
   missile fields: the original loads 10 into ebx and 2 into eax (here esi and ebx).
   Tried (rewrite round, 24.11): 8 hand orders of the m.* assignments (sibling w4b9 order too),
   search.py --lines over them (1500 random, no gain), all 720 inner declaration orders, 628
   outer/inner splits, `ax += ay`, a cast on i * i * 0x6400, permute.py 8 rounds (no gain). */
#include <stdlib.h>
#include "../mship.h"

char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void vec_add(struct mvec *v, int x, int y);
void vec_get(struct mvec *v, int *x, int *y);
void sub_04c420(struct mobj *o);
void sub_04c5f0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_04be30(struct mobj *o, struct mobj *e);
extern char dat_0a99f4[];
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_draw_world_line(int x1, int y1, int x2, int y2, int color);
int vec_angle_from_xy(int y, int x);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);

void sub_04be30(struct mobj *o, struct mobj *e)
{
    struct mship *s;
    struct missile m;
    int dx, dy;
    unsigned ax, ay;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0;
    m.sprite = 0x20;
    m.f47 = 0;
    m.speed = 0x50;
    m.wait2 = 1;
    m.hp = 1;
    m.mass = 2;
    m.update = 0;
    m.life = 10;
    if (!e && (!s || !s->ent)) {
        m.facing = melee_rand(0);
    } else {
        if (e) {
            int oy, ox, ex, vy, ey, vx;
            unsigned short i;

            ox = o->pos.x;
            oy = o->pos.y;
            ex = e->pos.x;
            ey = e->pos.y;
            vec_get(&e->vel, &vx, &vy);
            for (i = 1; i <= 10; i++) {
                ex = coord_wrap_x(ex + vx);
                ey = coord_wrap_y(ey + vy);
                melee_draw_world_line(ox, oy, ex, ey, 14);
                dx = coord_delta_wrap_x(ex - ox);
                dy = coord_delta_wrap_y(ey - oy);
                ax = abs(dx) >> 16;
                ay = abs(dy) >> 16;
                if (ax * ax + ay * ay <= i * i * 0x6400)
                    break;
            }
        } else {
            dx = coord_delta_wrap_x(o->pos.x - s->ent->pos.x);
            dy = coord_delta_wrap_y(o->pos.y - s->ent->pos.y);
        }
        m.facing = vec_angle_from_xy(dy, dx);
    }
    o->life = 0;
    o->flags |= 0x10;
    e = weapon_spawn_missile(&m);
    if (e) {
        e->owner = s;
        melee_object_append(e);
    }
    play_sfx(s->sfx[3], 1, 0);
}

void sub_04c420(struct mobj *o)
{
    struct mship *s;
    struct mobj *e, *found;
    int x, y, ok;
    unsigned ax, ay;

    s = o->owner;
    if (s->crew && ++s->special_reload > 6) {
        found = 0;
        for (e = o->prev; e; e = e ? e->prev : 0) {
            if (!(e->flags & 4) && (o->flags & 3) == (e->flags & 3))
                found = e;
        }
        if (found) {
            found->life = 0;
            found->flags |= 0x10;
        }
        return;
    }
    o->life++;
    if (o->wait == 0) {
        entity_next_frame(o);
        o->wait = 1;
    } else {
        o->wait--;
    }
    vec_get(&o->vel, &x, &y);
    if (x || y) {
        x -= x >> 3;
        y -= y >> 3;
        if (abs(x) < 0x10000 && abs(y) < 0x10000)
            y = x = 0;
        vec_set_xy(&o->vel, x, y);
    }
    e = melee_get_other_ship(s->ent);
    if (!e)
        return;
    ok = entity_get_class(e) != (char)3 || entity_get_color(e);
    if (ok) {
        x = coord_delta_wrap_x(e->pos.x - o->pos.x);
        y = coord_delta_wrap_y(e->pos.y - o->pos.y);
        ax = abs(x) >> 16;
        ay = abs(y) >> 16;
        if (ax <= 1000 && ay <= 1000 && ax * ax + ay * ay <= 1000000)
            sub_04be30(o, e);
    }
}
