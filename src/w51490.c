/* The first ship of the second weapons module, SC3.EXE 0x51490-0x5165F: sub_051490, sub_051630.
   */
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

void sub_051490(struct mobj *o, struct mobj *by, struct hitpt at)
{
    if (o->life == 0 || (o->flags & 0xC0) || (by->flags & 0x400))
        return;
    if ((o->flags & 3) != (by->flags & 3)) {
        o->wait = 5;
        o->wait2 &= ~3;
        o->flags |= 0x80;
    }
    if (by->mass > 100) {
        o->hp = 0;
        o->life = 0;
        o->flags |= 0x440;
        return;
    }
    if (!(by->flags & 4))
        return;
    if (!(by->flags & 0x400) && by->life != 1)
        return;
    by->flags &= ~0x80;
    if (!(o->flags & 0x80)) {
        ship_add_crew(by->owner, 1);
        o->hp = 0;
        o->life = 0;
        o->flags |= 0x450;
    } else if ((o->flags & 0x100) && by->owner->crew) {
        if (!ship_add_crew(by->owner, -1)) {
            by->life = 0;
        } else {
            o->wait = sub_050b70(o, 1);
            o->wait2 = 12;
            o->flags |= 0x40;
            o->flags &= ~0x4000;
            entity_set_class(o, 0);
            o->update = sub_050e30;
        }
        play_sfx(0xEA3, 1, 0);
        melee_queue_ship_push(by->flags, 0x87);
    }
    o->flags &= ~0x80;
}

void sub_051630(struct mobj *o)
{
    if (o->wait > 0) {
        o->wait--;
        return;
    }
    entity_next_frame(o);
    o->wait = o->wait2;
    o->flags |= 0x20;
}
