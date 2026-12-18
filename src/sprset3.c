/* Battle sprites, SC3.EXE 0x3E620-0x3E7DF: freeing the sprite sets no object uses, freeing all,
   preloading a list of sets. */
#include "sprset.h"

void sprite_sets_gc(void)
{
    unsigned char i;
    struct mobj *o;
    unsigned char *p;

    i = 0;
    do
        dat_0c1994[i].used = 0;
    while (++i < (unsigned char)0x5D);
    dat_0c1994[1].used = 1;
    dat_0c1994[2].used = 1;
    dat_0c1994[3].used = 1;
    dat_0c1994[4].used = 1;
    dat_0c1994[5].used = 1;
    dat_0c1994[6].used = 1;
    dat_0c1994[7].used = 1;
    dat_0c1994[9].used = 1;
    dat_0c1994[10].used = 1;
    dat_0c1994[11].used = 1;
    dat_0c1994[12].used = 1;
    dat_0c1994[13].used = 1;
    for (o = melee_object_first(); o != 0; o = o ? o->next : 0) {
        if (o->set)
            o->set->used = 1;
        if (o->ship) {
            p = o->ship + 0x4B;
            if (p[0])
                dat_0c1994[p[0]].used = 1;
            if (p[1])
                dat_0c1994[p[1]].used = 1;
            if (p[2])
                dat_0c1994[p[2]].used = 1;
            if (p[3])
                dat_0c1994[p[3]].used = 1;
            if (p[4])
                dat_0c1994[p[4]].used = 1;
        }
    }
    for (i = 1; i < (unsigned char)0x5D; i++)
        if (!dat_0c1994[i].used)
            sprite_set_free_frames(&dat_0c1994[i]);
}

void sprite_sets_free_all(void)
{
    unsigned k;

    for (k = 1; k < 0x5D; k++)
        sprite_set_free_frames(&dat_0c1994[k]);
}

void sprite_sets_preload_list(unsigned char *list, int n)
{
    int i;
    unsigned char *p;

    i = 0;
    if (n > 0) {
        p = list;
        do
            sprite_set_load_frames(&dat_0c1994[*p++]);
        while (++i < n);
    }
}
