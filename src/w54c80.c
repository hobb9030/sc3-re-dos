/* The tenth ship of the second weapons module, SC3.EXE 0x54C80-0x54CCF: sub_054c80. */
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

void sub_054c80(struct mobj *o)
{
    unsigned char a, b;
    short r;

    a = o->vel.angle;
    b = o->vel.angle;
    r = sub_049660(o, &a);
    if (r > 0) {
        a = b + r;
        vec_set_polar(&o->vel, 0x190000, a);
    }
    entity_next_frame(o);
    o->flags |= 0x20;
}
