/* The Kohr-Ah ship (weapons module), drafts: sub_04f410 (0x4F410).
   sub_04f410: the original stores f47 (0) before wait2 and life; tried every position of
   `m.f47 = 0` and 1500 random orders of the field stores (search.py --lines), permute.py 10 rounds
   - no gain (9 lines). */
#include <stdlib.h>
#include "../mship.h"

extern char dat_0a9b0c[];
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
char ship_ai_weapon_would_hit(struct mobj *o, struct mobj *t, short r);
void sub_04f3a0(struct mobj *o);
void sub_04f3d0(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_04f410(struct mobj *o)
{
    struct mship *s;
    struct missile m;
    struct mobj *p;
    int vx, vy;
    short i;

    s = o->owner;
    m.x = o->pos.x;
    m.y = o->pos.y;
    m.flags = o->flags & 3 | 0x100;
    m.dist = 0x14;
    m.speed = 0x10;
    m.hp = 0x64;
    m.mass = 3;
    m.wait2 = 2;
    m.life = 0x17;
    m.sprite = 0x31;
    m.f47 = 0;
    m.update = sub_04f3a0;
    vec_get(&o->vel, &vx, &vy);
    m.facing = 0;
    for (i = 0; i < 16; i++) {
        p = weapon_spawn_missile(&m);
        p->f43 = 0;
        p->wait = 1;
        p->hit = sub_04f3d0;
        p->owner = s;
        vec_add(&p->vel, vx, vy);
        melee_object_append(p);
        m.facing += 0x10;
    }
}
