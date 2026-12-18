/* The seventh ship of the second weapons module, drafts: sub_053b90 (0x53B90). */
#include <stdlib.h>
#include "../mship.h"

struct srect {
    short x0, y0, x1, y1;
};

extern char dat_0a9cd8[], dat_0a9ce8[];
int coord_delta_wrap_x(int d);
unsigned isqrt32(unsigned n);
short *entity_get_sprite_rect(struct mobj *o, struct srect *r);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void sub_049f30(struct mobj *o);
void sub_049fd0(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_053a20(struct mobj *e, struct mobj *o, signed char n);

void sub_053b90(struct mobj *o)
{
    struct mobj *e, *next;
    int dx, dy, n;

    if (o->flags & 4) {
        e = melee_object_new(dat_0a9ce8);
        e->pos = o->pos;
        e->life = 0;
        e->on_death = sub_053b90;
        e->flags = o->flags & 3 | 0x448;
        e->f43 = 0;
        e->owner = o->owner;
        melee_object_append(e);
        return;
    }
    for (e = melee_object_first(); e; e = next) {
        next = e ? e->next : 0;
        if ((e->flags & 4) && ((e->flags & 3) != (o->flags & 3)) && e->owner->crew > 1) {
            dx = abs(coord_delta_wrap_x(e->pos.x - o->pos.x)) / 4;
            dy = abs(coord_delta_wrap_x(e->pos.y - o->pos.y)) / 4;
            if ((unsigned)((dx >> 16) * (dx >> 16) + (dy >> 16) * (dy >> 16)) <= 90000) {
                n = (300 - isqrt32((dx >> 16) * (dx >> 16) + (dy >> 16) * (dy >> 16))) * 8 / 300 + 1;
                if (n >= e->owner->crew)
                    n = e->owner->crew - 1;
                sub_053a20(e, o, n);
            }
        }
    }
}
