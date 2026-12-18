/* Sprites, SC3.EXE 0x643C0-0x645BF: capture_rect, clone_sprite. The short result of
   create_surface goes into an int local (`r = create_surface(...); if (r)`) - that local fixes
   the stack slots. */
#include "sprite.h"

int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2)
{
    int h, w;
    int r;

    if (s == 0 || s->magic != SPRITE_MAGIC)
        return 0;
    if (s->used)
        return 0;
    s->id = 0x7FFF0000;
    w = x2 - x1 + 1;
    h = y2 - y1 + 1;
    if (w < 1 || h < 1)
        return 0;
    x1 += draw_x;
    x2 += draw_x;
    y2 += draw_y;
    y1 += draw_y;
    r = create_surface(&s->surf, x1, y1, w, h);
    if (r)
        return 0;
    draw_begin_rect(x1, y1, x2, y2);
    blit_raw(x1, y1, x2, y2, &s->surf, 0, 0);
    draw_end();
    s->used = 1;
    s->frames = &s->surf;
    return 1;
}

int clone_sprite(struct sprite *src, struct sprite *dst)
{
    int r;

    if (src == 0 || src->magic != SPRITE_MAGIC)
        return 0;
    if (src->used != 1)
        return 0;
    if (dst == 0 || dst->magic != SPRITE_MAGIC)
        return 0;
    if (dst->used)
        sprite_free(dst);
    *dst = *src;
    r = create_surface(&dst->surf, src->surf.x, dst->surf.y, src->surf.w, src->surf.h);
    if (r)
        return 0;
    memcpy(*dst->surf.pixels, *src->surf.pixels, src->surf.size);
    dst->frames = &dst->surf;
    return 1;
}
