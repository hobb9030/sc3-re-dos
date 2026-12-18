/* The end of the weapons module, drafts: sub_050550 (0x50550).
   sub_050550: big/eb swap stack slots (4 lines); declaration orders (search.py --decls --split),
   types of big/eb, eb as a repeated expression, permute.py 10 rounds - no gain.
   Near round (24.11): `a` as int/short/declared first, dx/dy first, eb/big swapped, one
   declaration per line, the angle in dx, eb and a as one variable - no gain (6). */
#include "../mship.h"

extern char dat_0a9b7c[], dat_0a9b84[], dat_0a9b94[];
extern short dat_0c1214, dat_0c1216;
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int coord_wrap_y(int y);
int vec_angle_from_xy(int y, int x);
void vec_add(struct mvec *v, int x, int y);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void entity_play_animation(struct mobj *o);
void entity_prev_frame(struct mobj *o);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
unsigned short melee_check_collision(struct mobj *a, struct mobj *b, int kind, struct hitpt *at);
void melee_get_player_ships(struct mobj **a, struct mobj **b);
int sub_06171c(void);
struct mobj *sub_0508a0(void);

char sub_050550(struct mobj *o)
{
    struct mobj *e;
    unsigned char big, eb, a;
    int dx, dy;

    big = !(o->flags & 0x50) && o->mass + 1 > 100 ? (unsigned char)1 : (unsigned char)0;
    for (e = melee_object_first(); e; e = e ? e->next : 0) {
        if (e == o || (e->flags & 0x50))
            continue;
        eb = e->mass + 1 > 100;
        if (eb == big)
            continue;
        if (!(o->flags & 0x800)) {
            dx = o->old.x - e->old.x;
            dy = o->old.y - e->old.y;
        } else {
            dx = o->pos.x - e->pos.x;
            dy = o->pos.y - e->pos.y;
        }
        dx = coord_delta_wrap_x(dx) / 4;
        dy = coord_delta_wrap_y(dy) / 4;
        if ((dx >> 16) * (dx >> 16) + (dy >> 16) * (dy >> 16) > dat_0c1216 * dat_0c1216)
            continue;
        if (eb)
            return 1;
        a = vec_angle_from_xy(dy, dx);
        vec_add(&e->vel, fixmul(dat_0c1214 << 16, fcos(a)), fixmul(dat_0c1214 << 16, fsin(a)));
        if (e->flags & 4) {
            e->owner->flags &= 0x7F;
            e->owner->flags2 |= 1;
        }
    }
    return 0;
}
