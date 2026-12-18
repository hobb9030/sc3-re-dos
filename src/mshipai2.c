/* Computer-controlled ships (see mshipai.c; struct ai is walked as an array of struct aitgt
   here), SC3.EXE 0x48AA0-0x48ACF: sub_048aa0. */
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

void sub_048aa0(struct mobj *o, struct aitgt *t)
{
    if (!t->dist)
        t->dist = 1;
    switch (t->mode) {
    case 0:
        sub_048320(o, t);
        break;
    case 1:
    case 2:
        sub_048610(o, t);
        break;
    }
}
