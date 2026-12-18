/* Battle objects, SC3.EXE 0x3E920-0x3EAAF: entity_get_sprite_rect. The set tested as
   `o->f4c && (s = o->f4c)->frames && ...`, the right/bottom edges as `f->w + (f->x - 0x140)`
   and `f->h + (f->y - 0xF0)`. */
#include "mship.h"
#include "sprite.h"

#pragma pack(1)
struct sprite_set {                 /* 0x17 bytes, see mentity.c */
    char pad0[4];
    unsigned char kind;             /* +0x04: 0x40 = one frame per facing */
    unsigned char count;            /* +0x05 */
    char pad6[8];
    struct sprite *frames;          /* +0x0E */
};

struct srect {
    short x0, y0, x1, y1;
};
#pragma pack()

extern struct mship *melee_fleet[2];

int set_color(short c);
void fill_rect_engine(short x0, short y0, short x1, short y1, unsigned mode);

struct surface *entity_get_sprite_rect(struct mobj *o, struct srect *r)
{
    struct surface *f;
    struct sprite_set *s;
    struct sprite *sp;

    f = 0;
    if (o->f48 > 0) {
        r->x0 = -o->f48;
        r->y0 = -o->f48;
        r->x1 = o->f48;
        r->y1 = o->f48;
    } else if (o->f4c && (s = o->f4c)->frames && (sp = &s->frames[(signed char)o->frame])->used) {
        if (s->kind == 0x40)
            f = &sp->frames[(unsigned char)(o->facing + 0x42) / 4];
        else
            f = sp->frames;
        r->x0 = fixmul(f->x - 0x140 << 16, 0x2BDC1) >> 16;
        r->y0 = fixmul(f->y - 0xF0 << 16, 0x2BDC1) >> 16;
        r->x1 = fixmul(f->w + (f->x - 0x140) << 16, 0x2BDC1) >> 16;
        r->y1 = fixmul(f->h + (f->y - 0xF0) << 16, 0x2BDC1) >> 16;
    } else {
        r->x0 = -fixmul(0xA0000, 0x2BDC1) >> 16;
        r->y0 = -fixmul(0xA0000, 0x2BDC1) >> 16;
        r->x1 = fixmul(0xA0000, 0x2BDC1) >> 16;
        r->y1 = fixmul(0xA0000, 0x2BDC1) >> 16;
    }
    return f;
}
