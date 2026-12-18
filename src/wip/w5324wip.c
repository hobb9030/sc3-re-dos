/* The fifth ship of the second weapons module, drafts: sub_0532f0 (0x532F0).
   04.12 (build/v/ss3/tyswp.py, types and declaration order): x, y, vy, dx, sx, ay as unsigned long,
   vx long, one name per declaration: 29 -> 15 lines; a second pass (other types, order) 13 lines;
   eqmelee.py --fuzz equivalent (90%). vx/vy are not int here, so vec_get(int *, int *) warns
   (W113) - the types are a search result, not the original's. */
#include <stdlib.h>
#include "../mship.h"

struct mobj *melee_object_last(void);
void vec_get(struct mvec *v, int *x, int *y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int vec_angle_from_xy(int y, int x);
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_053530(struct mobj *o);
void sub_0532f0(struct mobj *o);

void sub_0532f0(struct mobj *o)
{
    long x;
    unsigned char fired;
    struct mship *s;
    struct mobj *prev;
    struct mobj *e;
    struct mobj *ship;
    struct missile m;
    short d;
    unsigned long ok;
    long vx;
    unsigned long y;
    unsigned vy;
    unsigned ay;
    long dx;
    unsigned dy;
    unsigned short i;
    long ax;
    struct mobj *p;
    long sx;
    long sy;

    s = o->owner;
    fired = 0;
    ship = s->ent;
    for (e = melee_object_last(); e; e = prev) {
        prev = e ? e->prev : 0;
        if (e->owner == s || (e->flags & 0x50))
            continue;
        ok = entity_get_class(e) != (char)3 || entity_get_color(e);
        if (!ok)
            continue;
        sx = ship->pos.x;
        sy = ship->pos.y;
        x = e->pos.x;
        y = e->pos.y;
        vec_get(&e->vel, &vx, &vy);
        for (i = 1; i <= 5; i++) {
            dx = coord_delta_wrap_x(x - sx);
            dy = coord_delta_wrap_y(y - sy);
            ax = abs(dx) >> 16;
            ay = abs(dy) >> 16;
            if ((unsigned)(ax * ax + ay * ay) <= i * i * 0x6400)
                break;
            x = coord_wrap_x(x + vx);
            y = coord_wrap_y(y + vy);
        }
        if (i > 5)
            continue;
        if (!fired) {
            if (!ship_add_energy(s, -2))
                return;
            play_sfx(s->sfx[2], 1, 0);
            s->special_wait = s->special_reload;
            fired = 1;
        }
        m.x = ship->pos.x;
        m.y = ship->pos.y;
        m.facing = vec_angle_from_xy(dy, dx);
        m.flags = ship->flags & 3 | 0x100;
        m.speed = 0x50;
        m.hp = 1;
        m.mass = 1;
        m.life = 8;
        m.update = 0;
        m.wait2 = 1;
        m.sprite = 0x1C;
        m.f47 = 0;
        for (d = 0; d < 0x28; d += 0x14) {
            m.dist = d;
            p = weapon_spawn_missile(&m);
            p->owner = s;
            melee_object_append(p);
        }
    }
}
