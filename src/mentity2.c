/* Battle objects, SC3.EXE 0x3EAB0-0x3EBDF: entity_next_frame, entity_prev_frame,
   melee_queue_ship_push, melee_queue_ship_remove, melee_queue_ship_clear. */
#include <string.h>
#include "mship.h"

#pragma pack(1)
struct sprite_set {                 /* 0x17 bytes, see mentity.c */
    char pad0[5];
    unsigned char count;            /* +0x05: frames */
};
#pragma pack()

extern int dat_0c21fc[2];           /* the length of each queue */
extern int dat_0e5ff0[2][16];       /* the queues */
extern char dat_0c2204;             /* a queue changed */

void entity_next_frame(struct mobj *o)
{
    if ((signed char)++o->frame >= ((struct sprite_set *)o->f4c)->count)
        o->frame = 0;
}

void entity_prev_frame(struct mobj *o)
{
    if ((signed char)--o->frame < 0)
        o->frame = ((struct sprite_set *)o->f4c)->count - 1;
}

void melee_queue_ship_push(int side, int n)
{
    int k;

    k = (side & 2) >> 1;
    if ((unsigned)dat_0c21fc[k] < 16) {
        dat_0e5ff0[k][dat_0c21fc[k]++] = n;
        dat_0c2204 = 1;
    }
}

void melee_queue_ship_remove(int side, int n)
{
    int k, i;

    k = (side & 2) >> 1;
    for (i = 0; i < dat_0c21fc[k]; i++) {
        if (dat_0e5ff0[k][i] == n) {
            dat_0c21fc[k]--;
            memmove(&dat_0e5ff0[k][i], &dat_0e5ff0[k][i + 1], (dat_0c21fc[k] - i) * 4);
            dat_0c2204 = 1;
            break;
        }
    }
}

void melee_queue_ship_clear(int side)
{
    dat_0c21fc[(side & 2) >> 1] = 0;
    dat_0c2204 = 1;
}
