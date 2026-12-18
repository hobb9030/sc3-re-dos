/* Battle objects, SC3.EXE 0x3E8D0-0x3E91F: entity_sprite_bottom_offset - the bottom edge of the
   current frame of an object, in world units (the result through a local: `y = ...; return
   y;`). */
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

int entity_sprite_bottom_offset(struct mobj *o)
{
    struct sprite_set *s;
    struct surface *f;
    int y;

    s = o->f4c;
    if (s && s->frames) {
        f = s->frames[(signed char)o->frame].frames;
        y = fixmul((f->y - 0xF0) + f->h << 16, 0x2BDC1) >> 16;
        return y;
    }
    return 0;
}
