/* The tenth ship of the second weapons module, SC3.EXE 0x54CD0-0x54D7F: sub_054cd0 (a mine hits a
   ship: slows its turning and thrust). f1d stored in each branch without a temporary,
   `s->f1e--;` as a statement of its own, d unsigned. */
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

void sub_054cd0(struct mobj *o, struct mobj *by, struct hitpt at)
{
    struct mship *s;
    unsigned d;

    if (by->flags & 4) {
        melee_queue_ship_push(by->flags, 0x89);
        play_sfx(0xECB, 1, 0);
        s = by->owner;
        if (++s->turn_reload == 0)
            s->turn_reload--;
        if (++s->thrust_reload == 0)
            s->thrust_reload--;
        if (s->f1e <= 4) {
            s->f1d = s->f1e * 2;
        } else {
            d = s->f1d / s->f1e;
            s->f1e--;
            s->f1d = s->f1e * d;
        }
        s->f47 = 0;
    }
    o->hp = 0;
    o->life = 0;
    o->flags |= 0x90;
}
