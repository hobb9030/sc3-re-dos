/* The fourteenth ship of the weapons module, SC3.EXE 0x502E0-0x503FF: the computer pilot, a copy of
   sub_04d960 (found by permute.py). */
#include "mship.h"

int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
void entity_prev_frame(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
int vec_angle_from_xy(int y, int x);
void sub_0501e0(struct mobj *o);
void sub_050220(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_0502e0(struct mobj *o, struct ai *a, int x)
{
    struct aitgt *t;
    struct mship *s;
    unsigned char back, ang;
    int dx, dy;

    t = &a->threat;
    if (t->obj && t->mode == (char)2) {
        if ((t->obj->flags & 0x400) && !(t->obj->flags & 0x4000))
            t->mode = 1;
        else
            t->mode = 0;
    }
    sub_048c00(o, a, x);
    s = o->owner;
    if (a->threat.mode == 0)
        s->keys &= ~4;
    t = &a->ship;
    if (s->weapon_wait == 0 && t->obj && (t->dist <= 16 || s->crew == s->max_crew)) {
        back = o->vel.angle + 0x80;
        dx = t->obj->old.x - o->old.x;
        dy = t->obj->old.y - o->old.y;
        ang = vec_angle_from_xy(dy, dx);
        if ((unsigned char)(ang - o->facing + 0x40) <= (unsigned char)0x80
                && (!(SHIP_STATE(s) & 0x140) || (unsigned char)(ang - back + 0x20) <= (unsigned char)0x40))
            s->keys |= 8;
    }
    if (s->special_wait == 0) {
        s->keys &= ~0x10;
        s->f49 = 0xC80;
        if (s->crew < s->max_crew) {
            s->f49 = 0x1040;
            if (s->energy >= 0x28 && !(s->keys & 8))
                s->keys |= 0x10;
        }
    }
}
