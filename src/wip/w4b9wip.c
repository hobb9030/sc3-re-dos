/* A ship of the weapons module, drafts: sub_04b9c0 (0x4B9C0, point defence: fires two missiles
   at every enemy object predicted to come close within 8 steps).
   Rewrite round (24.11): 30 -> 10, stack slots only, by declaration order (search.py, then all
   720 placements of sy/dy/vx/vy/dx/x). Left: the address-taken vx, vy sit at 28h/24h, the
   original has them at 34h/30h above dy (28h) and sy (24h) - no declaration order lifts them.
   Tried (rewrite round, 24.11): vx, vy (and x, y, sx, sy) declared in the loop body block (worse,
   18 at best after search.py), permute.py 8 rounds (no change). */
#include <stdlib.h>
#include "../mship.h"

struct mobj *melee_object_last(void);
void vec_get(struct mvec *v, int *x, int *y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
int vec_angle_from_xy(int y, int x);
void sub_04bc00(struct mobj *o);
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void sub_048c00(struct mobj *o, struct ai *a, int x);

void sub_04b9c0(struct mobj *o)
{
    struct missile m;
    struct mobj *ship;
    int dy;
    unsigned short i;
    int ay;
    struct mobj *prev;
    short d;
    struct mship *s;
    int ax, dx;
    unsigned char fired;
    int y;
    struct mobj *e;
    int vx, vy;
    struct mobj *p;
    int x, sx, ok, sy;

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
        for (i = 1; i <= 8; i++) {
            dx = coord_delta_wrap_x(x - sx);
            dy = coord_delta_wrap_y(y - sy);
            ax = abs(dx) >> 16;
            ay = abs(dy) >> 16;
            if ((unsigned)(ax * ax + ay * ay) <= i * i * 0x6400)
                break;
            x = coord_wrap_x(x + vx);
            y = coord_wrap_y(y + vy);
        }
        if (i > 8)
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
