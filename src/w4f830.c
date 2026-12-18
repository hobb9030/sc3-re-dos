/* SC3.EXE 0x4F830-0x4F99F: sub_04f830. */
#include <stdlib.h>
#include "mship.h"

struct offs {
    int x, y;
};

extern struct offs dat_0c3264[4];
extern char dat_0a9b3c[];
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04faf0(struct mobj *o);
void sub_04fcb0(struct mobj *o);

void sub_04f830(struct mobj *o, struct mobj *e)
{
    struct mship *s;
    struct missile m;
    struct mobj *p;
    int dy, dx;
    unsigned short i;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 10;
    m.speed = 0x3C;
    m.hp = 1;
    m.mass = 1;
    m.life = 6;
    m.sprite = 0x34;
    m.f47 = 0;
    m.update = 0;
    m.wait2 = 1;
    if (!e && (!o->owner || !o->owner->ent)) {
        m.facing = melee_rand(0);
    } else {
        if (e) {
            dx = e->pos.x - o->pos.x;
            dy = e->pos.y - o->pos.y;
        } else {
            dx = o->pos.x - o->owner->ent->pos.x;
            dy = o->pos.y - o->owner->ent->pos.y;
        }
        dx = coord_delta_wrap_x(dx);
        dy = coord_delta_wrap_x(dy);
        m.facing = vec_angle_from_xy(dy, dx) - 0x20;
    }
    vec_get(&o->vel, &dx, &dy);
    o->life = 0;
    o->flags |= 0x10;
    for (i = 0; i < 8; i++) {
        m.facing += 8;
        p = weapon_spawn_missile(&m);
        if (p) {
            p->owner = s;
            vec_add(&p->vel, dx, dy);
            melee_object_append(p);
        }
    }
    play_sfx(s->sfx[3], 1, 0);
}
