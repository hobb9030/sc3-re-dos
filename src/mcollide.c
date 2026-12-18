/* Battle collisions, SC3.EXE 0x3D890-0x3DAEF: melee_collision_response - the bounce of two
   objects. The difference of their velocities, rounded to whole units, is the speed of the bounce
   (at least 2); each object that is not too heavy (mass + 1 <= 100) is sent away from the other
   along the line between their centres at speed * m_other / (m_a + m_b) - the new velocity
   replaces the old one. A ship that bounces loses its thrust (state bits 0xC0) and, unless flag
   0x200 is set, waits a turn and three thrust frames. melee_check_collision, the first function
   of the module, is the draft wip/mcollwip.c. */
#include <stdlib.h>
#include "mship.h"

void vec_get(struct mvec *v, int *x, int *y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
unsigned isqrt32(unsigned n);

void melee_collision_response(struct mobj *a, struct mobj *b)
{
    short v;
    int avx, avy, bvx, bvy;
    int dx, dy;
    short mb, ma;
    unsigned short speed;
    unsigned char ang, back;

    ang = vec_angle_from_xy(coord_delta_wrap_y(a->pos.y - b->pos.y),
                            coord_delta_wrap_x(a->pos.x - b->pos.x));
    back = ang + 0x80;
    vec_get(&a->vel, &avx, &avy);
    vec_get(&b->vel, &bvx, &bvy);
    dx = abs(avx - bvx);
    dy = abs(avy - bvy);
    speed = isqrt32(((dx + 0x8000) >> 16) * ((dx + 0x8000) >> 16) + ((dy + 0x8000) >> 16) * ((dy + 0x8000) >> 16));
    if ((short)speed < 2)
        speed = 2;
    ma = a->mass;
    mb = b->mass;
    if (a->mass + 1 <= 100) {
        if (a->flags & 4) {
            a->owner->flags &= 0x3F;
            if (!(a->flags & 0x200)) {
                if (a->wait < 1)
                    a->wait++;
                if (a->wait2 < 3)
                    a->wait2 += 3;
            }
        }
        v = (short)speed * mb / (ma + mb);
        vec_set_xy(&a->vel, fixmul(v << 16, fcos(ang)), fixmul(v << 16, fsin(ang)));
    }
    if (b->mass + 1 <= 100) {
        if (b->flags & 4) {
            b->owner->flags &= 0x3F;
            if (!(b->flags & 0x200)) {
                if (b->wait < 1)
                    b->wait++;
                if (b->wait2 < 3)
                    b->wait2 += 3;
            }
        }
        v = (short)speed * ma / (mb + ma);
        vec_set_xy(&b->vel, fixmul(v << 16, fcos(back)), fixmul(v << 16, fsin(back)));
    }
}
