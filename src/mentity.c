/* Battle objects, SC3.EXE 0x3E7E0-0x3E8CF: entity_set_sprite_set, entity_get_sprite_set_idx,
   entity_set_class, entity_get_class, entity_set_color, entity_get_color. */
#include "mship.h"
#include "sprite.h"

#pragma pack(1)
struct sprite_set {                 /* 0x17 bytes */
    char pad0[5];
    unsigned char count;            /* +0x05: frames */
    char pad6[8];
    struct sprite *frames;          /* +0x0E */
    char pad12[5];
};
#pragma pack()

extern struct sprite_set dat_0c1994[];

void sprite_set_load_frames(struct sprite_set *s);

void entity_set_sprite_set(struct mobj *o, unsigned char set)
{
    struct sprite_set *s;

    s = &dat_0c1994[set];
    sprite_set_load_frames(s);
    o->frame = 0;
    o->f48 = 0;
    o->f4c = s;
}

char entity_get_sprite_set_idx(struct mobj *o)
{
    if (o->f4c)
        return (struct sprite_set *)o->f4c - dat_0c1994;
    return 0;
}

void entity_set_class(struct mobj *o, unsigned char c)
{
    o->f48 = 0;
    switch (c) {
    case 1:
        entity_set_sprite_set(o, 1);
        break;
    case 2:
        o->f48 = fixmul(0x10000, 0x2BDC1);
        break;
    }
    o->f4b = c;
}

char entity_get_class(struct mobj *o)
{
    return o->f4b;
}

void entity_set_color(struct mobj *o, unsigned char c)
{
    o->color = c;
}

char entity_get_color(struct mobj *o)
{
    return o->color;
}
