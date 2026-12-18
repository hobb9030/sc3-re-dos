/* The sixth ship of the weapons module, SC3.EXE 0x4CC80-0x4CC8F: sub_04cc80. */
#include <stdlib.h>
#include "mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_04cc90(struct mobj *o);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
unsigned isqrt32(unsigned n);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void sub_04d1c0(struct mobj *o, struct mobj *by, struct hitpt at);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void entity_play_animation(struct mobj *o);
extern char dat_0a9a30[];
int coord_wrap_x(int x);
int coord_wrap_y(int y);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);

void sub_04cc80(struct mobj *o)
{
    o->owner->special_reload = 0;
}
