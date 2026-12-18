/* Computer-controlled ships (see mshipai.c), SC3.EXE 0x48AD0-0x48BFF: ship_ai_weapon_would_hit -
   fires the weapon from a copy of the ship one step ahead and tells whether any shot would hit
   the target within range; the shots are freed. The body of the first loop is under
   `if (e) { ... }`, not `if (!e) continue;` (that changed the registers of the counters). */
#include "mship.h"

#pragma pack(1)
struct player_input {               /* 5 bytes */
    void *button_state;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer */
};
#pragma pack()

extern struct player_input player_input[2];
extern int dat_0c21f0, dat_0c21f4;

void sub_048320(struct mobj *o, struct aitgt *t);
void sub_048610(struct mobj *o, struct aitgt *t);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void vec_get(struct mvec *v, int *x, int *y);
void melee_object_free(struct mobj *o);
int key_last_code(void);

char ship_ai_weapon_would_hit(struct mobj *o, struct mobj *t, short range)
{
    struct mship *s;
    struct mobj copy;
    struct mobj *out[6];
    struct mobj *e;
    signed char n;
    char hit;
    int x;
    int y;
    int i;

    s = o->owner;
    copy = *o;
    vec_get(&copy.vel, &x, &y);
    copy.pos.x = copy.old.x + x;
    copy.pos.y = copy.old.y + y;
    copy.old = copy.pos;
    n = s->weapon(&copy, out);
    hit = 0;
    for (i = 0; i < n; i++) {
        e = out[i];
        if (e) {
            if (e->flags & 8)
                e->pos = e->old;
            dat_0c21f0 = 4;
            dat_0c21f4 = 0xF;
            if (sub_0480a0(e, t, e->life, range)) {
                hit = 1;
                break;
            }
        }
    }
    dat_0c21f4 = dat_0c21f0 = -1;
    for (i = 0; i < n; i++)
        melee_object_free(out[i]);
    return hit;
}
