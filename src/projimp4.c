/* Weapons and projectiles, SC3.EXE 0x49AF0-0x49CBF: projectile_impact. The frame count of the
   sprite set is read twice (`if (set[5] < 2) ... else life = set[5]`), not kept in a local. */
#include <stdlib.h>
#include "mship.h"


extern char dat_0a98e0[], dat_0a98e8[], dat_0a98d0[];

int sub_049660(struct mobj *o, unsigned char *ang);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void entity_play_animation(struct mobj *o);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);

int sub_04a3d0(char full);
void melee_draw_world_line(int x1, int y1, int x2, int y2, int color);
int coord_wrap_y(int y);
int coord_wrap_x(int x);
void vec_get(struct mvec *v, int *x, int *y);

struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at)
{
    signed char dmg, d;
    struct mobj *e, *w;
    unsigned char a;

    if (!(o->flags & 0x80)) {
        dmg = o->mass;
        if (dmg && ((by->flags & 0x400) || by->life == 1)) {
            entity_take_damage(by, dmg);
            if (by->hp)
                o->flags |= 0x80;
        }
        if (!(by->flags & 0x400) || !(by->flags & 0x80) && o->hp <= by->mass) {
            play_sfx(dmg / 2 + 0xE76 < 0xE79 ? dmg / 2 + 0xE76 : 0xE79, 1, 0);
            if (entity_get_class(o) != (char)2)
                o->flags |= 0x10;
            o->hp = 0;
            o->life = 0;
            o->flags |= 0xC0;
            w = e = melee_object_new(dat_0a98d0);
            melee_object_append(e);
            e->flags = o->flags & 3 | 0x448;
            entity_set_class(e, 4);
            e->old.x = at.x;
            e->old.y = at.y;
            a = o->vel.angle;
            d = o->wait2;
            if (d > 0) {
                e->old.x += fixmul(d << 16, fcos(a));
                e->old.y += fixmul(d << 16, fsin(a));
            }
            w->facing = a;
            entity_set_sprite_set(w, o->f47);
            if (((unsigned char *)w->f4c)[5] < 2) {
                w->life = 1;
            } else {
                w->life = ((unsigned char *)w->f4c)[5];
                w->update = entity_play_animation;
                w->wait2 = 0;
                w->wait = 0;
            }
            return w;
        }
    }
    return 0;
}
