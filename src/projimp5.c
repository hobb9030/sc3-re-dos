/* SC3.EXE 0x4A100-0x4A21F: sub_04a100. */
#include "mship.h"



extern char dat_0a98e0[], dat_0a98e8[], dat_0a98d0[];
extern signed char dat_0c2dd7;                 /* the special reload of this ship */

int sub_049660(struct mobj *o, unsigned char *ang);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void entity_play_animation(struct mobj *o);
int coord_delta_wrap_x(int d);
void sub_048c00(struct mobj *o, struct ai *a, int n);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void entity_next_frame(struct mobj *o);
void entity_prev_frame(struct mobj *o);
void vec_zero(struct mvec *v);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);
int coord_delta_wrap_y(int d);

/* the byte of the frame's keys of a ship (+0x16) as bit-fields: the low 5 bits are the keys */
struct kbits { unsigned char k : 5, r : 3; };

void sub_04a100(struct mobj *o, struct ai *a, int n)
{
    struct mship *s;
    struct mship *q;
    unsigned short k;
    struct aitgt *t;
    int ok;

    s = o->owner;
    s->keys |= 4;
    a->ship.mode = 2;
    sub_048c00(o, a, n);
    if (s->special_wait == 0) {
        t = &a->threat;
        s->keys &= ~0x10;
        if (t->obj && t->dist <= 6) {
            q = t->obj->owner;
            k = q->side & 4;
            if ((int)k && entity_get_sprite_set_idx(t->obj) == q->sprites[1]
                    || (q->side & 8) && entity_get_sprite_set_idx(t->obj) == q->sprites[2])
                ok = 1;
            else
                ok = 0;
            k = t->obj->flags & 4;
            if ((int)k || ok && (t->dist == 1 || (t->obj->flags & 0x4000)) || sub_0480a0(t->obj, o, 3, 0)) {
                if (!(melee_rand(0) & 3))
                    ((struct kbits *)&s->keys)->k = 0x10;
            }
        }
    }
    if (s->energy <= 6)
        s->keys &= ~8;
}
