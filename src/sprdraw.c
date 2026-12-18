/* Drawing sprites, SC3.EXE 0x645C0-0x647ED (end of the module of sprite.c):
   next frame of a sequence, bounds, position, draw. */
#include "sprite.h"

struct surface *next_sprite_frame(struct sprite *s)
{
    int n;
    unsigned char c;

    n = s->used;
    if (n < 2)
        return s->frames;
    c = s->cur;
    s->cur = c + 1 < n ? c + 1 : 0;
    return &s->frames[c];
}

void sprite_get_rect(struct sprite *s, struct rect *r)
{
    if (!s->used) {
        r->x = 0;
        r->y = 0;
        r->w = 0;
        r->h = 0;
        return;
    }
    if (s->used == 1) {
        r->x = s->frames->x;
        r->y = s->frames->y;
        r->w = s->frames->w;
        r->h = s->frames->h;
    } else {
        r->x = s->frames[s->cur].x;
        r->y = s->frames[s->cur].y;
        r->w = s->frames[s->cur].w;
        r->h = s->frames[s->cur].h;
    }
}

void set_sprite_xy(struct sprite *s, short x, short y)
{
    struct surface *f;

    if (s == 0 || s->magic != SPRITE_MAGIC || !s->used)
        return;
    if (s->used == 1)
        f = s->frames;
    else
        f = &s->frames[s->cur];
    f->x = x;
    f->y = y;
}

void draw_sprite_at(struct sprite *s, short x, short y)
{
    set_sprite_xy(s, x, y);
    draw_sprite(s);
}

void draw_sprite(struct sprite *s)
{
    struct surface *f;
    int x1, y1, x2, y2;

    if (s == 0 || s->magic != SPRITE_MAGIC || !s->used)
        return;
    f = next_sprite_frame(s);
    if (f->w == 0 || f->h == 0)
        return;
    x1 = f->x + draw_x;
    y1 = f->y + draw_y;
    x2 = x1 + f->w - 1;
    y2 = y1 + f->h - 1;
    draw_begin_rect(x1, y1, x2, y2);
    blit_clipped(s->mode, f, 0, 0, x1, y1, x2, y2);
    draw_end();
}
